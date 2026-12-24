#include "app_ui.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <ctime>
#include <string>

#ifdef __3DS__
#include <3ds.h>
#else
#define KEY_A      (1u << 0)
#define KEY_B      (1u << 1)
#define KEY_SELECT (1u << 2)
#define KEY_START  (1u << 3)
#define KEY_DRIGHT (1u << 4)
#define KEY_DLEFT  (1u << 5)
#define KEY_DUP    (1u << 6)
#define KEY_DDOWN  (1u << 7)
#define KEY_R      (1u << 8)
#define KEY_L      (1u << 9)
#define KEY_X      (1u << 10)
#define KEY_Y      (1u << 11)
#endif

namespace acil3ds {
namespace app_ui {

namespace {

// =============================================================================
// 1. 9-QUADRANT ABDOMINAL PALPATION SIMULATOR (6 Acute Abdomen Cases!)
//    Quadrants: 0=Sağ Üst, 1=Epigast, 2=Sol Üst, 3=Sağ Yan, 4=Göbek, 5=Sol Yan,
//               6=Sağ Alt, 7=Suprapub, 8=Sol Alt
// =============================================================================
struct AbdomenCase {
    const char* dx;
    const char* vignette;
    const char* vitals;
    int         pain_map[9]; // 0=Yumuşak, 1=Hafif ağrı, 2=Şiddetli+Defans, 3=TAHTA KARIN / Rebound!
    bool        murphy_pos;
    bool        cva_pos;
    const char* rovsing_note;
    const char* clue;
};

static constexpr AbdomenCase kAbdCases[6] = {
    {
        "Akut Apandisit", "22E 12 sa önce göbekte başlayan, sağ alta inen ağrı, iştahsız, bulantı!",
        "TA 118/74 · HR 98 · Ateş 37.9°C",
        {0, 0, 0, 1, 1, 0, 3, 1, 1}, false, false,
        "Sol alta (8) basınca sağ altta ağrı = ROVSİNG (+)!",
        "McBurney (+) + Rebound + Rovsing (+) -> Alvarado yüksek -> Cerrahi!"
    },
    {
        "Akut Kolesistit", "48K yağlı yemek sonrası sağ üst kadran ağrısı, sağ omuza vuruyor, bulantı!",
        "TA 130/80 · HR 102 · Ateş 38.3°C",
        {3, 1, 0, 1, 0, 0, 0, 0, 0}, true, false,
        "Sağ üst kadranda derin nefesle ağrı kesilmesi = MURPHY (+)!",
        "Sağ üst kadran + Murphy (+) + Ateş -> Batın USG + IV AB + Cerrahi!"
    },
    {
        "Peptik Ülser Perforasyonu", "55E NSAİİ kullanımı, 2 sa önce ani bıçak saplanır karın ağrısı, hareketsiz!",
        "TA 96/62 · HR 118 · Ateş 37.8°C",
        {3, 3, 3, 3, 3, 3, 3, 3, 3}, false, false,
        "Tüm 9 kadranda yaygın TAHTA KARIN (istemsiz rijidite) + Rebound!",
        "Yaygın tahta karın -> Ayakta grafide serbest hava -> ACİL CERRAHİ!"
    },
    {
        "Akut Pankreatit", "52E safra taşı öyküsü, kuşak tarzı sırta vuran çok şiddetli epigastrik ağrı!",
        "TA 104/68 · HR 112 · Ateş 37.6°C",
        {1, 3, 1, 0, 2, 0, 0, 0, 0}, false, false,
        "Epigastrik derin hassasiyet; bağırsak sesleri azalmış, sırta yayılıyor!",
        "Kuşak tarzı epigastrik ağrı + Lipaz >3× -> Agresif IV Sıvı + Analjezi!"
    },
    {
        "Akut Divertikülit", "66E 2 gündür sol alt kadran ağrısı, ateş ve kabızlık öyküsü!",
        "TA 136/84 · HR 96 · Ateş 38.4°C",
        {0, 0, 0, 0, 0, 1, 0, 1, 3}, false, false,
        "Sol alt kadranda lokalize hassasiyet ve defans ('Sol taraflı apandisit')!",
        "Yaşlıda sol alt kadran + ateş + lökositoz -> Batın BT + Antibiyotik!"
    },
    {
        "Akut Piyelonefrit / Obstr. Taş", "34K ani sağ yan ağrısı, üşüme-titreme, idrar yanması ve bulantı!",
        "TA 108/66 · HR 108 · Ateş 39.1°C",
        {1, 0, 0, 2, 0, 0, 1, 1, 0}, false, true,
        "Batın yumuşak ama SAĞ CVA (Kostovertebral Açı) perküsyonu ŞİDDETLİ (+)!",
        "Yüksek ateş + CVA (+) + dizüri = Piyelonefrit / Ürosepsis -> IV Seftriakson + USG!"
    }
};

// =============================================================================
// 2. LUNG AUSCULTATION SIMULATOR (6 Cases with Live ndsp Synthesized Breath Sounds!)
// =============================================================================
struct LungCase {
    const char*   dx;
    const char*   clue;
    LungSoundKind sound;
    int           fx; // Best listening X on bottom torso (ox=16, oy=52)
    int           fy;
    bool          prefer_back;
    bool          unilateral_left_silent;
};

static constexpr LungCase kLungCases[6] = {
    {"Akut KKY (Akciğer Ödemi)",      "Bilateral bazallerde geç inspiratuar İNCE RAL (Velcro) + ortopne!", LungSoundKind::FineCrackles,    86, 114, true,  false},
    {"Astım / KOAH Alevlenmesi",      "Yaygın uzamış ekspiryumda müzikal EKSPİRATUAR WHEEZİNG!",           LungSoundKind::ExpWheezing,     86,  92, false, false},
    {"Lober Pnömoni / Bronşit",       "Sağ alt/orta alanda KABA RAL ve düşük frekanslı RONKUS!",           LungSoundKind::CoarseCrackles,  62, 108, true,  false},
    {"Üst Hava Yolu Tıkan. (Krup/Anaf.)","Trakea/üst göğüste sert yüksek perdeli İNSPİRATUAR STRİDOR!",    LungSoundKind::InspStridor,     86,  66, false, false},
    {"Sol Tansiyon Pnömotoraks!",     "SOL göğüste SOLUNUM SESİ YOK + hipersonorite -> İğne Dekompresyon!",LungSoundKind::DiminishedPnx,  112,  88, false, true},
    {"Normal Veziküler Solunum",      "Tüm alanlarda simetrik yumuşak veziküler ses (ek ses yok)!",        LungSoundKind::NormalVesicular, 86,  92, false, false}
};

// =============================================================================
// 3. PUPIL PENLIGHT & TOXIDROME DETECTIVE (6 Cases!)
// =============================================================================
struct PupilCase {
    const char* dx;
    const char* vitals;
    const char* skin_gi;
    int         base_r_mm; // Right eye baseline radius px (4..15)
    int         base_l_mm; // Left eye baseline radius px
    bool        react_r;   // Right eye constricts?
    bool        react_l;   // Left eye constricts?
    bool        rapd_left; // Marcus Gunn RAPD on patient's left eye?
    const char* treatment;
};

static constexpr PupilCase kPupilCases[6] = {
    {
        "Opioid Zehirlenmesi -> Nalokson", "TA 98/60 · HR 58 · SS 6/dk! · Ateş 36.2°C",
        "Cilt: Normal · Bağırsak sesi: Azalmış · Bilinç: Koma",
        4, 4, true, true, false,
        "✓ BİLATERAL TOPLU İĞNE PUPİL + SOLUNUM DEPRESYONU -> BVM + IV/IM Nalokson!"
    },
    {
        "Organofosfat -> Atropin + PAM", "TA 92/56 · HR 46 · SS 26 · Bol Bronkore!",
        "Cilt: Aşırı TERLİ · İshal + Salya + Kas Fasikülasyonu!",
        4, 4, true, true, false,
        "✓ KOLİNERJİK TOKSİDROM (DUMBELS + Miyozis) -> Yıka + IV Atropin + PAM!"
    },
    {
        "Antikolinerjik -> Benzodiaz./Fizo.", "TA 142/88 · HR 136 · SS 20 · Ateş 38.6°C",
        "Cilt: KURU, SICAK, KIZARIK · Glob vezikale · Ajite deliryum!",
        15, 15, false, false, false,
        "✓ ANTİKOLİNERJİK (Kuru/Kırmızı/Midriyazis) -> IV Benzodiazepin (+ Fizostigmin)!"
    },
    {
        "Kokain / Sempatomim. -> Benzodiaz.", "TA 204/116 · HR 148 · SS 24 · Ateş 39.2°C",
        "Cilt: AŞIRI TERLİ · Göğüs ağrısı + Şiddetli Ajitasyon!",
        14, 14, true, true, false,
        "✓ SEMPATOMİMETİK (Midriyazis + TERLİ + Ağır HT) -> IV Benzodiazepin + Nitrat!"
    },
    {
        "Sol Unkal Herniyasyon (CN III) -> BT!", "TA 192/104 · HR 48 (Cushing!) · GKS 6",
        "Kafa travması öyküsü · Sağ kol/bacakta hemiparezi!",
        6, 15, true, false, false,
        "✓ SOL DİLATE FİKS PUPİL (CN III Bası) -> ACİL Beyin BT + %3 NaCl/Mannitol!"
    },
    {
        "Sol Optik Sinir (RAPD) -> Acil Göz!", "TA 124/78 · HR 76 · GKS 15 · Sol görme↓",
        "Sallanan fenerde SOL göze ışık gelince İKİ PUPİL DE BÜYÜYOR!",
        9, 9, true, true, true,
        "✓ MARCUS GUNN (RAPD +) -> Optik Nörit / Retinal Arter Tıkanıklığı -> Acil Göz!"
    }
};

// =============================================================================
// 4. EMERGENCY PROCEDURE & eFAST LANDMARKS (8 Targets on Body at ox=16, oy=52)
// =============================================================================
struct ProcTarget {
    const char* code;       // Spoiler-free short code before placing!
    const char* mission;
    const char* full_note;  // Revealed after placing correctly!
    const char* err_tip;
    int         tx;
    int         ty;
    Color       clr;
};

static constexpr ProcTarget kProcTargets[8] = {
    {"İğne Dekomp.",   "Sol Tansiyon Pnx — İğne Dekompresyon!",      "4-5. İKA ön/orta aksiller hat (kostanın ÜST kenarı)!",    "Sol 4-5. İKA ön/orta aksiller (veya 2. İKA) üzerine koy!", 118,  96, Color::hex(0xE84C5A)},
    {"Göğüs Tüpü",     "Sağ Hemotoraks — Güvenlik Üçgeni!",          "Sağ 4-5. İKA ön-orta aksiller hat (kostanın ÜST kenarı)!", "Sağ koltukaltı altı 4-5. İKA (Güvenlik Üçgeni)!",           54,  96, Color::hex(0xF0A030)},
    {"IM Adrenalin",   "Anafilaksi — IM Adrenalin (0.5 mg)!",        "Uyluk dış yan orta 1/3 (Vastus Lateralis kası)!",          "Anafilakside IM Adrenalin UYLUK DIŞ YAN kasına yapılır!",  114, 174, Color::hex(0x38C678)},
    {"eFAST: Morison", "eFAST 1 — İlk Serbest Sıvı Penceresi!",      "Sağ Üst Kadran (Karaciğer–Sağ Böbrek: Morison Poşu)!",     "Sağ kostal alt kenar orta aksiller (Sağ Üst Kadran)!",      60, 122, Color::hex(0x4CD9EE)},
    {"eFAST: Splenor.","eFAST 2 — Sol Üst Kadran Penceresi!",        "Sol Üst Kadran (Dalak–Sol Böbrek: Splenorenal Poş)!",      "Sol kostal alt kenar arka aksiller (Sol Üst Kadran)!",     114, 122, Color::hex(0x4CD9EE)},
    {"eFAST: Pelvik",  "eFAST 3 — Pelvik (Douglas) Penceresi!",      "Suprapubik orta hat (Mesane arkası serbest sıvı)!",        "Göbek altı suprapubik orta hat üzerine koy!",               86, 152, Color::hex(0xF0C846)},
    {"eFAST: Subksif.","eFAST 4 — Perikard / Tamponad Penceresi!",   "Subksifoid açı (kalbe/sol omuza doğru açılandır)!",        "Sternum alt ucu (ksifoid hemen altı) orta hatta koy!",      86, 108, Color::hex(0x9E64D8)},
    {"Parasentez",     "Gergin Asit — Güvenli Parasentez Noktası!",  "Sol Alt Kadran (epigastrik damarlardan uzak Z-track)!",    "Güvenli parasentez noktası SOL ALT KADRAN dış 1/3'tür!",   108, 146, Color::hex(0x38C678)}
};


// =============================================================================
// 5. NEW: LAB & GÖRÜNTÜLEME VAKA AVCISI (10 High-Yield Clinical Lab & Rad Cases!)
// =============================================================================
struct LabRadCase {
    const char* title;
    TopicVisual visual;
    const char* data_line1;
    const char* data_line2;
    const char* data_line3;
    const char* opts[4];
    int         correct_idx;
    const char* explain;
};

static constexpr LabRadCase kLabRadCases[10] = {
    {
        "Vaka #1 — BOS Analizi", TopicVisual::LabPanel,
        "BOS Hücre: 2.200/mm^3 (%92 PMN)", "BOS Glukoz: 22 mg/dL (Serum: 112)", "BOS Protein: 240 mg/dL · Ateş 39.4°C",
        {"Akut Bakteriyel Menenjit!", "Viral (Aseptik) Menenjit", "Guillain-Barre Sendromu", "Normal BOS Bulgusu"},
        0, "PMN baskınlığı + çok düşük glukoz (<40) + yüksek protein = Akut Bakteriyel Menenjit -> Seftriakson+Vanko+Deksa!"
    },
    {
        "Vaka #2 — Plevral Sıvı (Light)", TopicVisual::ChestXrayPnx,
        "Plevra/Serum Protein = 0.62", "Plevra/Serum LDH = 0.78", "Plevra pH: 7.08 · Glukoz: 34 mg/dL",
        {"Komplike Parapnömonik / Ampiyem!", "KKY Transüdası (Sadece Lasix)", "Siroz Hidrotoraksı", "Normal Plevral Sıvı"},
        0, "Light (+) = EKSÜDA; ayrıca pH <7.20 ve düşük glukoz Ampiyem/Komplike efüzyonu gösterir -> Göğüs Tüpü + IV AB!"
    },
    {
        "Vaka #3 — Asit Sıvısı (SAAG)", TopicVisual::Abdomen9Quad,
        "Serum Alb: 3.3 · Asit Alb: 1.8 (SAAG=1.5)", "Asit PMN: 480 /mm^3", "Sirozlu hasta · Ateş 38.2°C + konfüzyon",
        {"Spontan Bakteriyel Peritonit (SBP)!", "Peritoneal Karsinomatozis", "Tüberküloz Peritoniti", "Enfekte Olmamış Basit Asit"},
        0, "SAAG ≥1.1 = Portal HT (Siroz); PMN ≥250/mm^3 = SBP -> Derhal IV Seftriakson 2 g + IV Albümin!"
    },
    {
        "Vaka #4 — Eklem Aspirasyonu", TopicVisual::MskOrtho,
        "Diz Sıvısı WBC: 84.000 /mm^3 (%90 PMN)", "Gram Boya: Gram (+) Koklar", "Tek sıcak şiş diz + Ateş 38.8°C",
        {"Akut Septik Artrit -> Acil Drenaj+AB!", "Basit Osteoartrit", "Yalnızca Psödogut", "Menisküs Yırtığı"},
        0, "Sinoviyal WBC >50.000 (%75+ PMN) ve Gram(+) = Septik Artrit -> Eklem yıkımını önlemek için Acil Drenaj + IV AB!"
    },
    {
        "Vaka #5 — Beyin MR (DWI/ADC)", TopicVisual::MriSeqs,
        "62E ani sağ hemiparezi (90 dk önce)", "DWI: Sol MCA alanında PARLAK BEYAZ", "ADC Haritası: Aynı bölgede KOYU SİYAH",
        {"Akut İskemik İnme (İlk 4.5s tPA!)", "Kronik eski enfarkt skarı", "Epidural hematom", "Normal yaşa bağlı değişiklik"},
        0, "DWI parlak + ADC koyu = Gerçek Difüzyon Kısıtlanması (Sitotoksik ödem -> Akut İskemik İnme)!"
    },
    {
        "Vaka #6 — Hepatit B Serolojisi", TopicVisual::LabPanel,
        "HBsAg: POZİTİF · Anti-HBs: Negatif", "Anti-HBc IgM: POZİTİF · AST/ALT: 1450", "HBeAg: POZİTİF · 29E sarılık",
        {"Akut Hepatit B (Yüksek Bulaşıcılık!)", "Hepatit B Aşılı ve Bağışık", "Geçirilmiş Doğal Bağışıklık", "Pencere Dönemi (HBsAg-)"},
        0, "HBsAg(+) + Anti-HBc IgM(+) = Akut Hepatit B! HBeAg(+) yüksek viral replikasyon ve bulaşıcılık gösterir!"
    },
    {
        "Vaka #7 — Hemogram & Yayma", TopicVisual::LabPanel,
        "Hb 7.2 · PLT 16.000 · LDH 1.400", "Periferik Yayma: Bol ŞİSTOSİT!", "Ateş 38.5°C + Konfüzyon + Kr 2.6",
        {"TTP -> TROMBOSİT VERME, Plazmaferez!", "Basit Demir Eksikliği Anemisi", "ITP -> Acil Trombosit Ver", "Vitamin B12 Eksikliği"},
        0, "Şistosit (MAHA) + Trombositopeni + Ateş + Nöro + Böbrek = TTP! Trombosit vermek öldürür -> Acil Plazmaferez!"
    },
    {
        "Vaka #8 — Böbrek & TİT", TopicVisual::NephronMap,
        "Kreatinin 0.9 -> 2.4 (48s) · BUN/Kr: 11", "FENa: %3.4 · İdrar Na: 62 mEq/L", "TİT: Çamurlu Kahverengi Granüler Silendir",
        {"İntrinsik Akut Tübüler Nekroz (ATN)!", "Prerenal Dehidratasyon", "Basit Alt İYE (Sistit)", "Nefrotik Sendrom"},
        0, "FENa >%2, BUN/Kr <15 ve çamurlu kahverengi granüler silendirler İntrinsik ATN'nin patognomonik imzasıdır!"
    },
    {
        "Vaka #9 — Kan Gazı (MetHb)", TopicVisual::AbgMeter,
        "Diş/Endoskopi Benzokain sprey sonrası", "Parmak SpO2: %85 (O2 ile yükselmiyor!)", "Arter kanı ÇİKOLATA KAHVERENGİ · PaO2: 240",
        {"Methemoglobinemi -> IV Metilen Mavisi!", "Karbonmonoksit Zehirlenmesi", "Tansiyon Pnömotoraks", "Akut Astım Atağı"},
        0, "Yüksek PaO2'ye rağmen sabit %85 SpO2 + çikolata kan = Methemoglobinemi -> Antidot IV Metilen Mavisi (1-2 mg/kg)!"
    },
    {
        "Vaka #10 — Direkt Batın (ADBG)", TopicVisual::AbdomenXray,
        "58E ani bıçak saplanır karın ağrısı", "Ayakta PAAC: Sağ diyafram altı SİYAH HİLAL", "Batın tahta gibi sert (Rijidite +)",
        {"Pnömoperitoneum (Perforasyon -> Cerrahi!)", "Basit İnce Bağırsak Gazı", "Renal Kolik (Üreter Taşı)", "Akut Gastroenterit"},
        0, "Diyafram altı serbest hava (Pnömoperitoneum) içi boş organ perforasyonunu kanıtlar -> IV SF + AB + Acil Cerrahi!"
    }
};

void init_labrad(UiContext& ctx, int idx) {
    auto& lr = ctx.labrad_sim;
    int sc = lr.score, tot = lr.total;
    lr = LabRadSim{};
    lr.case_idx = idx % 10;
    lr.score = sc; lr.total = tot;
}

void init_abdomen(UiContext& ctx, int idx) {
    auto& a = ctx.abd_sim;
    int sc = a.score, tot = a.total;
    a = AbdomenSim{};
    a.case_idx = idx % 6;
    a.score = sc; a.total = tot;
    a.last_finding = "9 kadrana dokun veya D-Pad+A ile palpe et; Murphy & CVA test et!";
}

void init_lung(UiContext& ctx, int idx) {
    auto& l = ctx.lung_sim;
    int sc = l.score, tot = l.total;
    l = LungSim{};
    l.case_idx = idx % 6;
    l.score = sc; l.total = tot;
    l.back_view = kLungCases[l.case_idx].prefer_back;
    l.feedback = "Stetoskopu akciğer odaklarında gezdir (sesi dinle) -> Tanı Seç (A)!";
}

void init_pupil(UiContext& ctx, int idx) {
    auto& p = ctx.pupil_sim;
    int sc = p.score, tot = p.total;
    p = PupilToxSim{};
    p.case_idx = idx % 6;
    p.score = sc; p.total = tot;
    p.feedback = "Feneri SAĞ ve SOL göze tut, vitalleri oku ve doğru antidotu/tanıyı seç!";
}

void init_proc(UiContext& ctx) {
    auto& p = ctx.proc_sim;
    p = ProcTargetSim{};
    p.feedback = "8 kritik acil girişim ve eFAST noktasını hasta üzerinde doğru yere koy!";
}

} // namespace

void launch_hands_on(UiContext& ctx, HandsOnMode mode) {
    ctx.active_tab   = MainTab::Practice;
    ctx.practice_sub = PracticeSub::HandsOn;
    ctx.hands_on     = mode;
    ctx.quiz.active  = false;
    if (mode == HandsOnMode::AbdomenPalp) init_abdomen(ctx, 0);
    if (mode == HandsOnMode::LungAuscult) init_lung(ctx, 0);
    if (mode == HandsOnMode::PupilTox)    init_pupil(ctx, 0);
    if (mode == HandsOnMode::ProcTargets) init_proc(ctx);
    if (mode == HandsOnMode::LabRadCase)  init_labrad(ctx, 0);
}

// =============================================================================
// TOP SCREEN RENDERING FOR ALL 4 INTERACTIVE PRACTICE SIMULATIONS
// =============================================================================
void render_practice_top(const UiContext& ctx, const ThemeTokens& t) {
    // 1. ABDOMEN PALPATION TOP SCREEN
    if (ctx.hands_on == HandsOnMode::AbdomenPalp) {
        const auto& a = ctx.abd_sim;
        const auto& sc = kAbdCases[a.case_idx % 6];

        ui::draw_card(8, 28, 384, 158, a.answered ? (a.correct ? t.ok : t.danger) : t.accent, t.surface, t.bg);
        // Left: Live 9-Quadrant Heat Map of examined areas!
        static constexpr const char* kQN[9] = {"RHK", "EPİ", "LHK", "R.Y", "GÖB", "L.Y", "R.İ", "SUP", "L.İ"};
        for (int i = 0; i < 9; ++i) {
            int qx = 18 + (i % 3) * 52, qy = 38 + (i / 3) * 44;
            int pain = sc.pain_map[i];
            Color fl = t.bg, bdr = t.border_strong, tx = t.text_muted;
            if (a.pressed[i] || a.answered) {
                if (pain >= 3)      { fl = blend_color(t.surface, t.danger, 70); bdr = t.danger; tx = t.danger; }
                else if (pain == 2) { fl = blend_color(t.surface, t.warn, 55);   bdr = t.warn;   tx = t.warn; }
                else if (pain == 1) { fl = blend_color(t.surface, t.accent, 35); bdr = t.accent; tx = t.accent; }
                else                { fl = blend_color(t.surface, t.ok, 28);     bdr = t.ok;     tx = t.ok; }
            }
            ui::draw_card(qx, qy, 48, 38, bdr, fl, t.surface);
            font::draw_line(kQN[i], static_cast<float>(qx + 24), static_cast<float>(qy + 5), 0.46f, true, tx, font::Align::Center, 44.0f);
            const char* lv = (a.pressed[i] || a.answered) ? (pain >= 3 ? "!!!" : (pain == 2 ? "++" : (pain == 1 ? "+" : "OK"))) : "?";
            font::draw_line(lv, static_cast<float>(qx + 24), static_cast<float>(qy + 20), 0.46f, true, tx, font::Align::Center, 44.0f);
        }

        // Right: Patient Story, Vitals & Special Signs
        ui::draw_card(182, 38, 202, 138, t.border, t.bg, t.surface);
        char vh[40];
        std::snprintf(vh, sizeof(vh), "Vaka %d/6 · Skor: %d/%d", (a.case_idx % 6) + 1, a.score, a.total);
        font::draw_line(vh, 190.0f, 44.0f, 0.50f, true, t.accent, font::Align::Left, 186.0f);
        font::draw_wrapped(sc.vignette, 190.0f, 60.0f, 186.0f, 58.0f, 102.0f, 0.46f, false, t.text_primary);
        font::draw_line(sc.vitals, 190.0f, 106.0f, 0.45f, true, t.warn, font::Align::Left, 186.0f);
        ui::hline(190, 122, 186, t.border);
        char m1[44];
        std::snprintf(m1, sizeof(m1), "Murphy: %s · CVA: %s",
                      a.murphy_done ? (sc.murphy_pos ? "POZİTİF!" : "Negatif") : "Bakılmadı",
                      a.cva_done    ? (sc.cva_pos    ? "POZİTİF!" : "Negatif") : "Bakılmadı");
        font::draw_line(m1, 190.0f, 128.0f, 0.44f, true, (a.murphy_done && sc.murphy_pos) || (a.cva_done && sc.cva_pos) ? t.danger : t.text_secondary, font::Align::Left, 186.0f);
        font::draw_line(a.answered ? sc.dx : "Palpe et -> Tanı Seç (A)!", 190.0f, 148.0f, 0.48f, true, a.answered ? t.ok : t.accent, font::Align::Left, 186.0f);

        Color fbdr = a.answered ? (a.correct ? t.ok : t.danger) : t.accent;
        ui::draw_card(8, 190, 384, 44, fbdr, t.surface, t.bg);
        font::draw_line(a.answered ? (a.correct ? "✓ DOĞRU AKUT BATIN TANISI!" : sc.dx) : "Palpasyon Bulgusu:",
                        16.0f, 194.0f, 0.56f, true, fbdr, font::Align::Left, 368.0f);
        font::draw_line(a.answered ? sc.clue : a.last_finding.c_str(),
                        16.0f, 213.0f, 0.48f, false, t.text_secondary, font::Align::Left, 368.0f);
        return;
    }

    // 2. LUNG AUSCULTATION TOP SCREEN (Live Respiratory Waveform!)
    if (ctx.hands_on == HandsOnMode::LungAuscult) {
        const auto& l = ctx.lung_sim;
        const auto& sc = kLungCases[l.case_idx % 6];
        ui::draw_ecg_grid(8, 28, 384, 158, 6, t, GridMode::Major5mm);
        int mid_y = 108;
        ui::hline(16, mid_y, 368, t.border);

        // Live respiratory flow & adventitious sound waveform
        for (int i = 0; i < 364; ++i) {
            double ts = ctx.sim_time - 3.6 + i * 0.010;
            double cyc = std::fmod(std::max(0.0, ts), 1.6);
            double env = 0.0;
            bool is_insp = (cyc < 0.68);
            if (is_insp) env = std::sin((cyc / 0.68) * 3.14159);
            else if (cyc < 1.48) env = std::sin(((cyc - 0.68) / 0.80) * 3.14159) * (sc.sound == LungSoundKind::ExpWheezing ? 0.95 : 0.45);

            double gain = static_cast<double>(l.proximity);
            if (sc.sound == LungSoundKind::DiminishedPnx && l.cur_x > 88) gain = 0.06; // Silent left lung!

            double osc = std::sin(ts * 120.0) * 0.6 + std::cos(ts * 210.0) * 0.4;
            int amp = static_cast<int>(std::lround(env * gain * 38.0 * (0.4 + 0.6 * std::abs(osc))));
            // Add distinct visual spikes for crackles / wheezing / stridor!
            Color wc = t.ecg_caliper;
            if (sc.sound == LungSoundKind::FineCrackles && is_insp && cyc > 0.36 && (i % 9 == 0)) { amp += 18; wc = t.warn; }
            if (sc.sound == LungSoundKind::ExpWheezing && !is_insp && env > 0.2) wc = t.danger;
            if (sc.sound == LungSoundKind::InspStridor && is_insp && env > 0.2) { amp += 14; wc = t.danger; }
            if (amp > 0) ui::vline(18 + i, mid_y - amp, amp * 2 + 1, wc);
        }
        ui::fill_rect(14, 32, 232, 15, t.surface);
        font::draw_line("Canlı Akciğer Sesi (İnspiryum · Ekspiryum)", 18.0f, 34.0f, 0.48f, true, t.accent, font::Align::Left, 226.0f);
        char sp[36];
        std::snprintf(sp, sizeof(sp), "Netlik: %%%d · %s", static_cast<int>(std::lround(l.proximity * 100.0f)), l.back_view ? "SIRT" : "ÖN");
        ui::fill_rect(266, 32, 120, 15, t.surface);
        font::draw_line(sp, 382.0f, 34.0f, 0.48f, true, t.ok, font::Align::Right, 114.0f);

        Color fbdr = l.answered ? (l.correct ? t.ok : t.danger) : t.accent;
        ui::draw_card(8, 190, 384, 44, fbdr, t.surface, t.bg);
        char hh[68];
        if (l.answered) std::snprintf(hh, sizeof(hh), "%s %s", l.correct ? "✓ DOĞRU:" : "✕ DOĞRU TANI:", sc.dx);
        else std::snprintf(hh, sizeof(hh), "AKCİĞER OSKÜLTASYON · Vaka %d/6 · Skor: %d/%d", (l.case_idx % 6) + 1, l.score, l.total);
        font::draw_line(hh, 16.0f, 194.0f, 0.56f, true, fbdr, font::Align::Left, 368.0f);
        font::draw_line(l.answered ? sc.clue : l.feedback.c_str(), 16.0f, 213.0f, 0.48f, false, t.text_secondary, font::Align::Left, 368.0f);
        return;
    }

    // 3. PUPIL PENLIGHT & TOXIDROME DETECTIVE TOP SCREEN (Live Dual-Eye Direct & Consensual Reflex!)
    if (ctx.hands_on == HandsOnMode::PupilTox) {
        const auto& p = ctx.pupil_sim;
        const auto& sc = kPupilCases[p.case_idx % 6];

        ui::draw_card(8, 28, 384, 158, p.answered ? (p.correct ? t.ok : t.danger) : t.accent, t.surface, t.bg);
        // Compute live constricted pupil radii based on penlight state (0=Off, 1=Right eye, 2=Left eye)!
        int rad_r = sc.base_r_mm;
        int rad_l = sc.base_l_mm;
        if (p.light_eye == 1) { // Shining on patient's RIGHT eye (screen left)
            if (sc.react_r) rad_r = std::max(3, rad_r - 5);
            if (sc.react_l) rad_l = std::max(3, rad_l - 5);
        } else if (p.light_eye == 2) { // Shining on patient's LEFT eye (screen right)
            if (sc.rapd_left) {
                // Marcus Gunn RAPD: paradoxical relative dilation when light swings to affected left eye!
                rad_r = std::min(14, sc.base_r_mm + 3);
                rad_l = std::min(14, sc.base_l_mm + 3);
            } else {
                if (sc.react_r) rad_r = std::max(3, rad_r - 5);
                if (sc.react_l) rad_l = std::max(3, rad_l - 5);
            }
        }

        // Draw Patient's Face / Dual Eyes on Left Half
        ui::draw_card(16, 36, 194, 142, t.border_strong, Color::hex(0x161E28), t.surface);
        font::draw_line("SAĞ GÖZ", 68.0f,  42.0f, 0.46f, true, p.light_eye == 1 ? t.warn : Color::hex(0xA4B6C8), font::Align::Center, 70.0f);
        font::draw_line("SOL GÖZ", 158.0f, 42.0f, 0.46f, true, p.light_eye == 2 ? t.warn : Color::hex(0xA4B6C8), font::Align::Center, 70.0f);
        for (int e = 0; e < 2; ++e) {
            int ex = (e == 0) ? 68 : 158, ey = 102;
            bool lit = (p.light_eye == e + 1);
            if (lit) ui::fill_circle(ex, ey, 36, blend_color(Color::hex(0x161E28), Color::hex(0xFFF4A8), 80));
            ui::fill_circle(ex, ey, 30, Color::hex(0xF8FAFC));
            ui::fill_circle(ex, ey, 22, Color::hex(0x4A7EA8));
            ui::fill_circle(ex, ey, (e == 0) ? rad_r : rad_l, Color::hex(0x06080A));
            ui::fill_circle(ex - 6, ey - 6, lit ? 5 : 3, Color::hex(0xFFFFFF));
        }
        const char* lmsg = (p.light_eye == 1) ? "FENER: SAĞ GÖZDE!" : ((p.light_eye == 2) ? "FENER: SOL GÖZDE!" : "Fener Kapalı (Dokun/A)");
        font::draw_line(lmsg, 113.0f, 156.0f, 0.46f, true, p.light_eye > 0 ? t.warn : Color::hex(0x90A4B8), font::Align::Center, 180.0f);

        // Right Half: Patient Vitals & Skin/GI Clues
        ui::draw_card(216, 36, 168, 142, t.border, t.bg, t.surface);
        char vh[36];
        std::snprintf(vh, sizeof(vh), "Vaka %d/6 · Skor %d/%d", (p.case_idx % 6) + 1, p.score, p.total);
        font::draw_line(vh, 224.0f, 43.0f, 0.50f, true, t.accent, font::Align::Left, 152.0f);
        ui::hline(224, 58, 152, t.border);
        font::draw_line("VİTALLER", 224.0f, 64.0f, 0.44f, true, t.warn, font::Align::Left, 152.0f);
        font::draw_wrapped(sc.vitals, 224.0f, 76.0f, 152.0f, 74.0f, 110.0f, 0.46f, true, t.text_primary);
        font::draw_line("CİLT & GİS / NÖRO", 224.0f, 114.0f, 0.44f, true, t.ecg_caliper, font::Align::Left, 152.0f);
        font::draw_wrapped(sc.skin_gi, 224.0f, 126.0f, 152.0f, 124.0f, 174.0f, 0.45f, false, t.text_secondary);

        Color fbdr = p.answered ? (p.correct ? t.ok : t.danger) : t.accent;
        ui::draw_card(8, 190, 384, 44, fbdr, t.surface, t.bg);
        font::draw_line(p.answered ? (p.correct ? "✓ DOĞRU TOKSİDROM & ANTİDOT!" : sc.dx) : "Pupil Feneri & Toksidrom Dedektifi",
                        16.0f, 194.0f, 0.56f, true, fbdr, font::Align::Left, 368.0f);
        font::draw_line(p.answered ? sc.treatment : p.feedback.c_str(),
                        16.0f, 213.0f, 0.48f, false, t.text_secondary, font::Align::Left, 368.0f);
        return;
    }

    // 4. EMERGENCY PROCEDURE & eFAST TARGETS TOP SCREEN
    if (ctx.hands_on == HandsOnMode::ProcTargets) {
        const auto& p = ctx.proc_sim;
        const auto& tgt = kProcTargets[std::min(p.step, 7)];

        render_topic_visual(p.step >= 3 && p.step <= 6 ? TopicVisual::EfastPocus : TopicVisual::ProcedureMap, ctx.sim_time, t);

        Color fbdr = p.finished ? t.ok : (p.last_wrong ? t.danger : t.accent);
        ui::draw_card(8, 190, 384, 44, fbdr, t.surface, t.bg);
        if (p.finished) {
            char done[72];
            std::snprintf(done, sizeof(done), "✓ TAMAMLANDI! 8/8 Acil Girişim & eFAST Noktası (%d deneme)", p.attempts);
            font::draw_line(done, 200.0f, 195.0f, 0.56f, true, t.ok, font::Align::Center, 368.0f);
            font::draw_line("A: Tekrar Dene  ·  B: Pratik Menüsü", 200.0f, 214.0f, 0.48f, false, t.text_secondary, font::Align::Center, 368.0f);
        } else {
            char hdr[72];
            std::snprintf(hdr, sizeof(hdr), "Görev %d/8: %s — %s", p.step + 1, tgt.code, tgt.mission);
            font::draw_line(hdr, 16.0f, 194.0f, 0.52f, true, fbdr, font::Align::Left, 368.0f);
            font::draw_line(p.feedback.c_str(), 16.0f, 213.0f, 0.48f, p.last_wrong,
                            p.last_wrong ? t.danger : t.text_secondary, font::Align::Left, 368.0f);
        }
        return;
    }
    // 5. NEW: LAB & GÖRÜNTÜLEME VAKA AVCISI TOP SCREEN
    if (ctx.hands_on == HandsOnMode::LabRadCase) {
        const auto& lr = ctx.labrad_sim;
        const auto& lc = kLabRadCases[lr.case_idx % 10];
        // Left: Matching schematic visual · Right: Live Lab / Imaging Report Box!
        ui::draw_card(8, 28, 384, 158, lr.answered ? (lr.correct ? t.ok : t.danger) : t.accent, t.surface, t.bg);
        // Compact schematic icon card on left + 3 bold data lines on right
        render_topic_visual(lc.visual, ctx.sim_time, t);
        // Overlay crisp Clinical Data Box on bottom-half of upper visual so data is 100% readable!
        ui::draw_card(14, 108, 372, 74, t.accent, t.surface, t.bg);
        char lh[56];
        std::snprintf(lh, sizeof(lh), "%s  (Skor: %d/%d)", lc.title, lr.score, lr.total);
        font::draw_line(lh, 22.0f, 113.0f, 0.52f, true, t.accent, font::Align::Left, 356.0f);
        font::draw_line(lc.data_line1, 22.0f, 130.0f, 0.50f, true,  t.danger,       font::Align::Left, 356.0f);
        font::draw_line(lc.data_line2, 22.0f, 146.0f, 0.48f, true,  t.text_primary, font::Align::Left, 356.0f);
        font::draw_line(lc.data_line3, 22.0f, 162.0f, 0.46f, false, t.text_secondary, font::Align::Left, 356.0f);

        Color fbdr = lr.answered ? (lr.correct ? t.ok : t.danger) : t.warn;
        ui::draw_card(8, 190, 384, 44, fbdr, t.surface, t.bg);
        if (!lr.answered) {
            font::draw_line("LAB & GÖRÜNTÜLEME VAKA AVCISI — Alt ekrandan doğru tanıyı seç!", 16.0f, 195.0f, 0.52f, true, t.warn, font::Align::Left, 368.0f);
            font::draw_line("BOS · Light · SAAG · Eklem · MR DWI · HBV · Şistosit · ATN · MetHb · ADBG", 16.0f, 214.0f, 0.46f, false, t.text_secondary, font::Align::Left, 368.0f);
        } else {
            font::draw_line(lr.correct ? "✓ DOĞRU TANI!" : "✕ DOĞRU YORUM:", 16.0f, 194.0f, 0.56f, true, lr.correct ? t.ok : t.danger, font::Align::Left, 368.0f);
            font::draw_line(lc.explain, 16.0f, 213.0f, 0.48f, false, t.text_secondary, font::Align::Left, 368.0f);
        }
    }
}

// =============================================================================
// BOTTOM SCREEN UPDATE FOR TAB 4: PRATİK
// =============================================================================
void update_practice_tab(UiContext& ctx) {
    const InputState& in = ctx.input;

    // 1. 9-QUADRANT ABDOMEN PALPATION
    if (ctx.hands_on == HandsOnMode::AbdomenPalp) {
        auto& a = ctx.abd_sim;
        const auto& sc = kAbdCases[a.case_idx % 6];
        if (in.down & KEY_B) {
            if (a.choosing_dx && !a.answered) { a.choosing_dx = false; audio::play_tick(ctx.config.sound_enabled); return; }
            ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return;
        }
        if (a.answered) {
            if ((in.down & KEY_A) || (in.touch_up && in.last_ty >= 164 && in.last_ty < 210)) {
                init_abdomen(ctx, (a.case_idx + 1) % 6); audio::play_tick(ctx.config.sound_enabled);
            }
            return;
        }
        if (a.choosing_dx) {
            if (in.repeat & KEY_DDOWN) { a.dx_cursor = (a.dx_cursor + 1) % 6; audio::play_tick(ctx.config.sound_enabled); }
            if (in.repeat & KEY_DUP)   { a.dx_cursor = (a.dx_cursor + 5) % 6; audio::play_tick(ctx.config.sound_enabled); }
            int pick = (in.down & KEY_A) ? a.dx_cursor : -1;
            if (in.touch_up) {
                if (Rect{8, 30, 66, 20}.contains(in.last_tx, in.last_ty)) { a.choosing_dx = false; audio::play_tick(ctx.config.sound_enabled); return; }
                for (int i = 0; i < 6; ++i) {
                    if (Rect{10 + (i % 2) * 154, 58 + (i / 2) * 44, 146, 38}.contains(in.last_tx, in.last_ty)) { pick = i; break; }
                }
            }
            if (pick >= 0) {
                a.answered = true; ++a.total;
                a.correct = (pick == (a.case_idx % 6));
                if (a.correct) { ++a.score; ++ctx.stats.sim_completed; ctx.dirty_save = true; persist_if_dirty(ctx); audio::play_confirm(ctx.config.sound_enabled); }
                else audio::play_error(ctx.config.sound_enabled);
            }
            return;
        }

        // Palpating 3x3 quadrants with D-Pad or Touch!
        int r = a.sel_quad / 3, c = a.sel_quad % 3;
        if (in.repeat & KEY_DLEFT)  { c = (c + 2) % 3; a.sel_quad = r * 3 + c; audio::play_tick(ctx.config.sound_enabled); }
        if (in.repeat & KEY_DRIGHT) { c = (c + 1) % 3; a.sel_quad = r * 3 + c; audio::play_tick(ctx.config.sound_enabled); }
        if (in.repeat & KEY_DUP)    { r = (r + 2) % 3; a.sel_quad = r * 3 + c; audio::play_tick(ctx.config.sound_enabled); }
        if (in.repeat & KEY_DDOWN)  { r = (r + 1) % 3; a.sel_quad = r * 3 + c; audio::play_tick(ctx.config.sound_enabled); }

        auto palpate_q = [&](int q) {
            a.sel_quad = q;
            a.pressed[q] = true;
            int p = sc.pain_map[q];
            if (q == 8 && sc.pain_map[6] >= 3) { a.last_finding = sc.rovsing_note; audio::play_alert(ctx.config.sound_enabled); }
            else if (p >= 3) { a.last_finding = sc.rovsing_note; audio::play_alert(ctx.config.sound_enabled); }
            else if (p == 2) { a.last_finding = "Belirgin hassasiyet ve lokal istemli defans!"; audio::play_tick(ctx.config.sound_enabled); }
            else if (p == 1) { a.last_finding = "Hafif derin hassasiyet, rebound yok."; audio::play_tick(ctx.config.sound_enabled); }
            else             { a.last_finding = "Batın bu kadranda yumuşak, hassasiyet yok."; audio::play_tick(ctx.config.sound_enabled); }
        };

        if (in.down & KEY_A) { palpate_q(a.sel_quad); return; }
        if (in.down & KEY_X) { a.choosing_dx = true; a.dx_cursor = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.touch_up) {
            for (int i = 0; i < 9; ++i) {
                int qx = 12 + (i % 3) * 52, qy = 56 + (i / 3) * 46;
                if (Rect{qx, qy, 48, 42}.contains(in.last_tx, in.last_ty)) { palpate_q(i); return; }
            }
            if (Rect{176, 56,  136, 26}.contains(in.last_tx, in.last_ty)) {
                a.murphy_done = true;
                a.last_finding = sc.murphy_pos ? "MURPHY (+): Derin nefeste ağrıyla soluk KESİLDİ!" : "Murphy negatif (sağ üstte nefes kesilmedi).";
                if (sc.murphy_pos) audio::play_alert(ctx.config.sound_enabled); else audio::play_tick(ctx.config.sound_enabled);
                return;
            }
            if (Rect{176, 88,  136, 26}.contains(in.last_tx, in.last_ty)) {
                a.cva_done = true;
                a.last_finding = sc.cva_pos ? "CVA (+): Böbrek lojunda şiddetli perküsyon ağrısı!" : "CVA hassasiyeti negatif.";
                if (sc.cva_pos) audio::play_alert(ctx.config.sound_enabled); else audio::play_tick(ctx.config.sound_enabled);
                return;
            }
            if (Rect{176, 134, 136, 30}.contains(in.last_tx, in.last_ty)) { a.choosing_dx = true; a.dx_cursor = 0; audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{176, 172, 136, 24}.contains(in.last_tx, in.last_ty)) { ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return; }
        }
        return;
    }

    // 2. LUNG AUSCULTATION (ndsp Live Breath Audio!)
    if (ctx.hands_on == HandsOnMode::LungAuscult) {
        auto& l = ctx.lung_sim;
        const auto& sc = kLungCases[l.case_idx % 6];
        if (in.down & KEY_B) {
            if (l.choosing_dx && !l.answered) { l.choosing_dx = false; audio::play_tick(ctx.config.sound_enabled); return; }
            ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return;
        }
        if (l.answered) {
            if ((in.down & KEY_A) || (in.touch_up && in.last_ty >= 164 && in.last_ty < 210)) {
                init_lung(ctx, (l.case_idx + 1) % 6); audio::play_tick(ctx.config.sound_enabled);
            }
            return;
        }
        if (l.choosing_dx) {
            if (in.repeat & KEY_DDOWN) { l.dx_cursor = (l.dx_cursor + 1) % 6; audio::play_tick(ctx.config.sound_enabled); }
            if (in.repeat & KEY_DUP)   { l.dx_cursor = (l.dx_cursor + 5) % 6; audio::play_tick(ctx.config.sound_enabled); }
            int pick = (in.down & KEY_A) ? l.dx_cursor : -1;
            if (in.touch_up) {
                if (Rect{8, 30, 66, 20}.contains(in.last_tx, in.last_ty)) { l.choosing_dx = false; audio::play_tick(ctx.config.sound_enabled); return; }
                for (int i = 0; i < 6; ++i) {
                    if (Rect{10 + (i % 2) * 154, 58 + (i / 2) * 44, 146, 38}.contains(in.last_tx, in.last_ty)) { pick = i; break; }
                }
            }
            if (pick >= 0) {
                l.answered = true; ++l.total;
                l.correct = (pick == (l.case_idx % 6));
                if (l.correct) { ++l.score; ++ctx.stats.sim_completed; ctx.dirty_save = true; persist_if_dirty(ctx); audio::play_confirm(ctx.config.sound_enabled); }
                else audio::play_error(ctx.config.sound_enabled);
            }
            return;
        }

        if (in.down & KEY_X) { l.back_view = !l.back_view; audio::play_tick(ctx.config.sound_enabled); return; }
        if (std::abs(in.cpad_dx) > 0.05f) l.cur_x = std::clamp(l.cur_x + static_cast<int>(in.cpad_dx * 3.5f), 28, 146);
        if (std::abs(in.cpad_dy) > 0.05f) l.cur_y = std::clamp(l.cur_y - static_cast<int>(in.cpad_dy * 3.5f), 62, 152);
        if (in.repeat & KEY_DLEFT)  l.cur_x = std::max(28,  l.cur_x - 5);
        if (in.repeat & KEY_DRIGHT) l.cur_x = std::min(146, l.cur_x + 5);
        if (in.repeat & KEY_DUP)    l.cur_y = std::max(62,  l.cur_y - 5);
        if (in.repeat & KEY_DDOWN)  l.cur_y = std::min(152, l.cur_y + 5);
        if (in.touch_held && Rect{16, 54, 144, 146}.contains(in.touch_x, in.touch_y)) {
            l.cur_x = std::clamp(in.touch_x, 28, 146);
            l.cur_y = std::clamp(in.touch_y, 62, 152);
        }
        double d = std::hypot(static_cast<double>(l.cur_x - sc.fx), static_cast<double>(l.cur_y - sc.fy));
        l.proximity = static_cast<float>(std::clamp(1.0 - d / 82.0, 0.18, 1.0));

        if (in.down & KEY_A) { l.choosing_dx = true; l.dx_cursor = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.touch_up) {
            if (Rect{176, 108, 136, 26}.contains(in.last_tx, in.last_ty)) { l.back_view = !l.back_view; audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{176, 140, 136, 30}.contains(in.last_tx, in.last_ty)) { l.choosing_dx = true; l.dx_cursor = 0; audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{176, 176, 136, 24}.contains(in.last_tx, in.last_ty)) { ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return; }
        }
        return;
    }

    // 3. PUPIL PENLIGHT & TOXIDROME DETECTIVE
    if (ctx.hands_on == HandsOnMode::PupilTox) {
        auto& p = ctx.pupil_sim;
        if (in.down & KEY_B) {
            if (p.choosing_dx && !p.answered) { p.choosing_dx = false; audio::play_tick(ctx.config.sound_enabled); return; }
            ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return;
        }
        if (p.answered) {
            if ((in.down & KEY_A) || (in.touch_up && in.last_ty >= 164 && in.last_ty < 210)) {
                init_pupil(ctx, (p.case_idx + 1) % 6); audio::play_tick(ctx.config.sound_enabled);
            }
            return;
        }
        if (p.choosing_dx) {
            if (in.repeat & KEY_DDOWN) { p.dx_cursor = (p.dx_cursor + 1) % 6; audio::play_tick(ctx.config.sound_enabled); }
            if (in.repeat & KEY_DUP)   { p.dx_cursor = (p.dx_cursor + 5) % 6; audio::play_tick(ctx.config.sound_enabled); }
            int pick = (in.down & KEY_A) ? p.dx_cursor : -1;
            if (in.touch_up) {
                if (Rect{8, 30, 66, 20}.contains(in.last_tx, in.last_ty)) { p.choosing_dx = false; audio::play_tick(ctx.config.sound_enabled); return; }
                for (int i = 0; i < 6; ++i) {
                    if (Rect{10 + (i % 2) * 154, 58 + (i / 2) * 44, 146, 38}.contains(in.last_tx, in.last_ty)) { pick = i; break; }
                }
            }
            if (pick >= 0) {
                p.answered = true; ++p.total;
                p.correct = (pick == (p.case_idx % 6));
                if (p.correct) { ++p.score; ++ctx.stats.sim_completed; ctx.dirty_save = true; persist_if_dirty(ctx); audio::play_confirm(ctx.config.sound_enabled); }
                else audio::play_error(ctx.config.sound_enabled);
            }
            return;
        }

        if (in.down & KEY_DLEFT)  { p.light_eye = (p.light_eye == 1) ? 0 : 1; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.down & KEY_DRIGHT) { p.light_eye = (p.light_eye == 2) ? 0 : 2; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.down & KEY_X)      { p.light_eye = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.down & KEY_A)      { p.choosing_dx = true; p.dx_cursor = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.touch_up) {
            if (Rect{14,  58, 138, 76}.contains(in.last_tx, in.last_ty)) { p.light_eye = (p.light_eye == 1) ? 0 : 1; audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{168, 58, 138, 76}.contains(in.last_tx, in.last_ty)) { p.light_eye = (p.light_eye == 2) ? 0 : 2; audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{14, 150, 194, 34}.contains(in.last_tx, in.last_ty)) { p.choosing_dx = true; p.dx_cursor = 0; audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{216,150,  90, 34}.contains(in.last_tx, in.last_ty)) { ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return; }
        }
        return;
    }

    // 4. EMERGENCY PROCEDURE & eFAST LANDMARKS
    if (ctx.hands_on == HandsOnMode::ProcTargets) {
        auto& p = ctx.proc_sim;
        if (in.down & KEY_B) { ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.down & KEY_X) { p.show_hints = !p.show_hints; audio::play_tick(ctx.config.sound_enabled); return; }
        if (p.finished) {
            if ((in.down & KEY_A) || (in.touch_up && in.last_ty > 150)) { init_proc(ctx); audio::play_confirm(ctx.config.sound_enabled); }
            return;
        }
        if (std::abs(in.cpad_dx) > 0.05f) p.cur_x = std::clamp(p.cur_x + static_cast<int>(in.cpad_dx * 3.5f), 20, 152);
        if (std::abs(in.cpad_dy) > 0.05f) p.cur_y = std::clamp(p.cur_y - static_cast<int>(in.cpad_dy * 3.5f), 56, 198);
        if (in.repeat & KEY_DLEFT)  p.cur_x = std::max(20,  p.cur_x - 4);
        if (in.repeat & KEY_DRIGHT) p.cur_x = std::min(152, p.cur_x + 4);
        if (in.repeat & KEY_DUP)    p.cur_y = std::max(56,  p.cur_y - 4);
        if (in.repeat & KEY_DDOWN)  p.cur_y = std::min(198, p.cur_y + 4);

        bool place_now = (in.down & KEY_A) != 0;
        if (in.touch_up) {
            if (Rect{176, 148, 136, 24}.contains(in.last_tx, in.last_ty)) { p.show_hints = !p.show_hints; audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{176, 178, 136, 24}.contains(in.last_tx, in.last_ty)) { ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{12, 52, 152, 154}.contains(in.last_tx, in.last_ty))  { p.cur_x = in.last_tx; p.cur_y = in.last_ty; place_now = true; }
        }
        if (place_now) {
            const auto& tgt = kProcTargets[p.step];
            ++p.attempts;
            double d = std::hypot(static_cast<double>(p.cur_x - tgt.tx), static_cast<double>(p.cur_y - tgt.ty));
            if (d <= 22.0) {
                p.placed[p.step] = true; ++p.correct; p.last_wrong = false;
                p.feedback = std::string("✓ ") + tgt.full_note;
                audio::play_confirm(ctx.config.sound_enabled);
                ++p.step;
                if (p.step >= 8) {
                    p.finished = true;
                    ++ctx.stats.sim_completed; ctx.dirty_save = true; persist_if_dirty(ctx);
                }
            } else {
                p.last_wrong = true; p.feedback = tgt.err_tip;
                audio::play_error(ctx.config.sound_enabled);
            }
        }
        return;
    }

    // 5. NEW: LAB & GÖRÜNTÜLEME VAKA AVCISI
    if (ctx.hands_on == HandsOnMode::LabRadCase) {
        auto& lr = ctx.labrad_sim;
        const auto& lc = kLabRadCases[lr.case_idx % 10];
        if (in.down & KEY_B) { ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return; }
        if (lr.answered) {
            if ((in.down & KEY_A) || (in.touch_up && in.last_ty >= 54 && in.last_ty < 210)) {
                init_labrad(ctx, (lr.case_idx + 1) % 10); audio::play_tick(ctx.config.sound_enabled);
            }
            return;
        }
        if (in.repeat & KEY_DDOWN) { lr.cursor = (lr.cursor + 1) % 4; audio::play_tick(ctx.config.sound_enabled); }
        if (in.repeat & KEY_DUP)   { lr.cursor = (lr.cursor + 3) % 4; audio::play_tick(ctx.config.sound_enabled); }
        int pick = (in.down & KEY_A) ? lr.cursor : -1;
        if (in.touch_up) {
            if (Rect{8, 30, 64, 20}.contains(in.last_tx, in.last_ty))   { ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{220, 30, 92, 20}.contains(in.last_tx, in.last_ty)) { init_labrad(ctx, (lr.case_idx + 1) % 10); audio::play_tick(ctx.config.sound_enabled); return; }
            for (int i = 0; i < 4; ++i) {
                if (Rect{8, 56 + i * 33, 304, 30}.contains(in.last_tx, in.last_ty)) { lr.cursor = i; pick = i; break; }
            }
        }
        if (pick >= 0) {
            lr.answered = true; ++lr.total;
            lr.correct = (pick == lc.correct_idx);
            if (lr.correct) { ++lr.score; ++ctx.stats.sim_completed; ctx.dirty_save = true; persist_if_dirty(ctx); audio::play_confirm(ctx.config.sound_enabled); }
            else audio::play_error(ctx.config.sound_enabled);
        }
        return;
    }

    // 5. ACTIVE QUIZ SESSION (Random Non-Repeating 10 Questions!)
    if (ctx.quiz.active) {
        if (ctx.quiz.finished) {
            if (in.down & KEY_B) { ctx.quiz.active = false; audio::play_tick(ctx.config.sound_enabled); return; }
            if (in.down & KEY_A) {
                uint32_t seed = static_cast<uint32_t>(std::time(nullptr)) ^ (ctx.frame_tick * 2654435761u);
                ctx.quiz.start(ctx.quiz.mode, seed);
                audio::play_confirm(ctx.config.sound_enabled);
                return;
            }
            if (in.touch_up) {
                if (Rect{16, 164, 138, 34}.contains(in.last_tx, in.last_ty)) {
                    uint32_t seed = static_cast<uint32_t>(std::time(nullptr)) ^ (ctx.frame_tick * 2654435761u);
                    ctx.quiz.start(ctx.quiz.mode, seed); audio::play_confirm(ctx.config.sound_enabled);
                } else if (Rect{166, 164, 138, 34}.contains(in.last_tx, in.last_ty)) {
                    ctx.quiz.active = false; audio::play_tick(ctx.config.sound_enabled);
                }
            }
            return;
        }
        if (in.down & KEY_B) { ctx.quiz.active = false; persist_if_dirty(ctx); audio::play_tick(ctx.config.sound_enabled); return; }
        if (ctx.quiz.answered) {
            if ((in.down & KEY_A) || (in.touch_up && in.last_ty >= 54 && in.last_ty < 210)) {
                ctx.quiz.advance(); audio::play_tick(ctx.config.sound_enabled);
            }
            return;
        }
        if (in.repeat & KEY_DDOWN) { ctx.quiz_cursor = (ctx.quiz_cursor + 1) % 4; audio::play_tick(ctx.config.sound_enabled); }
        if (in.repeat & KEY_DUP)   { ctx.quiz_cursor = (ctx.quiz_cursor + 3) % 4; audio::play_tick(ctx.config.sound_enabled); }
        int pick = (in.down & KEY_A) ? ctx.quiz_cursor : -1;
        if (in.touch_up) {
            if (Rect{238, 30, 74, 20}.contains(in.last_tx, in.last_ty)) { ctx.quiz.active = false; persist_if_dirty(ctx); audio::play_tick(ctx.config.sound_enabled); return; }
            for (int i = 0; i < 4; ++i) {
                if (Rect{8, 55 + i * 33, 304, 30}.contains(in.last_tx, in.last_ty)) { pick = i; break; }
            }
        }
        if (pick >= 0) {
            bool ok = ctx.quiz.submit(pick, ctx.stats);
            ctx.dirty_save = true; persist_if_dirty(ctx);
            if (ok) audio::play_confirm(ctx.config.sound_enabled);
            else    audio::play_error(ctx.config.sound_enabled);
        }
        return;
    }

    // 6. PRATİK HUB: Row 0 = [Testler | Uygulama], Rows 1..4 (Tests) or 1..5 (HandsOn scrollable)!
    bool in_tests = (ctx.practice_sub == PracticeSub::Tests);
    int max_foc = in_tests ? 4 : kHandsOnCount;
    if (in.repeat & KEY_DUP) {
        if (ctx.practice_focus > 0) --ctx.practice_focus;
        if (!in_tests && ctx.practice_focus >= 1 && (ctx.practice_focus - 1) < ctx.practice_scroll) ctx.practice_scroll = ctx.practice_focus - 1;
        audio::play_tick(ctx.config.sound_enabled); return;
    }
    if (in.repeat & KEY_DDOWN) {
        if (ctx.practice_focus < max_foc) ++ctx.practice_focus;
        if (!in_tests && ctx.practice_focus >= 1 && (ctx.practice_focus - 1) >= ctx.practice_scroll + 4) ctx.practice_scroll = (ctx.practice_focus - 1) - 3;
        audio::play_tick(ctx.config.sound_enabled); return;
    }
    if (in.down & (KEY_DLEFT | KEY_DRIGHT)) {
        ctx.practice_sub = in_tests ? PracticeSub::HandsOn : PracticeSub::Tests;
        ctx.practice_scroll = 0;
        if (ctx.practice_focus > (ctx.practice_sub == PracticeSub::Tests ? 4 : kHandsOnCount)) ctx.practice_focus = 1;
        audio::play_tick(ctx.config.sound_enabled); return;
    }
    int launch = ((in.down & KEY_A) && ctx.practice_focus >= 1) ? (ctx.practice_focus - 1) : -1;
    if (in.touch_up) {
        if (Rect{8,   30, 148, 20}.contains(in.last_tx, in.last_ty)) { ctx.practice_sub = PracticeSub::Tests;   ctx.practice_focus = 1; ctx.practice_scroll = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (Rect{164, 30, 148, 20}.contains(in.last_tx, in.last_ty)) { ctx.practice_sub = PracticeSub::HandsOn; ctx.practice_focus = 1; ctx.practice_scroll = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        int cnt = in_tests ? 4 : kHandsOnCount;
        int scr = in_tests ? 0 : ctx.practice_scroll;
        for (int v = 0; v < 4; ++v) {
            int idx = scr + v;
            if (idx >= cnt) break;
            if (Rect{8, 56 + v * 36, 304, 33}.contains(in.last_tx, in.last_ty)) { ctx.practice_focus = 1 + idx; launch = idx; break; }
        }
    }
    if (launch >= 0) {
        if (ctx.practice_sub == PracticeSub::Tests) {
            ctx.quiz_cursor = 0;
            uint32_t seed = static_cast<uint32_t>(std::time(nullptr)) ^ (ctx.frame_tick * 2654435761u);
            ctx.quiz.start(static_cast<QuizMode>(launch), seed);
            audio::play_confirm(ctx.config.sound_enabled);
        } else {
            launch_hands_on(ctx, static_cast<HandsOnMode>(launch + 1));
            audio::play_confirm(ctx.config.sound_enabled);
        }
    }
}

// =============================================================================
// BOTTOM SCREEN RENDERING FOR TAB 4: PRATİK
// =============================================================================
void render_practice_tab(const UiContext& ctx, const ThemeTokens& t) {
    Color ink = theme::ink_on_accent(t.mode);

    // 1. 9-QUADRANT ABDOMEN PALPATION
    if (ctx.hands_on == HandsOnMode::AbdomenPalp) {
        const auto& a = ctx.abd_sim;
        if (a.choosing_dx || a.answered) {
            ui::draw_card(8, 30, 66, 20, t.border, t.surface, t.bg);
            font::draw_line("← Palpe", 41.0f, 34.0f, 0.50f, true, t.text_primary, font::Align::Center, 60.0f);
            font::draw_line("Akut Batın Tanısını Seç:", 196.0f, 34.0f, 0.56f, true, t.accent, font::Align::Center, 210.0f);
            for (int i = 0; i < 6; ++i) {
                int bx = 10 + (i % 2) * 154, by = 58 + (i / 2) * 44;
                Color bdr = t.border, fl = t.surface, txt = t.text_primary;
                if (a.answered && i == (a.case_idx % 6)) { bdr = t.ok; fl = blend_color(t.surface, t.ok, 55); txt = t.ok; }
                else if (!a.answered && a.dx_cursor == i) { bdr = t.accent; fl = t.surface_alt; }
                ui::draw_card(bx, by, 146, 38, bdr, fl, t.bg);
                if (!a.answered && a.dx_cursor == i) draw_focus_ring(bx, by, 146, 38, t.warn);
                font::draw_wrapped(kAbdCases[i].dx, static_cast<float>(bx + 8), static_cast<float>(by + 6), 132.0f, static_cast<float>(by + 4), static_cast<float>(by + 36), 0.50f, true, txt);
            }
            if (a.answered) {
                ui::draw_card(48, 188, 224, 20, t.accent, t.accent, t.bg);
                font::draw_line("Sonraki Vaka → (A / Dokun)", 160.0f, 191.0f, 0.54f, true, ink, font::Align::Center, 214.0f);
            }
            return;
        }
        font::draw_line("Karın 9 Kadran — Dokun veya D-Pad + A ile Palpe Et", 160.0f, 34.0f, 0.48f, true, t.accent, font::Align::Center, 304.0f);
        static constexpr const char* kQL[9] = {"Sağ Üst", "Epigast", "Sol Üst", "Sağ Yan", "Göbek", "Sol Yan", "Sağ Alt", "Suprap.", "Sol Alt"};
        const auto& sc = kAbdCases[a.case_idx % 6];
        for (int i = 0; i < 9; ++i) {
            int qx = 12 + (i % 3) * 52, qy = 56 + (i / 3) * 46;
            bool sel = (a.sel_quad == i);
            int p = sc.pain_map[i];
            Color fl = t.surface, bdr = sel ? t.accent : t.border;
            if (a.pressed[i]) {
                fl = (p >= 3) ? blend_color(t.surface, t.danger, 65) : ((p >= 1) ? blend_color(t.surface, t.warn, 45) : blend_color(t.surface, t.ok, 28));
            }
            ui::draw_card(qx, qy, 48, 42, bdr, fl, t.bg);
            if (sel) draw_focus_ring(qx, qy, 48, 42, t.warn);
            font::draw_line(kQL[i], static_cast<float>(qx + 24), static_cast<float>(qy + 14), 0.44f, true, t.text_primary, font::Align::Center, 44.0f);
        }
        ui::draw_card(176, 56, 136, 26, a.murphy_done ? t.accent : t.border, t.surface, t.bg);
        font::draw_line("Murphy Testi Yap", 244.0f, 63.0f, 0.50f, true, t.text_primary, font::Align::Center, 128.0f);
        ui::draw_card(176, 88, 136, 26, a.cva_done ? t.accent : t.border, t.surface, t.bg);
        font::draw_line("CVA (Böbrek) Bak", 244.0f, 95.0f, 0.50f, true, t.text_primary, font::Align::Center, 128.0f);
        ui::draw_card(176, 134, 136, 30, t.accent, t.accent, t.bg);
        font::draw_line("Tanı Seç (X)", 244.0f, 142.0f, 0.60f, true, ink, font::Align::Center, 128.0f);
        ui::draw_card(176, 172, 136, 24, t.border, t.surface, t.bg);
        font::draw_line("← Menü (B)", 244.0f, 178.0f, 0.50f, false, t.text_secondary, font::Align::Center, 128.0f);
        return;
    }

    // 2. LUNG AUSCULTATION
    if (ctx.hands_on == HandsOnMode::LungAuscult) {
        const auto& l = ctx.lung_sim;
        if (l.choosing_dx || l.answered) {
            ui::draw_card(8, 30, 66, 20, t.border, t.surface, t.bg);
            font::draw_line("← Dinle", 41.0f, 34.0f, 0.50f, true, t.text_primary, font::Align::Center, 60.0f);
            font::draw_line("Akciğer Sesi Tanısını Seç:", 196.0f, 34.0f, 0.56f, true, t.accent, font::Align::Center, 210.0f);
            for (int i = 0; i < 6; ++i) {
                int bx = 10 + (i % 2) * 154, by = 58 + (i / 2) * 44;
                Color bdr = t.border, fl = t.surface, txt = t.text_primary;
                if (l.answered && i == (l.case_idx % 6)) { bdr = t.ok; fl = blend_color(t.surface, t.ok, 55); txt = t.ok; }
                else if (!l.answered && l.dx_cursor == i) { bdr = t.accent; fl = t.surface_alt; }
                ui::draw_card(bx, by, 146, 38, bdr, fl, t.bg);
                if (!l.answered && l.dx_cursor == i) draw_focus_ring(bx, by, 146, 38, t.warn);
                font::draw_wrapped(kLungCases[i].dx, static_cast<float>(bx + 8), static_cast<float>(by + 6), 132.0f, static_cast<float>(by + 4), static_cast<float>(by + 36), 0.48f, true, txt);
            }
            if (l.answered) {
                ui::draw_card(48, 188, 224, 20, t.accent, t.accent, t.bg);
                font::draw_line("Sonraki Hasta → (A / Dokun)", 160.0f, 191.0f, 0.54f, true, ink, font::Align::Center, 214.0f);
            }
            return;
        }
        draw_body_outline(16, 52, l.back_view, t);
        static constexpr int kPtsX[6] = {62, 110, 60, 112, 56, 116};
        static constexpr int kPtsY[6] = {80, 80,  100, 100, 118, 118};
        for (int i = 0; i < 6; ++i) ui::fill_circle(kPtsX[i], kPtsY[i], 4, t.surface_alt);
        // Stethoscope Bell
        ui::fill_circle(l.cur_x, l.cur_y, 9, t.ecg_caliper);
        ui::fill_circle(l.cur_x, l.cur_y, 6, t.surface);
        ui::fill_circle(l.cur_x, l.cur_y, 3, t.danger);

        ui::draw_card(176, 32, 136, 70, t.border, t.surface, t.bg);
        font::draw_line("Akciğer Oskültasyonu", 244.0f, 38.0f, 0.50f, true, t.accent, font::Align::Center, 128.0f);
        font::draw_line("Stetoskopu gezdir & dinle!", 244.0f, 56.0f, 0.45f, false, t.text_secondary, font::Align::Center, 128.0f);
        int bw = static_cast<int>(116.0f * l.proximity);
        ui::draw_card(186, 78, 116, 14, t.border, t.bg, t.surface);
        ui::fill_rect(188, 80, std::max(4, bw - 4), 10, l.proximity > 0.7f ? t.ok : t.warn);

        ui::draw_card(176, 108, 136, 26, t.border, t.surface, t.bg);
        font::draw_line(l.back_view ? "Yüz: SIRT (X: Ön)" : "Yüz: ÖN (X: Sırt)", 244.0f, 115.0f, 0.48f, true, t.text_primary, font::Align::Center, 128.0f);
        ui::draw_card(176, 140, 136, 30, t.accent, t.accent, t.bg);
        font::draw_line("Tanı Seç (A)", 244.0f, 148.0f, 0.62f, true, ink, font::Align::Center, 128.0f);
        ui::draw_card(176, 176, 136, 24, t.border, t.surface, t.bg);
        font::draw_line("← Menü (B)", 244.0f, 182.0f, 0.50f, false, t.text_secondary, font::Align::Center, 128.0f);
        return;
    }

    // 3. PUPIL PENLIGHT & TOXIDROME DETECTIVE
    if (ctx.hands_on == HandsOnMode::PupilTox) {
        const auto& p = ctx.pupil_sim;
        if (p.choosing_dx || p.answered) {
            ui::draw_card(8, 30, 66, 20, t.border, t.surface, t.bg);
            font::draw_line("← Fener", 41.0f, 34.0f, 0.50f, true, t.text_primary, font::Align::Center, 60.0f);
            font::draw_line("Tanı & Antidotu Seç:", 196.0f, 34.0f, 0.56f, true, t.accent, font::Align::Center, 210.0f);
            for (int i = 0; i < 6; ++i) {
                int bx = 10 + (i % 2) * 154, by = 58 + (i / 2) * 44;
                Color bdr = t.border, fl = t.surface, txt = t.text_primary;
                if (p.answered && i == (p.case_idx % 6)) { bdr = t.ok; fl = blend_color(t.surface, t.ok, 55); txt = t.ok; }
                else if (!p.answered && p.dx_cursor == i) { bdr = t.accent; fl = t.surface_alt; }
                ui::draw_card(bx, by, 146, 38, bdr, fl, t.bg);
                if (!p.answered && p.dx_cursor == i) draw_focus_ring(bx, by, 146, 38, t.warn);
                font::draw_wrapped(kPupilCases[i].dx, static_cast<float>(bx + 8), static_cast<float>(by + 6), 132.0f, static_cast<float>(by + 4), static_cast<float>(by + 36), 0.46f, true, txt);
            }
            if (p.answered) {
                ui::draw_card(48, 188, 224, 20, t.accent, t.accent, t.bg);
                font::draw_line("Sonraki Hasta → (A / Dokun)", 160.0f, 191.0f, 0.54f, true, ink, font::Align::Center, 214.0f);
            }
            return;
        }
        font::draw_line("Işık Fenerini Sağ / Sol Göze Tut — Üst Ekrandan Refleksi İzle!", 160.0f, 34.0f, 0.46f, true, t.accent, font::Align::Center, 306.0f);
        bool l1 = (p.light_eye == 1), l2 = (p.light_eye == 2);
        ui::draw_card(14,  58, 138, 76, l1 ? t.warn : t.border, l1 ? blend_color(t.surface, t.warn, 55) : t.surface, t.bg);
        font::draw_line("SAĞ GÖZE IŞIK", 83.0f, 76.0f, 0.56f, true, l1 ? t.warn : t.text_primary, font::Align::Center, 128.0f);
        font::draw_line(l1 ? "FENER AÇIK! (←)" : "Dokun veya ←", 83.0f, 102.0f, 0.46f, false, t.text_secondary, font::Align::Center, 128.0f);

        ui::draw_card(168, 58, 138, 76, l2 ? t.warn : t.border, l2 ? blend_color(t.surface, t.warn, 55) : t.surface, t.bg);
        font::draw_line("SOL GÖZE IŞIK", 237.0f, 76.0f, 0.56f, true, l2 ? t.warn : t.text_primary, font::Align::Center, 128.0f);
        font::draw_line(l2 ? "FENER AÇIK! (→)" : "Dokun veya →", 237.0f, 102.0f, 0.46f, false, t.text_secondary, font::Align::Center, 128.0f);

        ui::draw_card(14,  150, 194, 34, t.accent, t.accent, t.bg);
        font::draw_line("Tanı & Antidot Seç (A)", 111.0f, 160.0f, 0.60f, true, ink, font::Align::Center, 184.0f);
        ui::draw_card(216, 150,  90, 34, t.border, t.surface, t.bg);
        font::draw_line("← Menü (B)", 261.0f, 160.0f, 0.54f, false, t.text_secondary, font::Align::Center, 82.0f);
        return;
    }

    // 4. EMERGENCY PROCEDURE & eFAST LANDMARKS
    if (ctx.hands_on == HandsOnMode::ProcTargets) {
        const auto& p = ctx.proc_sim;
        draw_body_outline(16, 52, false, t);
        for (int i = 0; i < p.step && i < 8; ++i) {
            ui::fill_circle(kProcTargets[i].tx, kProcTargets[i].ty, 5, kProcTargets[i].clr);
            ui::fill_circle(kProcTargets[i].tx, kProcTargets[i].ty, 2, Color::hex(0xFFFFFF));
        }
        if (!p.finished && p.show_hints) {
            const auto& cur = kProcTargets[p.step];
            ui::fill_circle(cur.tx, cur.ty, 9, blend_color(t.bg, t.ok, 85));
            ui::fill_circle(cur.tx, cur.ty, 5, t.bg);
        }
        if (!p.finished) {
            ui::hline(p.cur_x - 6, p.cur_y, 13, t.warn);
            ui::vline(p.cur_x, p.cur_y - 6, 13, t.warn);
        }

        ui::draw_card(176, 36, 136, 104, t.border, t.surface, t.bg);
        char pr[32];
        std::snprintf(pr, sizeof(pr), "İlerleme: %d / 8", p.step);
        font::draw_line(pr, 244.0f, 44.0f, 0.56f, true, t.text_primary, font::Align::Center, 126.0f);
        if (!p.finished) {
            const auto& cur = kProcTargets[p.step];
            ui::fill_circle(244, 76, 10, cur.clr);
            font::draw_line(cur.code, 244.0f, 94.0f, 0.56f, true, t.accent, font::Align::Center, 126.0f);
            font::draw_line("Doğru noktaya dokun!", 244.0f, 114.0f, 0.44f, false, t.text_muted, font::Align::Center, 126.0f);
        } else {
            font::draw_line("8/8 TAMAM!", 244.0f, 82.0f, 0.64f, true, t.ok, font::Align::Center, 126.0f);
            font::draw_line("A: Tekrar Dene", 244.0f, 108.0f, 0.48f, false, t.text_secondary, font::Align::Center, 126.0f);
        }
        ui::draw_card(176, 148, 136, 24, t.border, t.surface, t.bg);
        font::draw_line(p.show_hints ? "Kılavuz: Açık (X)" : "Kılavuz: Kapalı (X)", 244.0f, 154.0f, 0.48f, true, t.text_secondary, font::Align::Center, 128.0f);
        ui::draw_card(176, 178, 136, 24, t.border, t.surface, t.bg);
        font::draw_line("← Menüye Dön (B)", 244.0f, 184.0f, 0.50f, false, t.text_secondary, font::Align::Center, 128.0f);
        return;
    }

    // 5. NEW: LAB & GÖRÜNTÜLEME VAKA AVCISI
    if (ctx.hands_on == HandsOnMode::LabRadCase) {
        const auto& lr = ctx.labrad_sim;
        const auto& lc = kLabRadCases[lr.case_idx % 10];
        ui::draw_card(8,   30, 64, 20, t.border, t.surface, t.bg);
        font::draw_line("← Menü", 40.0f, 34.0f, 0.50f, true, t.text_primary, font::Align::Center, 60.0f);
        char lh[32];
        std::snprintf(lh, sizeof(lh), "Vaka %d/10", (lr.case_idx % 10) + 1);
        font::draw_line(lh, 146.0f, 34.0f, 0.56f, true, t.accent, font::Align::Center, 120.0f);
        ui::draw_card(220, 30, 92, 20, t.accent, t.accent_subtle, t.bg);
        font::draw_line("Sonraki →", 266.0f, 34.0f, 0.48f, true, t.accent, font::Align::Center, 86.0f);

        static constexpr const char* kLet[4] = {"A", "B", "C", "D"};
        for (int i = 0; i < 4; ++i) {
            int y = 56 + i * 33;
            Color bdr = t.border, fl = t.surface, txt = t.text_primary;
            if (lr.answered) {
                if (i == lc.correct_idx) { bdr = t.ok; fl = blend_color(t.surface, t.ok, 55); txt = t.ok; }
                else if (i == lr.cursor) { bdr = t.danger; fl = blend_color(t.surface, t.danger, 55); txt = t.danger; }
            } else if (lr.cursor == i) { bdr = t.accent; fl = t.surface_alt; }
            ui::draw_card(8, y, 304, 30, bdr, fl, t.bg);
            if (!lr.answered && lr.cursor == i) draw_focus_ring(8, y, 304, 30, t.warn);
            ui::draw_card(14, y + 6, 18, 18, bdr, t.bg, fl);
            font::draw_line(kLet[i], 23.0f, static_cast<float>(y + 8), 0.54f, true, txt, font::Align::Center, 16.0f);
            font::draw_line(lc.opts[i], 38.0f, static_cast<float>(y + 7), 0.52f, true, txt, font::Align::Left, 266.0f);
        }
        if (lr.answered) {
            ui::draw_card(48, 188, 224, 20, t.accent, t.accent, t.bg);
            font::draw_line("Sonraki Vaka → (A / Dokun)", 160.0f, 191.0f, 0.54f, true, ink, font::Align::Center, 214.0f);
        } else {
            font::draw_line("Üst ekrandaki lab/görüntüleme verisini yorumla!", 160.0f, 193.0f, 0.48f, false, t.text_muted, font::Align::Center, 304.0f);
        }
        return;
    }

    // 5. ACTIVE QUIZ SESSION
    if (ctx.quiz.active) {
        if (ctx.quiz.finished) {
            ui::draw_card(16, 42, 288, 108, t.accent, t.surface, t.bg);
            font::draw_line("Test Tamamlandı!", 160.0f, 56.0f, 0.84f, true, t.accent, font::Align::Center, 260.0f);
            char s1[64], s2[64];
            std::snprintf(s1, sizeof(s1), "Skor: %u puan", static_cast<unsigned>(ctx.quiz.score));
            std::snprintf(s2, sizeof(s2), "Doğru: %u / 10  ·  En İyi Seri: %u",
                          static_cast<unsigned>(ctx.quiz.correct_count), static_cast<unsigned>(ctx.stats.best_streak));
            font::draw_line(s1, 160.0f, 88.0f, 0.72f, true, t.text_primary, font::Align::Center, 260.0f);
            font::draw_line(s2, 160.0f, 114.0f, 0.58f, false, t.text_secondary, font::Align::Center, 260.0f);
            ui::draw_card(16,  164, 138, 34, t.accent, t.accent, t.bg);
            font::draw_line("Tekrar (A)", 85.0f, 174.0f, 0.64f, true, ink, font::Align::Center, 130.0f);
            ui::draw_card(166, 164, 138, 34, t.border, t.surface, t.bg);
            font::draw_line("Menü (B)", 235.0f, 174.0f, 0.64f, false, t.text_secondary, font::Align::Center, 130.0f);
            return;
        }
        char qh[48];
        std::snprintf(qh, sizeof(qh), "Soru %d/10 · Skor: %u · ×%u", ctx.quiz.question_num, static_cast<unsigned>(ctx.quiz.score), static_cast<unsigned>(ctx.quiz.combo));
        font::draw_line(qh, 12.0f, 34.0f, 0.54f, true, t.accent, font::Align::Left, 220.0f);
        ui::draw_card(238, 30, 74, 20, t.border, t.surface, t.bg);
        font::draw_line("Bitir (B)", 275.0f, 34.0f, 0.50f, false, t.text_secondary, font::Align::Center, 70.0f);

        static constexpr const char* kLet[4] = {"A", "B", "C", "D"};
        const auto& qi = ctx.quiz.current_item();
        for (int i = 0; i < 4; ++i) {
            int y = 55 + i * 33;
            const char* lbl = qi.options[ctx.quiz.opt_map[static_cast<size_t>(i)]];
            Color bdr = t.border, fl = t.surface, txt = t.text_primary;
            if (ctx.quiz.answered) {
                if (i == ctx.quiz.correct_slot)      { bdr = t.ok;     fl = blend_color(t.surface, t.ok, 55);     txt = t.ok; }
                else if (i == ctx.quiz.picked_slot)  { bdr = t.danger; fl = blend_color(t.surface, t.danger, 55); txt = t.danger; }
            } else if (ctx.quiz_cursor == i)         { bdr = t.accent; fl = t.surface_alt; }
            ui::draw_card(8, y, 304, 30, bdr, fl, t.bg);
            if (!ctx.quiz.answered && ctx.quiz_cursor == i) draw_focus_ring(8, y, 304, 30, t.warn);
            ui::draw_card(14, y + 6, 18, 18, bdr, t.bg, fl);
            font::draw_line(kLet[i], 23.0f, static_cast<float>(y + 8), 0.54f, true, txt, font::Align::Center, 16.0f);
            font::draw_line(lbl, 38.0f, static_cast<float>(y + 7), 0.54f, true, txt, font::Align::Left, 266.0f);
        }
        if (ctx.quiz.answered) {
            ui::draw_card(48, 188, 224, 20, t.accent, t.accent, t.bg);
            font::draw_line("Sonraki Soru → (A / Dokun)", 160.0f, 191.0f, 0.54f, true, ink, font::Align::Center, 214.0f);
        } else {
            font::draw_line("Dokun veya ↑/↓ + A ile cevapla", 160.0f, 193.0f, 0.48f, false, t.text_muted, font::Align::Center, 300.0f);
        }
        return;
    }

    // 6. PRATİK HUB: [Testler | Uygulama]
    bool is_tests = (ctx.practice_sub == PracticeSub::Tests);
    bool top_foc  = (ctx.practice_focus == 0);
    ui::draw_card(8,   30, 148, 20, is_tests ? t.accent : t.border, is_tests ? t.accent : t.surface, t.bg);
    ui::draw_card(164, 30, 148, 20, !is_tests ? t.accent : t.border, !is_tests ? t.accent : t.surface, t.bg);
    if (top_foc) draw_focus_ring(is_tests ? 8 : 164, 30, 148, 20, t.warn);
    font::draw_line(is_tests && top_foc ? "← Testler →" : "Testler",     82.0f,  34.0f, 0.54f, is_tests,  is_tests ? ink : t.text_secondary, font::Align::Center, 140.0f);
    font::draw_line(!is_tests && top_foc ? "← Uygulama →" : "Uygulama", 238.0f, 34.0f, 0.54f, !is_tests, !is_tests ? ink : t.text_secondary, font::Align::Center, 140.0f);

    struct Card { const char* title; const char* sub; Color clr; };
    Card tests_c[4] = {
        {"Kırmızı Bayrak & Acil Yönetim", "32 ölümcül vaka · Her tur rastgele 10!",     t.danger},
        {"UÇEP & Staj Sözlü/Teorik",      "32 çıkmış & UÇEP sorusundan rastgele 10!",   t.accent},
        {"İlaç, Reçete & Antidot Testi",  "32 soru · Doz, kontrendikasyon & antidot!",  t.ok},
        {"Lab, AKG & Görüntüleme Yorumu", "32 soru · AKG, BOS, MR DWI, BT, PAAC!",      t.warn}
    };
    Card hands_c[kHandsOnCount] = {
        {"Karın Palpasyonu (9 Kadran)",   "6 akut batın · Murphy, Rovsing & CVA!",      t.danger},
        {"Akciğer Oskültasyonu (Canlı)",  "8 odak · ndsp ral, wheezing, stridor, Pnx!", t.ecg_caliper},
        {"Pupil Feneri & Toksidrom",      "Işık tut, refleksi gör -> Tanı & Antidot!",  t.warn},
        {"Acil Girişim & eFAST Noktaları","İğne/Tüp, IM Adrenalin, eFAST 4 pencere!",   t.ok},
        {"Lab & Görüntüleme Vaka Avcısı", "10 vaka · BOS, Light, SAAG, MR DWI, MetHb!", t.accent}
    };
    int cnt = is_tests ? 4 : kHandsOnCount;
    int scr = is_tests ? 0 : ctx.practice_scroll;
    for (int v = 0; v < 4; ++v) {
        int i = scr + v;
        if (i >= cnt) break;
        const Card& c = is_tests ? tests_c[i] : hands_c[i];
        int y = 56 + v * 36;
        bool sel = (ctx.practice_focus == 1 + i);
        ui::draw_card(8, y, 304, 33, sel ? c.clr : t.border, sel ? t.surface_alt : t.surface, t.bg);
        if (sel) draw_focus_ring(8, y, 304, 33, t.warn);
        ui::fill_rect(9, y + 4, 3, 25, c.clr);
        font::draw_line(c.title, 18.0f, static_cast<float>(y + 4),  0.58f, true, t.text_primary, font::Align::Left, 236.0f);
        font::draw_line(c.sub,   18.0f, static_cast<float>(y + 18), 0.45f, false, t.text_muted, font::Align::Left, 242.0f);
        font::draw_line(is_tests ? "Başla →" : "Aç →", 304.0f, static_cast<float>(y + 10), 0.52f, true, c.clr, font::Align::Right, 52.0f);
    }
    if (!is_tests && kHandsOnCount > 4) {
        int track_h = 4 * 36 - 4;
        int thumb_h = (track_h * 4) / kHandsOnCount;
        int thumb_y = 56 + ((track_h - thumb_h) * ctx.practice_scroll) / (kHandsOnCount - 4);
        ui::fill_rect(315, thumb_y, 2, thumb_h, t.border_strong);
    }
}

} // namespace app_ui
} // namespace acil3ds
