#pragma once

#include "acil_models.hpp"

#include <array>
#include <cstddef>

namespace acil3ds {

struct ClinicTopic {
    uint16_t    id;
    ClinicGroup group;
    Urgency     urgency;
    const char* badge;
    const char* title;
    const char* subtitle;
    const char* cant_miss;
    TopicVisual visual;
    uint8_t     point_count;
    const char* points[6];
};

inline constexpr size_t kClinicTopicCount = 67;

inline constexpr std::array<ClinicTopic, kClinicTopicCount> kClinicTopics = {{
    {
        1, ClinicGroup::Complaints, Urgency::Critical, "xABCDE", "Primer Bakı (xABCDE) & İlk 60 Sn",
        "Sick vs. Not Sick · Paralel Resüsitasyon Akışı",
        "Önce masif dış kanamayı (x) durdur, sonra A-B-C-D-E!",
        TopicVisual::AbcdeFlow, 6,
        {
            "x (Exsanguination): Yaşamı tehdit eden dış kanama hava yolundan ÖNCE gelir -> Direkt bası / Turnike!",
            "A (Airway + Servikal): Hasta konuşuyorsa hava yolu açıktır. Travmada servikal boyunluk koru; tıkanıklıkta çene itme/aspirasyon.",
            "B (Breathing): Solunum sayısı, SpO2, göğüs hareketi, oskültasyon -> Tansiyon Pnx ve hipoksiyi anında çöz!",
            "C (Circulation): Nabız, TA, kapiller dolum (<2 sn), cilt ısısı -> 2 geniş IV damar yolu, kristalloid/kan, şok kaynağını bul!",
            "D (Disability): GKS (E4-V5-M6), pupil çap/ışık refleksi, lateralizasyon ve PARMAK UCU GLUKOZ ('Don't Ever Forget Glucose')!",
            "E (Exposure): Hastayı soy, tüm sırt/vücudu gör (log-roll) ama HİPOTERMİDEN koru (sıcak örtü)!"
        }
    },
    {
        2, ClinicGroup::Complaints, Urgency::Critical, "GÖĞÜS", "Göğüs Ağrısı (6 Ölümcül Neden)",
        "İlk 10 dk'da 12-Der EKG · Asla Atlanmayacak 6 Tanı",
        "ÖLÜMCÜL 6: AKS · Aort Diseksiyonu · PE · Tans.Pnx · Tamponad · Boerhaave",
        TopicVisual::ShockVital, 6,
        {
            "1. Akut Koroner Sendrom (STEMI/NSTEMI): İlk 10 dk'da EKG! Normalse ve ağrı sürüyorsa 15-30 dk'da seri EKG + Troponin!",
            "2. Aort Diseksiyonu: Ani maksimum yırtıcı sırta vuran ağrı, kollar arası >20 mmHg TA farkı -> ÖNCE IV Beta-bloker, antikoagülan YOK!",
            "3. Pulmoner Emboli (PE): Ani dispne, plöritik ağrı, taşikardi, DVT riski -> Wells/PERC -> D-Dimer veya BTPA!",
            "4. Tansiyon Pnömotoraks: Tek taraflı ses kaybı + hipotansiyon + trakea deviasyonu -> Grafi BEKLEMEDEN iğne dekompresyon!",
            "5. Kardiyak Tamponad: Beck triadı (Hipotansiyon + JVD + derinden kalp sesi) -> Yatakbaşı POCUS + Acil Perikardiyosentez!",
            "6. Özofagus Rüptürü (Boerhaave): Şiddetli kusma sonrası ani göğüs ağrısı, cilt altı amfizem, pnömomediastinum -> Acil cerrahi!"
        }
    },
    {
        3, ClinicGroup::Complaints, Urgency::Critical, "DİSPNE", "Nefes Darlığı & Solunum Yetmezliği",
        "Takipne vs. Ciddi Takipne · KOAH vs. KKY Ayrımı",
        "ALARM: SS >30 (Ciddi Takipne) · Sessiz Akciğer · Bilinç Bulanıklığı!",
        TopicVisual::LungAuscult, 6,
        {
            "İlk 1 Dk Muayene: Konuşma uzunluğu, solunum sayısı (Takipne >20, Ciddi Takipne >30/dk!), aksesuar kas, burun kanadı, siyanoz!",
            "Ciddi Sıkıntı: Bradipne/tükenme, sessiz akciğer ve bilinç bulanıklığı yaklaşan solunum arresti işaretidir -> Entübasyon hazırla!",
            "KOAH Alevlenmesi: Ekspiratuar wheezing, uzamış ekspiryum, fıçı göğüs -> Kontrollü O2 (hedef SpO2 %88-92!), Salbutamol+İpratropium, Steroid, NIV!",
            "Akut KKY (Akciğer Ödemi): Bilateral bazal ince ral, ortopne, S3, JVD, BNP >100 -> Dik oturt, CPAP/BiPAP, IV Nitrat (SBP≥100), Furosemid!",
            "Tip 1 Yetmezlik (Hipoksemik: PaO2 <60) vs. Tip 2 (Hiperkapnik: PaCO2 >45-50 + pH <7.35 -> NIV/BiPAP veya Entübasyon!).",
            "Tek taraflı ses azalması + perküsyonda hipersonorite = Pnömotoraks; matite = Plevral Efüzyon / Hemotoraks!"
        }
    },
    {
        4, ClinicGroup::Complaints, Urgency::Critical, "BATIN", "Akut Karın Ağrısı (Non-Travmatik)",
        "4 Kadran + Ölümcül Vasküler/Cerrahi Nedenler",
        "ATLAMA: Rüptüre AAA · Ektopik Gebelik · Mezenter İskemi · Perforasyon!",
        TopicVisual::Abdomen9Quad, 6,
        {
            "Altın Kural 1: Doğurgan yaştaki HER karın ağrılı kadında beta-hCG bak (Rüptüre Ektopik Gebeliği dışla!).",
            "Altın Kural 2: >50 yaş ani karın/sırt ağrısı + hipotansiyonda Rüptüre AAA (POCUS Aort >3 cm!) ve İnferior MI (EKG!) dışla!",
            "Mezenter İskemi: AF'li yaşlı hastada 'muayene bulgusundan çok daha şiddetli' ağrı + yüksek laktat -> BT Anjiyo!",
            "Perforasyon: Ani bıçak saplanır ağrı, tahta karın (rijidite), ayakta grafide diyafram altı serbest hava -> Cerrahi!",
            "Lokalizasyon: Sağ üst (Kolesistit/Murphy), Sağ alt (Apandisit/McBurney), Sol alt (Divertikülit), Epigastrik+Sırt (Pankreatit)!",
            "Analjezi: Akut batında uygun dozda IV analjezik (örn. Fentanil/Parasetamol) muayeneyi maskelemez, erken başla + IV sıvı!"
        }
    },
    {
        5, ClinicGroup::Complaints, Urgency::Critical, "KOMA", "Bilinç Bulanıklığı & Koma (AEIOU-TIPS)",
        "İlk 3 Dakikada Geri Döndürülebilir 4 Neden!",
        "İLK ADIM: Parmak Ucu Glukoz + O2/SpO2 + Pupil/Nalokson + Tiamin!",
        TopicVisual::PupilToxidrome, 6,
        {
            "1. Dakika Kuralı: Bilinç kapalı hastada derhal Glukoz bak (<60 -> IV %20 Dekstroz 100 mL; alkolikte önce IV Tiamin 100 mg!).",
            "AEIOU: Alkol/Asidoz · Epilepsi/Elektrolit(Na/Ca) · İnsülin(Hipo/Hiperglisemi) · Opiyat/Overdoz · Üremi.",
            "TIPS: Travma/Tümör · İnfeksiyon (Menenjit/Sepsis) · Psikiyatrik (en son dışla!) · Strok/Şok/Senkop.",
            "GKS ≤8 ise 'Sekizde Entübe' ilkesiyle hava yolunu koruma (aspirasyon/hipoventilasyon) değerlendir!",
            "Pupiller: Bilateral toplu iğne = Opioid/Pons; Tek taraflı geniş fiks = Unkal Herniyasyon (CN III) -> Acil Beyin BT + Mannitol/%3 NaCl!",
            "Ateş + Ense Sertliği + Bilinç Bulanıklığı = Bakteriyel Menenjit -> Kan kültürü al, BT/LP'yi beklemeden IV Seftriakson + Vankomisin + Deksa!"
        }
    },
    {
        6, ClinicGroup::Complaints, Urgency::Critical, "İNME", "Akut İnme (İskemik vs. Hemorajik)",
        "Zaman = Beyin · Kontrastsız BT · tPA & Trombektomi",
        "İLK ADIM: Son Sağlıklı Görülme Saati + Glukoz + Acil Kontrastsız BT!",
        TopicVisual::BrainCt, 6,
        {
            "İnme Kodu: Ani fokal defisit (FAST: Yüz, Kol, Konuşma) -> ABC + Glukoz (hipoglisemi inmeyi taklit eder!) + Son Sağlıklı Saat!",
            "Acil Kontrastsız Beyin BT: Tek amacı KANAMAYI dışlamaktır! İlk saatlerde iskemik inmede BT tamamen normal olabilir!",
            "IV Tromboliz (Alteplaz/Tenekteplaz): Kanama yoksa ve ilk 4.5 saat içindeyse (TA <185/110 mmHg düşürülerek) verilir!",
            "Mekanik Trombektomi: Büyük damar oklüzyonunda (BT Anjiyo) ilk 6-24 saat penceresinde girişimsel nöroloji!",
            "Tansiyon Kuralı: Tromboliz yapılmayacak iskemik inmede TA <220/120 ise DÜŞÜRME (penumbra perfüzyonunu koru!).",
            "Hemorajik İnmede: Antikoagülanı hızla tersine çevir (K vit/PCC/Protamin), SBP'yi kontrollü ~140 mmHg'ye indir + Beyin Cerrahisi!"
        }
    },
    {
        7, ClinicGroup::Complaints, Urgency::Critical, "NÖBET", "Epileptik Nöbet & Status Epileptikus",
        ">5 dk Süren Nöbette Basamaklı Acil Tedavi",
        "STATUS (>5 dk): 1. Benzodiazepin -> 2. Levetirasetam/Fenitoin -> 3. Anestezi!",
        TopicVisual::NeuroExam, 6,
        {
            "İlk Yardım: Hastayı yan yatır (iyatrojenik travmayı önle), ağzına cisim SOKMA, O2 ver, glukoz ve elektrolit (Na+, Ca++, Mg++) bak!",
            "1. Basamak (0-5 dk — Benzodiazepin): IV Diazepam 10 mg (veya Lorazepam 4 mg; IV yoksa IM Midazolam 10 mg!). 5 dk'da 1 kez tekrarla.",
            "2. Basamak (5-20 dk): IV Levetirasetam (Keppra 40-60 mg/kg, maks 4.5 g) veya IV Fenitoin (20 mg/kg) veya IV Valproat!",
            "3. Basamak (Refrakter Status): Entübasyon + sürekli IV Midazolam veya Propofol infüzyonu (YBÜ + sürekli EEG)!",
            "Özel Durum — Gebelik (>20 hf) = EKLAMPSİ -> Birincil ilaç IV Magnezyum Sülfat 4-6 g yükleme (Diazepam değil!).",
            "İlk kez nöbet geçiren hastada: Glukoz, Na+, Gebelik, Toksikoloji ve Beyin BT ile yapısal/metabolik nedeni mutlaka araştır!"
        }
    },
    {
        8, ClinicGroup::Complaints, Urgency::Critical, "BAŞ AĞRI", "Akut Baş Ağrısı (SNOOP10 Kırmızı Bayrak)",
        "SAK · Menenjit · Temporal Arterit · Glokom · Venöz Tromboz",
        "GÖK GÜRÜLTÜSÜ (Saniyeler içinde maks ağrı) = Aksi Kanıtlanana Dek SAK!",
        TopicVisual::BrainCt, 6,
        {
            "Subaraknoid Kanama (SAK): 'Hayatımın en şiddetli ani baş ağrısı' -> İlk 6 saatte Beyin BT >%98 duyarlı; negatif ama şüphe yüksekse LP (ksantokromi)!",
            "Bakteriyel Menenjit: Ateş + Baş ağrısı + Ense sertliği (Kernig/Brudzinski) + Bilinç değişikliği -> Gecikmeden IV Antibiyotik + Deksa!",
            "Temporal (Dev Hücreli) Arterit: >50 yaş, şakak hassasiyeti, çene kladikasyosu, görme kaybı, ESR/CRP↑ -> Körlüğü önlemek için DERHAL Steroid!",
            "Akut Açı Kapanması Glokomu: Tek taraflı baş/göz ağrısı, kırmızı göz, ışık çevresinde hale, sert göz küresi, orta-dilate fiks pupil!",
            "Serebral Venöz Tromboz: Gebe/lohusa/OKS kullanan genç kadında şiddetlenen baş ağrısı + papilödem/nöbet -> MR Venografi!",
            "Benign Primer Ağrılar (Migren/Gerilim/Küme): Kırmızı bayrak yoksa IV SF + Metoklopramid + Parasetamol/NSAİİ (Kümede %100 O2!)."
        }
    },
    {
        9, ClinicGroup::Complaints, Urgency::Critical, "SEPSİS", "Ateş, Sepsis & Septik Şok (İlk 1 Saat)",
        "qSOFA · Laktat · 2 Set Kültür · 30 mL/kg · Noradrenalin",
        "İLK 1 SAAT PAKETİ: Laktat + 2 Kültür + Geniş Antibiyotik + 30 mL/kg SF!",
        TopicVisual::ShockVital, 6,
        {
            "Sepsis Tanımı: Enfeksiyona bağlı yaşamı tehdit eden organ disfonksiyonu (qSOFA ≥2: SS ≥22, GKS <15, SBP ≤100 mmHg).",
            "Septik Şok: Sıvı resüsitasyonuna rağmen MAP ≥65 mmHg için vazopressör ihtiyacı + Serum Laktat >2 mmol/L!",
            "1. Saat Paketi (Hour-1 Bundle): 1) Laktat ölç, 2) Antibiyotik ÖNCESİ 2 set kan kültürü al, 3) Geniş spektrumlu IV Antibiyotik başla!",
            "4) Hipotansiyon veya Laktat ≥4 mmol/L ise 30 mL/kg dengeli kristalloid/SF ver; yanıtı dinamik (kapiller dolum/laktat) izle!",
            "5) MAP <65 sürerse İLK SEÇENEK vazopressör: IV Noradrenalin! (Dirençli şokta Vazopresin + IV Hidrokortizon 200 mg/gün).",
            "Nötropenik Ateş (Tek ≥38.3°C + ANC <500): Kültür sonrası 1 saat içinde anti-psödomonal beta-laktam (Piperasilin-Tazobaktam / Sefepim)!"
        }
    },
    {
        10, ClinicGroup::Complaints, Urgency::Critical, "GİS KAN", "Üst & Alt GİS Kanaması Yönetimi",
        "Hematemez/Melena · Glasgow-Blatchford · Varis vs. Ülser",
        "ÖNCE RESÜSİTASYON: 2 Geniş IV + Kan Grubu/Cross + IV PPI (+ Terlipressin)!",
        TopicVisual::ShockVital, 6,
        {
            "Ayrım: Treitz ligamanı üstü (Üst GİS -> Hematemez, kahve telvesi, melena); Alt GİS -> Hematokezya (ama masif Üst GİS de parlak kan yapabilir!).",
            "İlk Stabilizasyon: 2 adet 16-18G IV yol, kristalloid, tam kan/INR/cross-match. Kısıtlayıcı transfüzyon: Hb <7 g/dL hedefle (AKS'de <8)!",
            "Üst GİS Medikal Tedavi: IV Pantoprazol 80 mg bolus + 8 mg/sa infüzyon (veya 2×40 mg IV); endoskopi öncesi Eritromisin mideyi temizler.",
            "Siroz / Özofagus Varis Şüphesi: Ek olarak IV Oktreotid (veya Terlipressin) + profilaktik IV Seftriakson 1 g/gün (SBP ve mortaliteyi azaltır!).",
            "Antikoagülan Tersine Çevirme: Masif kanamada Varfarin -> 4F-PCC + IV K vit; Heparin -> Protamin; Trombosit <50.000 -> Trombosit!",
            "Glasgow-Blatchford = 0 (Hb normal, BUN normal, SBP≥110, HR<100, melena/senkop yok) olan çok düşük riskli hasta ayaktan izlenebilir."
        }
    },
    {
        11, ClinicGroup::Complaints, Urgency::Critical, "ANAFİL.", "Anafilaksi: Patofizyoloji, Tanı & Tedavi",
        "IgE / Anafilaktoid · IM Adrenalin · Refrakter & Bifazik",
        "TEK BİRİNCİL İLAÇ: IM ADRENALİN 0.01 mg/kg (Erişkin 0.5 mg) Uyluk Dış Yan!",
        TopicVisual::ProcedureMap, 6,
        {
            "Patofizyoloji: IgE bağımlı (2. temasta Tip I mast hücre degranülasyonu) vs. IgE bağımsız (Anafilaktoid — ilk temasta, klinik ve tedavi AYNIDIR!).",
            "Tanı (Klinik — Lab BEKLENMEZ!): Akut Cilt/Mukoza + Solunum veya Hipotansiyon; bilinen alerjenle tek başına ani hipotansiyon! (Triptaz ilk 1-3s geriye dönük).",
            "Primer Tedavi: Derhal 1:1000 IM Adrenalin (Erişkin 0.3-0.5 mg, Çocuk 0.01 mg/kg) uyluk dış yanına (vastus lateralis)! 5-15 dk'da tekrar!",
            "Destek: Yüksek akım O2 + bacak elevasyonu (ani oturtma!) + hızlı IV SF (1-2 L). Laringeal ödem/stridorda erken entübasyon veya cerrahi hava yolu!",
            "Beta-Bloker Kullanan Refrakter Hasta: Adrenaline dirençli hipotansiyonda IV GLUKAGON 1-5 mg (cAMP'yi beta reseptöründen bağımsız artırır!).",
            "Sekonder & Takip: H1 (Feniramin), bronkospazmda Salbutamol, Steroid (bifazik riski için en az 4-8 saat gözlem; taburcuda oto-enjektör reçete et!)."
        }
    },
    {
        12, ClinicGroup::Complaints, Urgency::Caution, "DEHİDR.", "Dehidratasyon & IV Sıvı Yönetimi (NICE)",
        "4 Faz (Resüsitasyon · İdame · Replasman · İzlem)",
        "ŞOK/HİPOVOLEMİ: <15 dk'da 500 mL İzotonik Kristalloid -> Yeniden Değerlendir!",
        TopicVisual::AbcdeFlow, 6,
        {
            "Erken vs. Geç Bulgular: Erken (Susama, kuru mukoza, taşikardi, koyu idrar) -> Geç (Hipotansiyon, kapiller dolum >2 sn, oligüri, bilinç bulanıklığı!).",
            "NICE CG174 4 Faz: 1) Resüsitasyon (Şok/SKB<100/HR>90/NEWS≥5 -> 500 mL dengeli kristalloid <15 dk; >2 L sonrası şok sürerse uzman/vazopressör!).",
            "2) Rutin İdame (Oral alamayan erişkin): 25-30 mL/kg/gün su + ~1 mmol/kg Na/K/Cl + 50-100 g/gün glukoz (Yaşlı/KKY/KBY'de 20-25 mL/kg!).",
            "3) Replasman & Dağılım: Kusma/NG, ishal, ateş, fistül ve yanık kayıplarını idameye ekle; KKY/ödem/sirozda sıvıyı kısıtla.",
            "4) Yeniden Değerlendirme: Günlük kilo, aldığı-çıkardığı, Na/K/Üre/Kreatinin takibi.",
            "Komplikasyonlar: Hızlı Na+ düzeltmede Osmotik Demiyelinizasyon (ODS, maks 8-10 mEq/24s!), aşırı %0.9 SF ile hiperkloremik asidoz ve akciğer ödemi!"
        }
    },
    {
        13, ClinicGroup::Complaints, Urgency::Critical, "SENKOP", "Senkop & Akut Vertigo Ayırıcı Tanısı",
        "Kardiyak Senkop Kırmızı Bayrakları · HINTS (İnme vs. BPPV)",
        "SENKOPTA: İlk Adım 12-Der EKG! Eforla/Yatarken Senkop = Kardiyak Acil!",
        TopicVisual::NeuroExam, 6,
        {
            "3 Senkop Tipi: Refleks/Vazovagal (prodrom: bulantı, terleme, ayakta uzun kalma), Ortostatik (kanama/dehidratasyon/ilaç), KARDİYAK (ani, prodromsuz, eforla!).",
            "Kardiyak Kırmızı Bayraklar: 12-Der EKG'de Brugada, Uzun/Kısa QT, WPW, HKMP, AV blok/sinüs duraklaması, yaş >60 veya ailede ani ölüm -> Mutlaka Yatış!",
            "Doğurgan Kadında Senkop = Rüptüre Ektopik Gebelik dışla (beta-hCG)! Yaşlıda = PE, AAA veya gizli GİS kanaması (rektal tuşe/Hb)!",
            "Akut Vertigo — Santral (İnme) vs. Periferik (BPPV/Nörit): Santralde hasta ayakta duramaz (gövde ataksisi!), diplopi/dizartri/yutma güçlüğü vardır!",
            "HINTS Testi (Sürekli akut vertigoda): Head Impulse NORMAL, Nistagmus yön değiştiriyor veya Test of Skew (+) -> Serebellar/Beyin Sapı İnmesi -> Acil MR!",
            "BPPV (En Sık Periferik): Baş hareketiyle <1 dk dönme -> Dix-Hallpike ile tanı, Epley manevrası ile ilaçsız tedavi! (Vestibüler nöritte kısa Dimenhidrinat)."
        }
    },
    {
        14, ClinicGroup::Complaints, Urgency::Critical, "EKS/ÜRO", "Akut Ekstremite, Skrotal & Ürolojik Aciller",
        "6P Akut Arter Tıkanıklığı · Testis Torsiyonu · Ürosepsis",
        "6 SAAT ALTIN PENCERE: Akut Arter Oklüzyonu (6P) & Testis Torsiyonu!",
        TopicVisual::MskOrtho, 6,
        {
            "Akut Arteriyel İskemi (6P): Pain, Pallor, Pulselessness, Paresthesia, Paralysis, Poikilothermia -> Derhal IV Heparin (80 Ü/kg) + Acil KVC (6 saat içinde revaskülarizasyon)!",
            "Testis Torsiyonu: Ani tek taraflı skrotal ağrı + bulantı + yüksek yatay testis + KREMASTER REFLEKSİ KAYIP -> Doppler geciktirme, ilk 6 saatte Acil Cerrahi!",
            "Akut Üriner Retansiyon (Glob): Ağrılı suprapubik dolgunluk -> Mesane USG + Foley sonda (>1 L hızlı boşaltımda post-obstrüktif diürezi izle; KBY/kauda ekina dışla!).",
            "Obstrüktif Taş + Ateş = ÜROSEPSİS ACİLİ: Yalnız antibiyotik yetmez -> Acil Üroloji (DJ Stent veya perkütan nefrostomi ile enfekte idrarı drene et!).",
            "Nekrotizan Fasiit / Fournier Gangreni: Fizik muayeneyle orantısız şiddetli ağrı, hızla yayılan eritem, hemorajik bül, krepitasyon -> Acil Debridman + Geniş IV AB!",
            "Priapizm (>4 saat ağrılı iskemik ereksiyon — orak hücre/ilaç): Kalıcı empotansı önlemek için Acil Üroloji (korporal aspirasyon + fenilefrin)!"
        }
    },
    {
        15, ClinicGroup::Trauma, Urgency::Critical, "ATLS 11", "Multipl Travma Yönetimi (ATLS 11)",
        "xABCDE · Hemorajik Şok 4 Evre · eFAST · AMPLE",
        "ÖLÜMCÜL TRİAD: Hipotermi + Asidoz + Koagülopatiyi Önle (TXA İlk 3 Saatte)!",
        TopicVisual::AbcdeFlow, 6,
        {
            "Primer Bakı: xABCDE! Masif dış kanamayı turnike/basıyla durdur, servikali koru, eFAST + Pelvis + PAAC çek, 2 geniş IV damar yolu aç.",
            "Hemorajik Şok 4 Evre (ATLS): Evre I (<%15, normal) · Evre II (%15-30, taşikardi, dar PP) · Evre III (%30-40, HİPOTANSİYON başlar!) · Evre IV (>%40, letarji!).",
            "Hasar Kontrollü Resüsitasyon: Aşırı kristalloid verme (maks 1 L) -> Erken 1:1:1 kan ürünleri (ES:TDP:Trombosit) + İlk 3 saatte IV Traneksamik Asit (TXA 1 g)!",
            "İkincil Bakı: Hasta stabil olunca baştan ayağa tam muayene + AMPLE öykü (Alerji, Medikasyon, Past/gebelik, Last meal, Events/mekanizma).",
            "Sekonder Bakı 8 Gizli Yaralanma: Basit Pnx, Hemotoraks, Pulmoner Kontüzyon, Trakeobronşiyal, Künt Kalp, Aort Yırtığı, Diyafram, Özofagus!",
            "Sevk Öncesi: Hava yolu güvende, göğüs tüpü/pelvik kuşak/atel sabit, 2 IV yol, kan ürünleri, monitör ve tüm kayıt/görüntüler hastayla!"
        }
    },
    {
        16, ClinicGroup::Trauma, Urgency::Critical, "KAFA TR", "Kafa Travması, KİBAS & Beyin Ödemi",
        "GKS · Kafa Tabanı Kırığı · Kanada BT · Herniyasyon",
        "HİPOKSİ (SpO2<%90) ve HİPOTANSİYON (SBP<90) Sekonder Hasarı 2 Kat Artırır!",
        TopicVisual::BrainCt, 6,
        {
            "Kafa Tabanı Kırığı 4 İşareti: Rakun gözü (periorbital ekimoz), Battle işareti (mastoid ekimoz), hemotimpanum, BOS otore/rinore -> NG SOKMA!",
            "Kanada Kafa BT (Yüksek Risk — GKS 13-15): 2 saatte GKS <15, açık/çökme kırığı, kafa tabanı bulgusu, ≥2 kusma, yaş ≥65 (Orta: >30 dk amnezi, tehlikeli mekanizma).",
            "KİBAS & Cushing Triadı: Hipertansiyon + Bradikardi + Düzensiz solunum (herniasyon alarmı!). Unkal herniyasyon: İpsilateral dilate fiks pupil + kontralateral hemiparezi!",
            "Ağır TBI (GKS ≤8) Yönetimi: Entübe et, başı 30° yükselt, boynu nötr tut, SpO2 >%94 ve SBP ≥100-110 mmHg koru!",
            "Hiperozmolar Tedavi (Herniyasyon/Ödem): %3 Hipertonik NaCl (250 mL veya 2-5 mL/kg) VEYA Mannitol (0.5-1 g/kg IV — hipotansifte verme!) + kısa hiperventilasyon (pCO2 32-35).",
            "KAÇIN (CRASH Çalışması): Kafa travmasında STEROİD KONTRENDİKE! Profilaktik derin hiperventilasyon ve hipotonik sıvı verme!"
        }
    },
    {
        17, ClinicGroup::Trauma, Urgency::Caution, "PECARN", "Çocuklarda Kafa Travması (PECARN)",
        "<2 Yaş ve ≥2 Yaş BT Karar Kuralları",
        "Düşük riskli çocukta gereksiz BT radyasyonundan kaçın; 4-6 sa gözlemle!",
        TopicVisual::BrainCt, 6,
        {
            "Amaç: Pediatrik kafa travmasında klinik önemli beyin yaralanmasını (%99.9 duyarlılık) atlamadan gereksiz BT çekimini önlemek.",
            "HER YAŞTA DOĞRUDAN BT (Yüksek Risk): GKS ≤14, mental durum değişikliği (ajitasyon/somnolans) veya palpabl kırık (<2y) / kafa tabanı bulgusu (≥2y)!",
            "<2 Yaş Orta Risk (BT veya Gözlem): Oksipital/parietal/temporal skalp hematomu, ≥5 sn bilinç kaybı, ciddi mekanizma, ebeveyne göre anormal davranış.",
            "≥2 Yaş Orta Risk (BT veya Gözlem): Herhangi bilinç kaybı, kusma öyküsü, şiddetli baş ağrısı, ciddi mekanizma (>1.5 m düşme, araçtan fırlama).",
            "Hiçbir Kriter Yoksa: Risk <%0.02 -> BT ÇEKME! Aileye kırmızı bayrak eğitimi vererek taburcu et.",
            "Çocuk İstismarı Alarmı: Öyküyle uyumsuz kırık, farklı yaşlarda morluk, retinal hemoraji + subdural hematom (Sarsılmış Bebek) -> Adli bildirim!"
        }
    },
    {
        18, ClinicGroup::Trauma, Urgency::Critical, "TORAKS", "Toraks Travmaları (Ölümcül 6'lı!)",
        "Tansiyon/Açık Pnx · Yelken Göğüs · Masif Hemotoraks",
        "ÖLÜMCÜL 6: Hava Yolu · Tans.Pnx · Açık Pnx · Masif Hemo · Yelken · Tamponad!",
        TopicVisual::ChestXrayPnx, 6,
        {
            "1. Tansiyon Pnömotoraks: Klinik tanı (grafi çekme!) -> İğne dekompresyon (Erişkin 4-5. İKA ön/orta aksiller veya 2. İKA MKL) -> ardından Göğüs Tüpü!",
            "2. Açık Pnömotoraks (Emici Yara): Yarayı 3 kenarı bantlı steril örtü (tek yönlü valf) ile kapat + uzak yerden Tüp Torakostomi!",
            "3. Masif Hemotoraks: Başlangıçta >1500 mL veya saatte >200 mL (2-4 saat) drenaj -> Acil Torakotomi endikasyonu + Kan transfüzyonu!",
            "4. Yelken Göğüs (Flail Chest): ≥2 ardışık kostada ≥2 yerden kırık -> Paradoks solunum + altta PULMONER KONTÜZYON -> Güçlü Analjezi, O2, dengeli sıvı, gerekirse NIV/Entübasyon!",
            "5. Kardiyak Tamponad (Penetran/Künt): Beck triadı + eFAST subksifoid sıvı -> Resüsitatif torakotomi / Perikardiyosentez (köprü).",
            "6. Trakeobronşiyal Yaralanma: Göğüs tüpüne rağmen masif hava kaçağı ve akciğerin açılmaması -> Bronkoskopi + Acil Göğüs Cerrahisi!"
        }
    },
    {
        19, ClinicGroup::Trauma, Urgency::Critical, "BATIN TR", "Abdominopelvik Travma & Laparotomi",
        "eFAST · Pelvik Kuşak · Kesin Laparotomi Endikasyonları",
        "ANSTABİL + eFAST (+) = BT'ye GÖTÜRME -> DOĞRUDAN AMELİYATHANEYE!",
        TopicVisual::EfastPocus, 6,
        {
            "En Sık Yaralanan Organlar: Künt travmada 1. Dalak, 2. Karaciğer; Penetran kesici-delicide Karaciğer/İnce bağırsak; Ateşli silahta İnce bağırsak!",
            "Kesin Laparotomi Endikasyonları: 1) Künt travma + hipotansiyon + eFAST(+)/DPL(+), 2) Peritonit bulgusu, 3) Eviserasyon, 4) Ateşli silah batın nafiz, 5) Diafram/serbest hava!",
            "Stabil Künt Batın Travması: Kontrastlı Batın BT (solid organ evreleme + aktif ekstravazasyon) -> Çoğu stabil dalak/karaciğer non-operatif izlenir.",
            "Pelvik Kırık (Açık Kitap): Pelvisi elle sallama (pıhtıyı koparır!) -> Trokanter majör hizasından Pelvik Kuşak bağla + kan ürünü + anjiyoembolizasyon!",
            "Üretra Yaralanması Şüphesi (Meada kan, skrotal hematom, yüksek prostat): FOLEY SONDA TAKMA! Önce Retrograd Üretrografi!",
            "Emniyet Kemeri İşareti (Seatbelt Sign): İçi boş organ perforasyonu ve Chance (lomber) vertebra kırığı açısından yüksek şüphe!"
        }
    },
    {
        20, ClinicGroup::Trauma, Urgency::Critical, "CRUSH", "Crush Sendromu & Kompartman Sendromu",
        "Deprem/Enkaz Yönetimi · Rabdomiyoliz · Hiperkalemi",
        "ALTIN KURAL: Damar Yolunu Enkazdan ÇIKARMADAN ÖNCE Aç + %0.9 SF Başla!",
        TopicVisual::MskOrtho, 6,
        {
            "Enkaz Altında İlk Adım: Ekstremite kurtarılmadan ÖNCE IV yol aç ve K+ İÇERMEYEN %0.9 SF (1-1.5 L/sa) başla! (RL'de K+ var, ilk seçenekte SF ver!).",
            "Neden ABY Gelişir? Temel mekanizma kas yıkımıyla salınan MİYOGLOBİNİN renal tübüllerde çökmesi (tübüler obstrüksiyon/nekroz) + hipovolemidir!",
            "Klasik Lab Bulguları: Çok yüksek CK (>1000-5000 U/L), HİPERKALEMİ (ani VF!), HİPOKALŞEMİ (erken), HİPERFOSFATEMİ, metabolik asidoz, koyu çay rengi idrar!",
            "Hedefler: İdrar çıkışı >200-300 mL/sa, idrar alkalinizasyonu (NaHCO3 -> idrar pH >6.5), hiperkalemi EKG'sinde derhal IV Ca Glukonat + İnsülin/Dekstroz!",
            "Kompartman Sendromu (6P): En erken ve en güvenilir bulgu PASİF GERMEYLE ORANTISIZ AĞRI ve gergin kompartmandır! (Nabız kaybı GEÇ bulgudur!).",
            "Kompartman Tedavisi: Alçı/sargıyı tamamen kes, ekstremiteyi KALP SEVİYESİNDE tut (yukarı kaldırma!), kompartman basıncı >30 mmHg -> Acil Fasyotomi!"
        }
    },
    {
        21, ClinicGroup::Trauma, Urgency::Critical, "YANIK", "Yanık Yönetimi (9'lar Kuralı & Parkland)",
        "İnhalasyon Hasarı · 4 mL × kg × %TBSA · Karbonmonoksit",
        "İNHALASYON ALARM: Yüzde is, yanmış burun kılı, ses kısıklığı -> ERKEN ENTÜBE!",
        TopicVisual::BurnRule9, 6,
        {
            "Hava Yolu İlk Öncelik: Kapalı alanda yanık, ağız/burunda is, ses kısıklığı, stridor varsa ödem kapanmadan ERKEN entübasyon yap!",
            "9'lar Kuralı (Erişkin — 2. ve 3. derece sayılır, 1. derece sayılmaz!): Baş %9, Gövde Ön %18, Arka %18, Her Kol %9, Her Bacak %18, Perine %1 (Avuç içi = %1).",
            "Parkland Formülü (≥%20 TBSA): 24 saatlik Ringer Laktat = 4 mL × kg × %TBSA. YARISI yanık saatinden itibaren ilk 8 saatte, diğer yarısı sonraki 16 saatte!",
            "Sıvı Hedefi: Erişkinde idrar çıkışı 0.5 mL/kg/sa (elektrik yanığında miyoglobinüri için 1-1.5 mL/kg/sa!), çocukta 1 mL/kg/sa.",
            "Elektrik Yanıkları: Giriş-çıkış küçük görünse de derinde ağır kas nekrozu + aritmi yapar -> 24 saat EKG monitörü + agresif hidrasyon!",
            "Çevresel 3. Derece Göğüs/Ekstremite Yanığı: Göğüs genişlemesini veya dolaşımı bozuyorsa yatakbaşı Eskarotomi gerekir."
        }
    },
    {
        22, ClinicGroup::Trauma, Urgency::Critical, "TYD/İYD", "Temel & İleri Yaşam Desteği (AHA)",
        "Kaliteli KPR · Şok Enerjileri · 5H-5T · ROSC Bakımı",
        "KALİTELİ KPR: 100-120/dk · 5-6 cm · Tam Gevşeme · <10 sn Kesinti!",
        TopicVisual::ProcedureMap, 6,
        {
            "TYD Sınıf 1 Öneriler: Yanıtsız + soluk yok/gasping (sağlıkçı maks 10 sn nabız bak) -> 112/Mavi Kod + 30:2 KPR (100-120/dk, 5-6 cm, aşırı solutma YOK!).",
            "Defibrilasyon Enerjileri: Erişkin Bifazik 120-200 J (bilinmiyorsa maks 200 J); Pediatrik ilk 2 J/kg -> sonra 4 J/kg (maks 10 J/kg).",
            "Şoklanabilir (VF/pVT): Şok -> 2 dk KPR! 2. şok sonrası IV/IO Adrenalin 1 mg (her 3-5 dk); 3. şok sonrası Amiodaron 300 mg (veya Lidokain)!",
            "Şoklanamaz (Asistoli/PEA): ŞOKLAMA! Hemen IV/IO Adrenalin 1 mg + 2 dk KPR. (IV açılamazsa 1. alternatif IO — kemik içi yol!).",
            "5H & 5T: Hipovolemi, Hipoksi, H+(Asidoz), Hipo/Hiper-K, Hipotermi · Tansiyon Pnx, Tamponad, Toksin, Pulmoner & Koroner Tromboz.",
            "ROSC (Spontan Dolaşım Dönüşü): EtCO2 >35-40 mmHg ani fırlaması ilk işaret! Sonrası: SpO2 %92-98, SBP ≥90/MAP ≥65, 12-Der EKG, hedef ısı kontrolü!"
        }
    },
    {
        23, ClinicGroup::Trauma, Urgency::Critical, "OBSTETR.", "Obstetrik Aciller & Doğum Odası",
        "Ektopik · Plasenta Previa vs. Dekolman · PPK (4T) · Eklampsi",
        "3. TRİMESTER KANAMASINDA: USG İle Plasenta Previa Dışlanmadan TUŞE YAPMA!",
        TopicVisual::ShockVital, 6,
        {
            "1. Trimester Kanama: Daima Ektopik Gebelik dışla (beta-hCG + TVUSG; rüptürde omuz ağrısı + şok -> Acil Cerrahi; Rh(-) ise Anti-D!).",
            "3. Trimester Kanama: Plasenta Previa (Ağrısız parlak kanama, yumuşak uterus — TUŞE YASAK!) vs. Ablasyo/Dekolman (Ağrılı koyu kanama, sert tahta uterus, fetal distres!).",
            "Postpartum Kanama (PPK — 4T): 1) Tone (Uterus Atonisi — %70 en sık! Fundus masajı + Oksitosin + TXA!), 2) Trauma (Yırtık), 3) Tissue (Plasenta), 4) Thrombin.",
            "Eklampsi / Ağır Preeklampsi: TA ≥160/110 + nöbet/baş ağrısı/HELLP -> Nöbet için IV MgSO4 (4-6 g yükleme + 1-2 g/sa; antidot Ca Glukonat!), HT için IV Labetalol/Nifedipin!",
            "Doğum Odası Yenidoğan (NRP): Isıt, kurula, uyar; ilk 60 sn 'Altın Dakika'da solunum/HR <100 ise Pozitif Basınçlı Ventilasyon (PBV) başla!",
            "Gebe Travmasında: >20 haftada uterusu sola it (veya sağ kalça altına 15-30° kama) -> Vena Kava İnferior basısını kaldır!"
        }
    },
    {
        24, ClinicGroup::Trauma, Urgency::Caution, "SICAK/SOĞ", "Sıcak Çarpması, Hipotermi & Boğulma",
        "Aktif Soğutma · Hipotermide 'Isınmadan Ölü Sayma!'",
        "SICAK ÇARPMASI (>40°C + Bilinç Bozuk): Buzlu Su/Buharlaştırma -> Antipiretik İŞE YARAMAZ!",
        TopicVisual::ShockVital, 6,
        {
            "Sıcak Çarpması (Heat Stroke): Kor ısı >40°C + MSS disfonksiyonu (konfüzyon/koma/nöbet)! Derhal aktif soğutma (buzlu suya daldırma veya ılık sprey+vantilatör -> hedef <39°C).",
            "Sıcak Çarpması Uyarısı: Parasetamol/NSAİİ HİÇ ETKİLİ DEĞİLDİR (hipotalamik set-point normaldir!) ve karaciğer/böbrek hasarını artırır!",
            "Hipotermi (<35°C): Hafif (32-35°C, titreme -> pasif ısıtma) · Orta (28-32°C, Osborn J, bradikardi -> aktif dış ısıtma) · Ağır (<28°C, VF riski -> sıcak IV/ECMO!).",
            "Hipotermi Arrest Kuralı: 'Hasta ısınmadan (>32-35°C) ölü ilan edilmez!' <30°C'de defibrilasyon 1-3 kez dene, yanıt yoksa 30°C üstüne ısıtana kadar KPR sürdür!",
            "Suda Boğulma (Drowning): Asıl sorun HİPOKSİDİR -> Heimlich/su çıkarma YAPMA! Derhal solunum desteği (5 kurtarıcı soluk + KPR) ve %100 O2 ver.",
            "Boğulmada Gözlem: Başlangıçta hafif öksürük/dispne varsa 4-8 saat SpO2 ve akciğer muayenesi izle (geç gelişen ARDS/akciğer ödemi!)."
        }
    },
    {
        25, ClinicGroup::Tox, Urgency::Critical, "DEKONT.", "Zehirlenmede Genel Yaklaşım & Aktif Kömür",
        "ABC · Dekontaminasyon · Aktif Kömür 1 g/kg & Çoklu Doz",
        "AKTİF KÖMÜR: İlk 1 saatte 1 g/kg (bilinen dozun 10 katı) — Hava yolu güvendeyse!",
        TopicVisual::DecontamFlow, 6,
        {
            "Genel İlkeler: Önce hastayı stabilize et (ABCDE + Glukoz + EKG + KBRN/kişisel koruma), sonra Toksidrom tanı, dekontaminasyon, eliminasyon ve antidot!",
            "Aktif Kömür Dozu: 1 g/kg (erişkin 50-100 g) ilk 1 saat içinde! Alınan ilaç miktarı net biliniyorsa ilaç ağırlığının 10 katı (10:1) verilir.",
            "Çoklu Doz Aktif Kömür (MDAC — 0.5 g/kg 4 saatte): Enterohepatik dolaşımlı/yavaş salınımlı ilaçlar (Karbamazepin, Dapson, Fenobarbital, Kinin, Teofilin)!",
            "Aktif Kömürün BAĞLAMADIĞI / KONTRENDİKE Durumlar: Korumasız hava yolu (entübe etmeden verme!), Kostik asit/baz, Hidrokarbonlar, Alkoller, Demir, Lityum, Ağır Metaller!",
            "Aktif Kömür Komplikasyonları: Aspirasyon pnömonisi (en ölümcül!), kusma, konstipasyon/ileus, perforasyon şüphesinde peritonit!",
            "Gastrik Lavaj: Rutin ÖNERİLMEZ! Yalnız ilk 1 saatte ölümcül dozda + hava yolu koruyarak. Kostik, hidrokarbon ve kesici cisimde KESİN KONTRENDİKE!"
        }
    },
    {
        26, ClinicGroup::Tox, Urgency::Critical, "TOKSİD.", "6 Klasik Toksidrom & Antidot Haritası",
        "Pupil · Cilt · Vital · Bağırsak Sesiyle 10 Saniyede Ayrım",
        "ANTİKOLİNERJİK (Kuru/Midriyazis) vs. KOLİNERJİK (Islak/Miyozis) vs. OPİOİD!",
        TopicVisual::PupilToxidrome, 6,
        {
            "1. Opioid: MİYOZİS (toplu iğne) + Solunum depresyonu (<12/dk) + Koma + Bağırsak sesi↓ -> Antidot: IV/IM/IN Nalokson!",
            "2. Kolinerjik (Organofosfat): MİYOZİS + Aşırı sekresyon (DUMBELS: İshal, İdrar, Bronkore, Bradikardi, Terleme) + Fasikülasyon -> Atropin + PAM!",
            "3. Antikolinerjik (Atropin/Antihistaminik/TCA): MİDRİYAZİS + Kuru/Kızarık sıcak cilt + İdrar retansiyonu + Deliryum ('Kör, Deli, Kırmızı, Kuru') -> Fizostigmin!",
            "4. Sempatomimetik (Kokain/Amfetamin): MİDRİYAZİS + TERLİ cilt + Ağır HT + Taşikardi + Ajitasyon -> Benzodiazepin! (Saf Beta-Bloker VERME!).",
            "5. Serotonin Sendromu (SSRI/MAOI/Tramadol): Hipertermi + Hiperrefleksi + KLONUS (alt ekstremitede belirgin!) + Terleme -> Benzodiazepin + Siproheptadin!",
            "6. Nöroleptik Malign (NMS — Antipsikotik): Günler içinde 'Kurşun Boru Rijiditesi' + Hipertermi + Çok yüksek CK -> Bromokriptin / Dantrolen!"
        }
    },
    {
        27, ClinicGroup::Tox, Urgency::Critical, "PARASET.", "Parasetamol (NAC) & Salisilat Zehirlenmesi",
        "Rumack-Matthew Nomogramı · Salisilat Mikst Asit-Baz",
        "PARASETAMOL: 4. Saat Düzeyi >150 mcg/mL -> IV N-Asetilsistein (NAC)!",
        TopicVisual::AbgMeter, 6,
        {
            "Parasetamol Toksik Dozu: Erişkin tek seferde >7.5-10 g (veya >150-200 mg/kg) -> NAPQI birikip sentrilobüler karaciğer nekrozu yapar!",
            "4 Evre: 0-24s (Bulantı/normal KCFT) -> 24-72s (Sağ üst kadran ağrısı, AST/ALT↑) -> 72-96s (Fulminan KC yetmezliği, INR↑, ensefalopati) -> İyileşme.",
            "Antidot — NAC (N-Asetilsistein): Glutatyon yeniler! En etkili ilk 8 saatte (geç başvuruda da başla!). IV 3'lü rejim: 150 mg/kg (1s) -> 50 mg/kg (4s) -> 100 mg/kg (16s).",
            "Salisilat (Aspirin / Metil Salisilat): Klasik triad = Tinnitus (kulak çınlaması) + Hiperventilasyon + MİKST (Resp. Alkaloz + Yüksek AG Met. Asidoz)!",
            "Salisilat Tedavisi: Aktif kömür + IV NaHCO3 ile İDRAR ALKALİNİZASYONU (idrar pH 7.5-8.0 -> iyon tuzağı!) + K+ replasmanı!",
            "Salisilat Entübasyon Tuzağı: Entübe edersen kompansatuar hiperventilasyon bozulur, pH düşer ve salisilat beyne çöker -> Ölümcül! Ağır olguda Hemodiyaliz!"
        }
    },
    {
        28, ClinicGroup::Tox, Urgency::Critical, "ALKOLLER", "Toksik Alkoller (Metanol · Etilen · İzopropil)",
        "Ozmolal Açık + Yüksek AG Asidoz · Fomepizol / Etanol",
        "METANOL = KÖRLÜK (Formik Asit) · ETİLEN GLİKOL = ABY (Oksalat) · İZOPROPİL = ASİDOZ YOK!",
        TopicVisual::AbgMeter, 6,
        {
            "1. Metanol (Kaçak İçki / Kolonya): Alkol DH -> Formik asit -> GÖRME BOZUKLUĞU (kar fırtınası/körlük) + Ağır Yüksek AG Asidoz + Yüksek Ozmolal Açık!",
            "2. Etilen Glikol (Antifriz): Okzalik asit -> İdrarda Kalsiyum Okzalat kristalleri, HİPOKALŞEMİ (uzun QT) ve Akut Böbrek Yetmezliği + HAGMA!",
            "Metanol/Etilen Antidotu: Fomepizol (15 mg/kg IV) veya IV/Oral Etanol (%10 -> kan düzeyi 100 mg/dL) + Metanolde Folinik asit, Etilen'de Tiamin+Piridoksin!",
            "Hemodiyaliz Endikasyonları: pH <7.25-7.30, görme bozukluğu, böbrek yetmezliği, düzey >50 mg/dL veya tedaviye dirençli asidoz (sadece AG yüksekliği yetmez!).",
            "3. İzopropil Alkol (Dezenfektan): Asetona dönüşür -> MEYVEMSİ NEFES + KETONÜRİ + Yüksek Ozmolal Açık ama METABOLİK ASİDOZ YOKTUR! (Tedavi: Destek).",
            "Alkol Yoksunluğu (Deliryum Tremens): 48-72 saatte ajitasyon, tremor, halüsinasyon, nöbet -> Yüksek doz Benzodiazepin + IV Tiamin (Wernicke önle!)."
        }
    },
    {
        29, ClinicGroup::Tox, Urgency::Critical, "OPİOİD", "Opioid, Sedatif & Antikolinerjik Zehirlenme",
        "Nalokson Doz/Endikasyon · Flumazenil Tuzağı · Fizostigmin",
        "NALOKSON HEDEFİ: Hastayı Tam Uyandırmak Değil, SOLUNUMU Geri Döndürmek!",
        TopicVisual::PupilToxidrome, 6,
        {
            "Opioid Kliniği: Solunum depresyonu (<12/dk — en ölümcül!), miyozis, koma, bağırsak seslerinde azalma. (Meperidin/Tramadol nöbet yapabilir!).",
            "Nalokson Dozu & Kuralı: Apne/solunum depresyonunda IV/IM/IN 0.04-0.4 mg (bağımlıda düşükten titre et — ani yoksunluk ve akciğer ödemini önle!).",
            "Nalokson Yarı Ömrü Kısadır (30-60 dk): Uzun etkili opioidlerde (Metadon) tekrar solunum durabilir -> En az 2-4 saat izle veya infüzyon!",
            "Benzodiazepinler: İzole alımda nadiren solunum durur (destekleyici tedavi yeter!). Flumazenil kronik kullanıcıda veya TCA eşliğinde NÖBET tetikler -> Rutin VERME!",
            "Antikolinerjik (Antihistaminik, Skopolamin, Datura): Ajite deliryum, midriyazis, sıcak-kuru-kızarık cilt, glob vezikale, taşikardi -> Önce IV Benzodiazepin!",
            "Fizostigmin (0.5-2 mg yavaş IV): Saf antikolinerjik deliryumda etkili; ancak TCA alımında (QRS >100 ms) bradikardi/asistoli yapar -> KONTRENDİKE!"
        }
    },
    {
        30, ClinicGroup::Tox, Urgency::Critical, "ORG.FOSF", "Pestisit & Organofosfat Zehirlenmesi",
        "DUMBELS · Atropin Sonlandırma Ölçütü · Pralidoksim (PAM)",
        "ATROPİN HEDEFİ: Pupil Değil, AKCİĞER SEKRESYONLARININ (Bronkore) Kuruması!",
        TopicVisual::PupilToxidrome, 6,
        {
            "Mekanizma: Asetilkolinesterazın geri dönüşsüz (yaşlanma!) inhibisyonu -> Hem Muskarinik (DUMBELS/SLUDGE) hem Nikotinik (Fasikülasyon, güçsüzlük, solunum felci)!",
            "Klinik Tuzak (Çıkmış Soru!): Organofosfatta MİYOZİS, bradikardi, bronkore, ürinasyon beklenir; MİDRİYAZİS ve saf hipertansiyon en az beklenendir!",
            "İlk Adım: Kişisel koruyucu ekipman + hastanın kıyafetlerini çıkar, bol sabunlu suyla yıka (ikincil bulaşı önle!) + O2 ve hava yolu!",
            "Atropin (Muskarinik Antidot): 1-3 mg IV başla, 5 dk'da bir dozu İKİYE KATLA! Sonlandırma ölçütü: Akciğerde ral/bronkorenin kuruması, HR >80, SBP >80!",
            "Pralidoksim (PAM — 1-2 g IV 30 dk): Yaşlanma olmadan enzimi kurtarır, nikotinik kas güçsüzlüğünü düzeltir! (Karbamatlarda gereksiz/zararlı olabilir, hızlı IV -> laringospazm!).",
            "Komplikasyon: 24-96 saatte Ara (Intermediate) Sendrom (proksimal kas ve diyafram felci -> geç entübasyon gereksinimi) açısından yoğun izlem!"
        }
    },
    {
        31, ClinicGroup::Tox, Urgency::Critical, "KARD.ZEH", "Kardiyak & Anti-HT İlaç Zehirlenmeleri",
        "Beta-Bloker · KKB · Digoksin · Glukagon & Yüksek Doz İnsülin",
        "BB/KKB ŞOKUNDA: IV Ca + IV Glukagon (3-5 mg) + Yüksek Doz İnsülin (HIE)!",
        TopicVisual::ShockVital, 6,
        {
            "Beta-Bloker (Propranolol/Metoprolol): Bradikardi, hipotansiyon, bronkospazm, hipoglisemi (Propranolol geniş QRS + nöbet!).",
            "KKB (Verapamil/Diltiazem/Amlodipin): Dirençli vazoplejik şok, AV blok ve BB'den farkı -> İnsülin salınımını baskıladığı için HİPERGLİSEMİ!",
            "Glukagon (3-5 mg IV bolus + 2-5 mg/sa): Beta reseptörünü pas geçip doğrudan adenilat siklaz -> cAMP artırarak inotropi ve hızı yükseltir!",
            "Yüksek Doz İnsülin Öglisemi (HIE): 1 Ü/kg IV bolus + 0.5-1 Ü/kg/sa infüzyon (+ %10-20 Dekstroz + K+ takibi) -> Miyokard yakıtını düzeltir! (+ IV Ca + İntralipid).",
            "Digoksin Toksisitesi: Bulantı, sarı-yeşil görme (ksantopsi), HİPERKALEMİ (kötü prognoz!), bloklu AT/bigemine/tam blok -> Antidot: Digoksin Fab (DigiBind)!",
            "Digoksin Uyarısı: Hipokalemi ve hipomagnezemiyi düzelt; dirençli hiperkalemide IV Ca kullanımı tartışmalı olsa da akut arrestte öncelik Fab + KPR!"
        }
    },
    {
        32, ClinicGroup::Tox, Urgency::Critical, "PSİK.ZEH", "TCA, Lityum & Psikofarmakoloji Zehirleri",
        "TCA (NaHCO3) · Lityum · Serotonin Sendromu · NMS",
        "TCA ALARM: QRS >100 ms + aVR R >3 mm -> DERHAL IV NaHCO3 (1-2 mEq/kg)!",
        TopicVisual::AbgMeter, 6,
        {
            "TCA (Amitriptilin vb.): 4 ölümcül etki = Hızlı Na+ kanal bloku (geniş QRS/VT), Alfa-1 bloku (şok), Antikolinerjik, GABA bloku (nöbet)!",
            "TCA Tedavisi: QRS >100 ms veya hipotansiyonda IV Sodyum Bikarbonat 1-2 mEq/kg bolus (hedef pH 7.50-7.55)! Nöbette Benzodiazepin (Fenitoin ve Fizostigmin YASAK!).",
            "Lityum Toksisitesi: Dar terapötik aralık (>1.5 mEq/L)! Tremor, ataksi, dizartri, nöbet, nefrojenik DI. Aktif kömür BAĞLAMAZ -> IV SF hidrasyonu / Hemodiyaliz!",
            "SSRI / SNRI (Serotonin Sendromu): Hipertermi, otonom labilite, hiperrefleksi ve alt ekstremitede KLONUS -> Benzodiazepin + aktif soğutma + Siproheptadin!",
            "Antipsikotikler: Akut distoni (Biperiden/Difenhidramin), QT uzaması (MgSO4) ve NMS (kurşun boru rijiditesi, yüksek CK -> Dantrolen/Bromokriptin).",
            "Valproat Toksisitesi: Hiperamonyemik ensefalopati (KCFT normalken bile!) -> IV L-Karnitin + ağır olguda Hemodiyaliz!"
        }
    },
    {
        33, ClinicGroup::Tox, Urgency::Critical, "KOSTİK", "Kostik Maddeler & Hidrokarbonlar",
        "Asit vs. Alkali Nekroz · Lavaj & Kömür YASAK!",
        "KOSTİK & HİDROKARBONDA: Kusturma, Nötralizasyon, Lavaj ve Kömür YASAK!",
        TopicVisual::DecontamFlow, 6,
        {
            "Alkali (Çamaşır suyu/Lavabo açıcı — NaOH): LİKEFAKSİYON (erime) nekrozu -> Derin özofagus penetrasyonu ve perforasyonu riski çok yüksek!",
            "Asit (Tuz ruhu/HCl): KOAGÜLASYON nekrozu -> Yüzeyel eskar oluşturur ama daha çok mideyi (antrum) yakar!",
            "YASAKLAR: Kusturma, aktif kömür (endoskopiyi bozar ve bağlamaz!), gastrik lavaj, zıt asit/bazla nötralizasyon (ekzotermik ısı yanığı!) KESİN YASAK!",
            "Yönetim: Hava yolunu koru (stridor/salya akması -> erken entübasyon!), oral alımı kes (NPO), IV sıvı + PPI, perforasyon dışlandıysa 12-24 saatte Endoskopi!",
            "Hidrokarbonlar (Tiner, Benzin, Gazyağı): Düşük viskozite nedeniyle akciğere aspire olup ağır KİMYASAL PNÖMONİT yapar! Kusturma/lavaj YASAK!",
            "Hidrokarbon İzlemi: Asemptomatik hastayı 6 saat izle ve PA Akciğer Grafisi çek; 6. saatte grafi ve SpO2 tamamen normalse taburcu edilebilir."
        }
    },
    {
        34, ClinicGroup::Tox, Urgency::Critical, "CO/SİYAN", "Endüstriyel Toksinler (CO · Siyanür) & Metaller",
        "Normal SpO2 Tuzağı · Hidroksokobalamin · Kurşun/Demir",
        "CO ZEHİRLENMESİ: Parmak SpO2 YALANCI NORMALDİR -> Co-Oksimetre & %100 O2!",
        TopicVisual::AbgMeter, 6,
        {
            "Karbonmonoksit (CO — Soba/Yangın): Hb'ye O2'den 240 kat güçlü bağlanır; standart puls oksimetre SpO2'yi %99 gösterir -> Venöz/Arteriyel COHb bak!",
            "CO Tedavisi: Derhal geri solumasız maskeyle %100 O2 (yarı ömür 300 dk -> 90 dk)! Hiperbarik O2 (HBOT): Senkop/koma, gebelik (COHb >%15), COHb >%25, iskemi!",
            "Siyanür (Yangın Dumanı / Nitroprussid): Sitokrom oksidazı durdurur -> Koma + Şok + Çok yüksek LAKTAT (>8-10 mmol/L) + venöz kan parlak kırmızı!",
            "Siyanür Antidotu: En güvenli ve hızlı ilk seçenek IV HİDROKSOKOBALAMİN 5 g (Cyanokit -> idrarı kırmızı boyar, güvenlidir!).",
            "Demir Toksisitesi (Çocuk): 4 evre (GİS kanama -> gizli dönem -> şok/HAGMA/KC yetm. -> pilor stenozu); grafide radyoopak tabletler -> Antidot: IV Deferoksamin!",
            "Ağır Metaller (Kurşun/Cıva/Arsenik): Kurşun (anemi, bazofilik noktalanma, karın ağrısı, düşük el) -> Şelasyon (EDTA / DMSA / Dimerkaprol)!"
        }
    },
    {
        35, ClinicGroup::Tox, Urgency::Caution, "MADDE", "İlaç Kötüye Kullanımı & Bitkisel/Vitaminler",
        "Kokain · Amfetamin · Sentetik Kannabinoid (Bonzai) · Bitkiler",
        "KOKAİN / AMFETAMİN / BONZAİ: 1. Basamak Yüksek Doz IV BENZODİAZEPİN!",
        TopicVisual::PupilToxidrome, 6,
        {
            "Kokain Zehirlenmesi: Koroner vazospazm (gençte STEMI!), HT krizi, nöbet, hipertermi, aort diseksiyonu -> IV Benzodiazepin + Nitrat + Fentolamin!",
            "Kokain Uyarısı: Saf Beta-Blokerler (Propranolol/Metoprolol) karşılanmamış Alfa-1 vazospazmı artırabileceği için kaçınılır (önce Benzodiazepin + Nitrat)!",
            "Amfetamin / Metamfetamin / Sentetik Katinon: Ağır ajitasyon, hipertermi, rabdomiyoliz, hiponatremi (MDMA) -> Benzodiazepin + aktif soğutma + IV SF!",
            "Sentetik Kannabinoid (Bonzai): Öngörülemez ajitasyon, psikoz, taşikardi, nöbet, AKI, hipokalemi, kardiyak arrest -> ABC + Benzodiazepin + elektrolit/EKG izlemi!",
            "Mantar Zehirlenmesi (Amanita Phalloides): >6 saat GEÇ başlayan şiddetli kusma/ishal -> 48-72 saatte fulminan karaciğer yetmezliği -> Çoklu Aktif Kömür + Silibinin/NAC!",
            "Vitamin & Bitkisel: A vit (KİBAS/psödotümör serebri), D vit (hiperkalsemi/kısa QT), Sarı Kantaron (CYP indüksiyonu + Serotonin sendromu!)."
        }
    },
    {
        36, ClinicGroup::Tox, Urgency::Critical, "DALIŞ", "Dalış Hastalıkları: AGE vs. Dekompresyon",
        "Boyle & Henry Yasaları · Tip I/II DCS · Hiperbarik O2",
        "ÇIKIŞTA İLK 10 DK NÖROLOJİK BULGU = Arteriyel Gaz Embolisi (AGE) -> %100 O2 + HBOT!",
        TopicVisual::ChestXrayPnx, 6,
        {
            "Barotravma (Boyle Yasası — P×V sabit): İnişte orta kulak/sinüs sıkışması; nefes tutarak çıkışta akciğer aşırı gerilmesi -> Pnömotoraks ve AGE!",
            "Arteriyel Gaz Embolisi (AGE): Yüzeye çıktıktan İLK 10 DAKİKA içinde ani bilinç kaybı, inme, nöbet veya arrest! (Kesin tedavi: Acil Hiperbarik O2!).",
            "Dekompresyon Hastalığı (DCS — Henry Yasası): Hızlı çıkışta dokularda azot kabarcıkları oluşur (genellikle çıkıştan 15 dk - 24 saat sonra!).",
            "DCS Tip I (Hafif): Eklem/kas ağrısı ('bends'), ciltte mermerleşme/kaşıntı. DCS Tip II (Ağır!): Omurilik felci, vertigo ('staggers'), pulmoner ('CHOKES' — öksürük/dispne/şok!).",
            "İlk Müdahale: Hastayı sırtüstü düz yatır (Trendelenburg artık önerilmez!), %100 O2 ver, agresif IV SF (izotonik) başla ve en yakın HBOT merkezine sevk et!",
            "Çıkmış Sınav Notu: Dekompresyonda Steroid ve Aspirin artık rutin KULLANILMAZ; HBOT sonrası/öncesi pnömotoraksı dışlamak için PA Akciğer Grafisi çekilir!"
        }
    },
    {
        37, ClinicGroup::Tox, Urgency::Critical, "RADYAS.", "Radyasyon Maruziyeti, ARS & ICRP İlkeleri",
        "Zırhlama · ALARA · METREPOL · 20 mSv/yıl · LD50/60",
        "KBRN KURALI: Önce Yaşamı Kurtar (ABC), Sonra Kıyafet Çıkar (%90 Temizlik) + Yıka!",
        TopicVisual::DecontamFlow, 6,
        {
            "İyonlaştırıcı Radyasyon & Zırhlama: Alfa (Kağıt/cilt durdurur — iç alımda çok tehlikeli!), Beta (Plastik/Alüminyum), Gama & X-Işını (Kurşun), Nötron (Su/Beton)!",
            "ICRP 3 Temel Korunma İlkesi: 1) Gerekçelendirme (Justification — net fayda), 2) Optimizasyon (ALARA — olabildiğince düşük), 3) Doz Sınırlaması (Sağlık çalışanı 20 mSv/yıl [5y ort], halk 1 mSv/yıl!).",
            "Dışsal Korunma 3 Kuralı: Kısa Süre + Uzak Mesafe (1/r^2) + Zırhlama. İçsel Korunma: Hijyen, maske, açık yarayı kapatma!",
            "Akut Radyasyon Sendromu (ARS — 3 Sistem): Hematopoetik (>1-2 Gy — lenfosit 48 saatte düşer, en iyi biyobelirteç!), GİS (>6 Gy), Nörovasküler (>10-20 Gy -> palyatif bakım!).",
            "LD50/60: Tedavisiz 60 günde %50 öldüren doz ~3.5-4.5 Gy! >10 Gy maruziyette tüm kaynaklar harcanmaz, palyatif destek uygulanır.",
            "METREPOL (İlk 48 Saat): Skor 1 (Ayaktan), Skor 2 (Yoğun destek — G-CSF, antibiyotik, kan ürünleri), Skor 3 (Çoklu organ yetmezliği!). Radyoiyot -> Potasyum İyodür (KI)!"
        }
    },
    {
        38, ClinicGroup::Internal, Urgency::Critical, "HT / KKY", "Hipertansiyon Evreleri, HT Acil & KKY",
        "HT Acil vs. İvedi · HFrEF 4'lü GDMT · Akut Akciğer Ödemi",
        "HT ACİL (≥180/120 + Organ Hasarı): İlk 1 Saatte MAP Maks %20-25 Düşür!",
        TopicVisual::ShockVital, 6,
        {
            "HT Sınıflama: Normal <120/80 · Evre 1 (130-139/80-89) · Evre 2 (≥140/90). Primer tedavi: Yaşam tarzı + ACEi/ARB, KKB (Amlodipin) veya Tiyazid!",
            "HT İvedi (Organ hasarı YOK -> Oral yavaş düşür, dilaltı Nifedipin VERME — ani inme yapar!) vs. HT Acil (Ensefalopati, AKÖ, AKS, Diseksiyon -> IV Labetalol/Nikardipin/Nitrat!).",
            "Kalp Yetersizliği (HFrEF ≤%40 vs. HFpEF ≥%50): Framingham (PND, Ortopne, JVD, Raller, S3, KTO>0.5) + BNP >100 pg/mL!",
            "HFrEF Mortalite Düşüren 4'lü (GDMT): 1) ARNI/ACEi · 2) Beta-Bloker (Metoprolol/Karvedilol/Bisoprolol) · 3) MRA (Spironolakton) · 4) SGLT2i (Empagliflozin/Dapagliflozin)!",
            "Akut Akciğer Ödemi (KKY Alevlenme): Dik oturt + CPAP/BiPAP + SBP ≥100 ise IV Nitrat + IV Furosemid 40-80 mg (hipotansifte Dobutamin/Noradrenalin!).",
            "Sekonder HT İpuçları: Genç (<30) veya dirençli HT -> Renal arter stenozu (karında üfürüm), Hiperaldosteronizm (hipokalemi!), Feokromositoma, OSAS, Koarktasyon!"
        }
    },
    {
        39, ClinicGroup::Internal, Urgency::Critical, "DM / TİR.", "Diyabet (DKA · HHS · Hipo) & Tiroid Acilleri",
        "DKA 3 Temeli · Miksödem Koması · Tiroid Fırtınası · Adrenal Kriz",
        "DKA'DA K+ <3.3 İKEN İNSÜLİN VERME! ADRENAL KRİZDE DERHAL IV HİDROKORTİZON!",
        TopicVisual::AbgMeter, 6,
        {
            "DKA (Glukoz >250, pH <7.30, HCO3 <18, Keton+, HAGMA): 1) %0.9 SF (ilk 1s 1 L), 2) K+ >3.3 olunca Regüler İnsülin 0.1 Ü/kg/sa (glukoz <250'de %5 Dekstroz ekle, AG kapanana dek insülini kesme!), 3) K+ replasmanı!",
            "HHS (Tip 2 yaşlı, Glukoz >600, Ozmolalite >320, belirgin ketoz/asidoz YOK, ağır koma): Ana tedavi agresif sıvı açığı (8-10 L) düzeltmesi + düşük doz insülin!",
            "Hipoglisemi (<70 mg/dL — Whipple Triadı): Bilinç açıksa 15 g hızlı karbonhidrat; kapalıysa IV %20 Dekstroz 100-150 mL (veya IM Glukagon 1 mg); sülfonilürede 24 saat yatır!",
            "Tiroid Fırtınası (Yüksek ateş + HR>140 + Ajitasyon/Deliryum): 1) Propranolol (hız + T4->T3 bloku), 2) PTU (sentez+dönüşüm), 3) 1 SAAT SONRA İyot (Lugol), 4) IV Hidrokortizon!",
            "Miksödem Koması (Hipotermi + Hipoventilasyon + Hiponatremi + Koma): Derhal IV Levotiroksin (T4) + ÖNCE/BİRLİKTE IV Hidrokortizon (eşlik eden adrenal yetmezlik!) + pasif ısıtma!",
            "Adrenal Kriz (Dirençli şok + Hiponatremi + Hiperkalemi + Hipoglisemi): Kortizol beklemeden IV Hidrokortizon 100 mg bolus + bol %0.9 SF + Dekstroz!"
        }
    },
    {
        40, ClinicGroup::Internal, Urgency::Caution, "AST/KOAH", "Astım, KOAH & Toplum Kökenli Pnömoni",
        "GINA/GOLD Atak Yönetimi · CURB-65 · Atipik vs. Tipik",
        "KOAH'TA HEDEF SpO2 %88-92! SESSİZ AKCİĞER / NORMAL pCO2 = YORULMA ALARMI!",
        TopicVisual::LungAuscult, 6,
        {
            "Astım Atağı: Kısa etkili SABA (Salbutamol 2.5-5 mg nebül ×3) + İpratropium + Sistemik Steroid (Prednol 40-80 mg). Hayatı tehdit eden atakta: IV MgSO4 2 g + gerekirse Ketamin RSI!",
            "Astımda Kötüleşme Alarmı: Takipneik hastada pCO2'nin normalleşmeye veya yükselmeye başlaması solunum kaslarının tükendiğini gösterir -> Acil Entübasyon hazırla!",
            "KOAH Alevlenmesi (Anthonisen: Dispne↑, Balgam↑, Pürülans↑): Kontrollü O2 (SpO2 %88-92!), Salbutamol+İpratropium, 5 gün Prednol 40 mg, pürülan balgamda Antibiyotik, pH <7.35 + pCO2>45'te BiPAP (NIV)!",
            "Toplum Kökenli Pnömoni (CURB-65): 0-1 Ayaktan (Amoksisilin-Klav. veya Makrolid/Doksisiklin); 2 Yatış (IV Seftriakson + Makrolid); ≥3 YBÜ!",
            "Aspirasyon Pnömonisi (Sağ alt lob/arka segment, alkolik/inme/koma): Anaerop kapsamlı Ampisilin-Sulbaktam veya Amoksisilin-Klav. / Seftriakson+Metronidazol.",
            "Tüberküloz Şüphesi (>3 hafta öksürük, gece terlemesi, hemoptizi, üst lob kavite): Solunum izolasyonu (N95 maske!) + 3 sabah balgam ARB/PCR + 4'lü (HRZE) tedavi!"
        }
    },
    {
        41, ClinicGroup::Internal, Urgency::Critical, "BÖB/ELEK", "ABY, KBY & Kritik Elektrolit Acilleri",
        "Prerenal vs. ATN · Hiperkalemi · Hipo/Hipernatremi · Kalsiyum",
        "ACİL DİYALİZ (AEIOU): Asidoz · Elektrolit(K+) · İntoks · Overload(Ödem) · Üremi!",
        TopicVisual::NephronMap, 6,
        {
            "ABY 3 Sınıfı: Prerenal (BUN/Kr >20, FENa <%1, hiyalen silendir -> Sıvı!) · İntrinsik ATN (FENa >%2, çamurlu kahverengi granüler silendir) · Postrenal (USG'de hidronefroz -> Foley!).",
            "Acil Hemodiyaliz (AEIOU): Refrakter Asidoz (<7.1), Refrakter Hiperkalemi, Toksinler (Metanol/Etilen/Lityum/Salisilat), Diüretiğe dirençli Akciğer Ödemi, Üremik perikardit/ensefalopati!",
            "Hiperkalemi (>5.5, EKG'de sivri T -> Geniş QRS): 1) IV %10 Ca Glukonat 10 mL (kalbi koru!), 2) 10 Ü İnsülin + Dekstroz + Salbutamol nebül (hücreye sok!), 3) Furosemid/Diyaliz (at!).",
            "Hiponatremi (<135): Ağır semptomda (nöbet/koma) derhal 100-150 mL %3 Hipertonik NaCl! Kronikte 24 saatte maks 6-8 mEq/L yükselt (hızlı düzeltme -> Osmotik Demiyelinizasyon!).",
            "Hipernatremi (>145 — serbest su açığı): 24 saatte maks 10 mEq/L düşür (hızlı düşüş -> Beyin Ödemi!); şok varsa önce %0.9 SF, sonra %5 Dekstroz / %0.45 SF!",
            "Hiperkalsemi (>10.5 — %90 Malignite veya Hiperparatiroidi: Kemik, Taş, Karın, Psikiyatri): İlk tedavi agresif IV %0.9 SF + Kalsitonin (hızlı) + IV Bifosfonat (Zoledronik asit)!"
        }
    },
    {
        42, ClinicGroup::Internal, Urgency::Caution, "HEMATO", "Anemiler, Kanama Diyatezi & Transfüzyon",
        "MCV Yaklaşımı · ITP vs. TTP vs. DİK · Transfüzyon Reaksiyonları",
        "TTP PENTADI (Ateş+Anemi+Trombosit↓+Böbrek+Nöro): TROMBOSİT VERME -> ACİL PLAZMAFEREZ!",
        TopicVisual::LabPanel, 6,
        {
            "MCV'ye Göre Anemi: Mikrositer (<80: Demir eksikliği [Ferritin↓, TDBK↑], Talasemi [Mentzer <13], Kronik hastalık) · Normositer (80-100: Akut kanama, Hemoliz, KBY) · Makrositer (>100: B12/Folat, Alkol, Hipotiroidi!).",
            "Demir Eksikliği Kuralı: Erkekte veya postmenopozal kadında yeni demir eksikliği anemisi aksi kanıtlanana dek GİS MALİGNİTESİDİR -> Endoskopi + Kolonoskopi!",
            "Trombositopeni Acilleri: ITP (izole trombosit↓, periferik yayma normal -> Steroid/IVIG) vs. TTP (Şistosit + ADAMTS13↓ -> Trombosit YASAK, Acil Plazmaferez!) vs. DİK (PT/aPTT↑, D-Dimer↑, Fibrinojen↓!).",
            "Transfüzyon Eşikleri: Genel Hb <7 g/dL (AKS'de <8); Trombosit <10.000 (spontan), <50.000 (aktif kanama/cerrahi). 1 Ü ES Hb'yi ~1 g/dL artırır!",
            "Transfüzyon Reaksiyonu (Ateş, bel ağrısı, hipotansiyon, hematüri = Akut Hemolitik ABO!): DERHAL TRANSFÜZYONU DURDUR -> Damar yolunu yeni SF ile açık tut, kan bankasına bildir!",
            "Orak Hücre Ağrılı Krizi: Hızlı IV analjezi (opioid) + hidrasyon + O2; ateş + yeni akciğer infiltratı = Akut Göğüs Sendromu -> Antibiyotik + Kan değişimi (Exchange)!"
        }
    },
    {
        43, ClinicGroup::Internal, Urgency::Caution, "GİS/KC", "Siroz, Hepatik Ensefalopati, SBP & Pankreatit",
        "SAAG ≥1.1 · Laktuloz · Seftriakson · Ranson / BISAP",
        "SİROZDA ATEŞ/KARIN AĞRISI/KONFÜZYON = PARASENTEZ YAP (PMN ≥250 -> SBP)!",
        TopicVisual::Abdomen9Quad, 6,
        {
            "Asit & SAAG (Serum Alb - Asit Alb): SAAG ≥1.1 g/dL = Portal HT (Siroz, KKY, Budd-Chiari); SAAG <1.1 = Peritonit, TB, Malignite, Pankreatit, Nefrotik!",
            "Spontan Bakteriyel Peritonit (SBP): Asit sıvısında PMN ≥250/mm^3 -> Derhal IV Seftriakson 2 g/gün (5 gün) + IV Albümin (1. gün 1.5 g/kg, 3. gün 1 g/kg -> Hepatorenal sendromu önler!).",
            "Hepatik Ensefalopati (Asteriksis / Flapping Tremor): Tetikleyiciyi (GİS kanama, SBP, kabızlık, hipokalemi, sedatif!) bul + Oral/Lavman Laktuloz (günde 2-3 yumuşak dışkı) + Rifaksimin!",
            "Akut Pankreatit (Tanı için 2/3: Tipik epigastrik-sırt ağrısı, Lipaz >3×, Görüntüleme): İlk 24 saatte dengeli Ringer Laktat + güçlü IV analjezi + erken oral/enteral beslenme (rutin antibiyotik YOK!).",
            "Akut Viral Hepatitler: A ve E fekal-oral (akut, kronikleşmez — E gebede fulminan!); B, C, D kan/cinsel. HBsAg(+) + Anti-HBc IgM(+) = Akut Hepatit B; tek Anti-HBs(+) = Aşılı!",
            "Akut Karaciğer Yetmezliği (INR ≥1.5 + Ensefalopati, sirozsuz): En sık neden Parasetamol -> IV NAC başla ve erken transplantasyon merkeziyle görüş!"
        }
    },
    {
        44, ClinicGroup::Internal, Urgency::Info, "ENFEKS.", "Sık Enfeksiyonlar: İYE, ÜSYE, AGE & Selülit",
        "Akılcı Antibiyotik · Viral vs. Bakteriyel · Isırıklar",
        "VİRAL ÜSYE VE SULU AGE'DE ANTİBİYOTİK YAZMA -> DİRENCİ VE C. DİFF'İ ÖNLE!",
        TopicVisual::CognitiveBias, 6,
        {
            "ÜSYE / Farenjit: Öksürük + burun akıntısı + ses kısıklığı = Viral (Antibiyotik yok!). Centor ≥3 (ateş, eksüda, ağrılı LAP, öksürük yok) -> GAS -> Penisilin / Amoksisilin 10 gün!",
            "Akut Sinüzit: Çoğu viraldir; ancak >10 gün süren, 5. günde 'çift kötüleşme' gösteren veya >39°C pürülan şiddetli olguda Amoksisilin-Klavulanat 5-7 gün!",
            "İYE: Alt İYE (Sistit — ateş/CVA yok -> Fosfomisin 3 g tek doz / Nitrofurantoin 5g) vs. Piyelonefrit (Ateş + CVA+ -> Siprofloksasin veya yatışta IV Seftriakson!).",
            "Akut Gastroenterit (AGE): Temel tedavi ORS / IV sıvı! Kanlı ateşli ishal, ağır sepsis veya >7 gün süren olguda dışkı kültürü + Siprofloksasin/Azitromisin; kanlı ishalde Loperamid YASAK!",
            "Selülit vs. Erizipel vs. Apse: Pürülan olmayan selülit (Sefaleksin/Amok-Klav); fluktuan APSEDE temel tedavi insizyon+drenajdır! Hayvan ısırığı (Pasteurella -> Amoksisilin-Klav + Kuduz/Tetanos!).",
            "Kuduz Profilaksisi: Yarayı bol sabunlu suyla 15 dk yıka! Şüpheli kedi/köpek ısırığında 0-3-7-14. günler 4 doz aşı; kanamalı/baş-boyun/vahşi hayvanda + Kuduz İmmünglobulin (RIG)!"
        }
    },
    {
        45, ClinicGroup::Internal, Urgency::Info, "ROMAT.", "Romatoloji, Gut, Vaskülit & Fibromiyalji",
        "İnflamatuar vs. Mekanik · Gut · RA · SLE · Polimiyaljiya",
        "GUT ATAĞINDA: Devam Eden Allopürinolü KESME ama Atak Sırasında YENİ BAŞLAMA!",
        TopicVisual::MskOrtho, 6,
        {
            "İnflamatuar vs. Mekanik Eklem Ağrısı: İnflamatuar (Sabah tutukluğu >1 saat, hareketle AÇILIR, dinlenince artar, CRP/ESR↑) vs. Osteoartrit (Sabah <30 dk, akşam yüklenince artar!).",
            "Akut Gut (Podagra — 1. MTF): Negatif çift kırılımlı iğne ürat kristalleri! Atak tedavisi: NSAİİ (Naproksen/İndometazin) veya Kolşisin (ilk 24-36s) veya kısa Steroid!",
            "Romatoid Artrit (RA): Simetrik küçük eklemler (MKF, PİF — DİF korunur!), RF ve Anti-CCP(+), erken DMARD (Metotreksat) başla! Atlantoaksiyel subluksasyona dikkat!",
            "SLE (Lupus): Genç kadında malar kelebek döküntü, fotosensitivite, oral ülser, artrit, serozit, nefrit, sitopeni; tarama ANA (%98 duyarlı), özgül Anti-dsDNA ve Anti-Sm!",
            "Ankilozan Spondilit (HLA-B27): <40 yaş erkekte sinsi inflamatuar bel ağrısı, sakroiliit, Schober kısıtlı, üveit -> İlk tedavi düzenli NSAİİ + egzersiz (dirençlide Anti-TNF).",
            "Polimiyaljiya Romatika (PMR — >50 yaş): Omuz/kalça kuşağında belirgin sabah ağrısı, normal CK, çok yüksek ESR! Düşük doz Prednizolona dramatik yanıt; Temporal Arteriti mutlaka sorgula!"
        }
    },
    {
        46, ClinicGroup::Internal, Urgency::Caution, "GERİAT.", "Geriatrik Sendromlar, Deliryum & Polifarmasi",
        "4M Çerçevesi · Beers Kriterleri · Düşme & İhmal",
        "YAŞLIDA: Atipik Sunum Kuraldır! Enfeksiyon/MI Ateş ve Ağrı Olmadan DELİRYUMLA Gelir!",
        TopicVisual::CognitiveBias, 6,
        {
            "Geriatrik 5 Dev (I'ler): İmmobilite, İnstabilite (Düşme), İnkontinans, İntellektüel bozulma (Deliryum/Demans) ve İyatrojeni (Polifarmasi!).",
            "Deliryum (CAM: Akut başlangıç + Dalgalanma + Dikkat bozukluğu): Hipoaktif deliryum sık atlanır! Daima İYE, pnömoni, kabızlık, idrar retansiyonu, hiponatremi ve ilaçları (antikolinerjik!) tara!",
            "Demans (Alzheimer en sık): Sinsi, ilerleyici, bilinç açık; tedavi edilebilir nedenleri (B12, TSH, sifiliz, NPH, kronik SDH, depresyon!) mutlaka dışla!",
            "Polifarmasi & Beers Kriterleri: ≥5 ilaç! Yaşlıda NSAİİ (GİS/ABY), 1. kuşak antihistaminik, uzun etkili benzodiazepin, trisiklikler ve alfa-blokerlerden (ortostatik düşme!) kaçın!",
            "Tekrarlayan Düşmeler: Ortostatik TA, görme, ayak nöropatisi, kas gücü ('Kalk ve Yürü' >12 sn!), D vitamini ve kalça kırığı riski (osteoporoz) değerlendir!",
            "Yaşlı İstismarı / İhmali: Açıklanamayan morluklar, dekübit ülseri, ağır malnütrisyon/dehidratasyon, korku -> Güvenli ortamda yalnız görüş + adli/sosyal bildirim!"
        }
    },
    {
        47, ClinicGroup::Internal, Urgency::Critical, "PSİKİY.", "Psikiyatrik Aciller, İntihar & Panik Ayrımı",
        "Organik Dışlama · İntihar Yatış · Akut Psikoz & Depresyon",
        "İLK KURAL: Psikiyatrik Tanı Koymadan ÖNCE Hipoksi, Glukoz, Madde ve Nöro Acili Dışla!",
        TopicVisual::CognitiveBias, 6,
        {
            "Organik vs. Psikiyatrik İpucu: >40 yaş ilk atak, anormal vitaller, görsel/taktil halüsinasyon (işitsel daha çok şizofrenide!), oryantasyon bozukluğu = ORGANİK DELİRYUM!",
            "İntihar Değerlendirmesi (Doğrudan sormak fikri tetiklemez, hayat kurtarır!): Aktif plan, araç erişimi, pişmanlık olmaması, yalnızlık veya komut halüsinasyonu = ACİL YATIŞ!",
            "Akut Ajitasyon Yönetimi: Önce sözel de-eskalasyon + güvenli mesafe (kapı arkanda olsun!). Fiziksel tehlikede IM Haloperidol 5 mg + Midazolam 5 mg (veya Olanzapin 10 mg IM — benzonun yanında verme!).",
            "Panik Atak vs. Organik: Çarpıntı, nefes darlığı, ölüm korkusu (<30 dk zirve) -> Önce mutlaka EKG, SpO2 ve vitallerle PE, SVT, AKS ve hipertiroidiyi dışla!",
            "Majör Depresyon (≥2 hafta ≥5 belirti — SIGECAPS): 1. basamak SSRI (Sertralin/Essitalopram — etki 2-4 haftada başlar, ilk haftalarda gençte intihar riskini yakın izle!).",
            "Bipolar Mani: Uyku ihtiyacı olmadan aşırı enerji, grandiyözite, riskli davranış -> Tek başına SSRI VERME (maniyi alevlendirir!) -> Lityum / Valproat / Atipik Antipsikotik."
        }
    },
    {
        48, ClinicGroup::Internal, Urgency::Critical, "PEDİATR.", "Pediatri Çekirdek: Febril Nöbet, Krup & Döküntü",
        "Basit vs. Komplike Febril · Bronşiolit · 6 Döküntülü Hastalık",
        "ÇOCUKTA: Solmayan Peteşi + Ateş = Meningokok · Havlar Öksürük + Stridor = KRUP!",
        TopicVisual::AbcdeFlow, 6,
        {
            "Febril Nöbet (6 ay - 5 yaş): Basit (<15 dk, jeneralize, 24 saatte tek -> iyi prognoz, rutin EEG/BT yok, ateş kaynağı bul!) vs. Komplike (>15 dk, fokal, tekrarlayan -> ileri tetkik!).",
            "Krup (Laringotrakeit — Parainfluenza): Havlar tarzda öksürük + ses kısıklığı + inspiratuar stridor! Tedavi: Tek doz Oral/IM Deksametazon 0.6 mg/kg; istirahatte stridorda Nebül Adrenalin!",
            "Epiglottit (H. influenzae — 4D: Drooling/Salya, Disfaji, Distres, Disfoni + Tripod): AĞZINA ABESLANG SOKMA (ani spazm!) -> Anestezi/KBB ile ameliyathanede entübasyon + IV Seftriakson!",
            "Akut Bronşiolit (<2 yaş, RSV): Burun akıntısı -> hışıltı, takipne, çekilme. Temel tedavi DESTEKTİR (burun aspirasyonu, O2, hidrasyon — rutin steroid/antibiyotik/salbutamol önerilmez!).",
            "Klasik Çocuk Döküntüleri: Kızamık (3C + Koplik, baştan aşağı) · Kızıl (Zımpara döküntü + çilek dili -> Penisilin!) · Roseola (3 gün yüksek ateş düşer -> pembe döküntü) · Suçiçeği (Polimorfik vezikül) · Kawasaki (≥5 gün ateş + 4/5 -> IVIG + Aspirin!).",
            "Yenidoğan Sarılığı: İlk 24 saatte çıkan veya direkt bilirubin >%20 olan sarılık DAİMA PATOLOJİKTİR! (Rh/ABO uyuşmazlığı, sepsis, biliyer atrezi -> Fototerapi / Kan değişimi)."
        }
    },
    {
        49, ClinicGroup::Internal, Urgency::Caution, "DERM/GÖZ", "Dermatoloji & Göz Acilleri (SJS · Zona · Glokom)",
        "SJS/TEN · Nikolsky (+) · Herpetik Keratit · Kimyasal Göz Yanığı",
        "KİMYASAL GÖZ YANIĞINDA: Görme Muayenesi Bile Beklemeden 30 DK BOL SF YIKAMA!",
        TopicVisual::PupilToxidrome, 6,
        {
            "SJS / TEN (İlaç: Allopürinol, Antiepileptik, Sülfonamid, NSAİİ): Ağrılı deri, mukoza (ağız/göz/genital) ülseri, Nikolsky (+) (ovunca epidermis soyulur!) -> İlacı kes, Yanık YBÜ bakımı!",
            "Herpes Zoster (Zona): Tek dermatomda orta hattı geçmeyen ağrılı veziküller -> İlk 72 saatte Oral Asiklovir/Valasiklovir! Burun ucunda vezikül (Hutchinson) = Oftalmik Zona -> Acil Göz!",
            "Ürtiker vs. Anjiyoödem: <24 saatte yer değiştiren kaşıntılı plak -> 2. kuşak H1 (Setirizin). ACEi kaynaklı bradikinin anjiyoödemi antihistaminik/steroide yanıt VERMEZ -> Hava yolunu koru!",
            "Uyuz (Skabies): Gece artan şiddetli kaşıntı, parmak araları/bileklerde tüneller, ailede benzer öykü -> Tüm ev halkına eşzamanlı %5 Permetrin losyon (boyundan aşağı 8-12 sa)!",
            "Kimyasal Göz Yanığı (Alkali asitten çok daha derin yakar!): ÖNCE bol SF/RL ile en az 30 dk (pH 7.0 olana dek) yıkama + forniks temizliği -> Acil Göz!",
            "Kırmızı Göz Kırmızı Bayrakları: Akut Açı Kapanması Glokomu (sert göz, fiks orta-dilate pupil), Herpetik Keratit (flöresein dendritik ülser — STEROİD DAMLA YASAK!), Hipopiyon/Üveit!"
        }
    },
    {
        50, ClinicGroup::Physiology, Urgency::Info, "HÜCRE/AP", "Hücre Zarı, Taşıma & Aksiyon Potansiyeli",
        "Na+/K+-ATPaz · Nernst · Nöron vs. Miyosit AP · Sinaps",
        "İSTİRAHAT (-70/-90 mV): K+ Sızıntısı · DEPOLARİZASYON: Na+ Girişi · REPOL.: K+ Çıkışı!",
        TopicVisual::AbgMeter, 6,
        {
            "Hücre İçi vs. Dışı İyonlar: Hücre içi K+ (~140) ve Mg++/PO4 yüksek; Hücre dışı Na+ (~140), Cl- (~104), HCO3- (~24) ve Ca++ yüksek! Bu gradyenti Na+/K+-ATPaz (3 Na+ dışarı, 2 K+ içeri) korur.",
            "Nöron Aksiyon Potansiyeli: Eşik (-55 mV) aşılınca voltaj kapılı Na+ açılır (+35 mV) -> Na+ inaktive olur, K+ açılır -> Repolarizasyon & hiperpolarizasyon (-80 mV) -> Mutlak refrakter dönem!",
            "Miyelin & Saltatuar İleti: SSS'de Oligodendrosit (MS'te hasarlanır!), PSS'de Schwann hücresi (GBS'te hasarlanır!) Ranvier boğumlarından sıçramalı hızlı ileti sağlar.",
            "Kalp Kası AP (Faz 0-4): Faz 0 (Na+ -> QRS), Faz 2 Plato (L-Ca++ girişi = K+ çıkışı -> ST segmenti ve tetaniyi önleyen uzun refrakterlik!), Faz 3 (K+ -> T dalgası).",
            "Nöromüsküler Kavşak: Presinaptik Ca++ girişi -> Asetilkolin salınımı -> Nikotinik reseptör! Miyastenia Gravis (postsinaptik AChR antikoru) vs. Lambert-Eaton (presinaptik Ca++ antikoru!).",
            "Kas Kasılması: İskelet kasında Ca++ Troponin-C'ye bağlanır; Düz kasta Ca++ Kalmodulin -> MLCK aktive eder (NO -> cGMP -> düz kas gevşemesi!)."
        }
    },
    {
        51, ClinicGroup::Physiology, Urgency::Info, "KVS FİZ.", "Kardiyovasküler Fizyoloji & Hemodinami",
        "CO = HR × SV · MAP = CO × SVR · Frank-Starling · Poiseuille",
        "POİSEUİLLE (R ~ 1/r^4): Arteriyol Yarıçapı %50 Daralırsa Direnç 16 KAT Artar!",
        TopicVisual::ShockVital, 6,
        {
            "Kardiyak Debi & Tansiyon: CO = HR × SV (Normal ~5 L/dk; EF = SV/EDV ≥%55). MAP = DBP + 1/3(SBP-DBP) = CO × SVR (Organ perfüzyonu için hedef MAP ≥65 mmHg!).",
            "Frank-Starling Yasası: Venöz dönüş (Önyük/EDV) arttıkça miyosit lifi gerilir ve Atım Hacmi (SV) artar (KKY'de plato aşağı kayar!). Ardyük (SVR) artarsa SV düşer!",
            "Kalp Döngüsü (Wiggers): P = Atriyal sistol (%20 dolum) · QRS = S1 (Mitral/Trik. kapanır) · T sonu = S2 (Aort/Pulm. kapanır + dikrotik çentik). Koroner dolum başlıca DİYASTOLDE olur!",
            "Baroreseptör Refleksi (Saniyeler): Karotis sinüsü (CN IX) & Aort arkı (CN X) -> TA düşünce sempatik↑ (HR/SVR↑), vagal↓! (Cushing refleksi = KİBAS'ta HT + Bradikardi!).",
            "RAAS & Hormonlar (Saat-Gün): Düşük böbrek perfüzyonu -> Renin -> Ang-II (güçlü vazokonstriksiyon + efferent arteriyol!) -> Aldosteron (Na+/su tut, K+/H+ at). ANP/BNP buna zıttır!",
            "Starling Kapiller Kuvvetleri (Ödem): Dışa iten Hidrostatik (Pc — KKY'de artar!) vs. İçe çeken Plazma Onkotik (Albümin — siroz/nefrotikte düşer!) + Lenfatik drenaj."
        }
    },
    {
        52, ClinicGroup::Physiology, Urgency::Info, "SOL.FİZ.", "Solunum Fizyolojisi & O2–Hb Ayrışma Eğrisi",
        "V/Q Dengesi · Bohr & Haldane · A-a Gradyenti · Spirometri",
        "SAĞA KAYMA (CADET Face Right!): CO2↑ · Asit(pH↓) · 2,3-DPG↑ · Egzersiz · Temp↑ -> Dokuya O2 Verir!",
        TopicVisual::O2HbCurve, 6,
        {
            "Alveoler Gaz & A-a Gradyenti: Normal A-a <10-15 mmHg (Yaş/4 + 4). Normal A-a'lı hipoksemi = Hipoventilasyon (Opioid/Yüksek irtifa); YÜKSEK A-a = V/Q uyumsuzluğu, Şant veya Difüzyon bozukluğu!",
            "V/Q Oranı (Normal ~0.8): Ölü Boşluk (V/Q = sonsuz, kan akımı yok -> Pulmoner Emboli!) vs. Şant (V/Q = 0, ventilasyon yok -> Pnömoni/ARDS/Atelektazi — %100 O2 ile tam düzelmez!).",
            "O2–Hb Ayrışma Eğrisi (Sigmoidal): Sağa kayma (pH↓, CO2↑, Isı↑, 2,3-DPG↑ — Bohr Etkisi!) Hb'nin O2'yi dokulara bırakmasını kolaylaştırır! Sola kayma (HbF, Alkaloz, Hipotermi, CO!) O2'yi tutar!",
            "CO2 Taşınımı: %70 Bikarbonat (HCO3-, karbonik anhidraz + Klor kayması!), %20 Karbamino-Hb, %10 plazmada erimiş. Haldane Etkisi: Akciğerde O2 bağlanınca CO2 bırakılır!",
            "Solunum Kontrolü: Santral kemoreseptörler (Medulla) BOS'taki pH/CO2'ye duyarlıdır! Kronik KOAH'ta CO2 duyarlılığı körelir -> Ana dürtü Periferik (Karotis) Hipoksi olur (SpO2 %88-92 hedefle!).",
            "Spirometri: Obstrüktif (Astım/KOAH: FEV1/FVC <%70, RV↑) vs. Restriktif (Fibrozis/Obezite: TLC↓, FEV1/FVC normal veya >%80!). Sürfaktan (Tip II pnömosit) yüzey gerilimini düşürür (Laplace!)."
        }
    },
    {
        53, ClinicGroup::Physiology, Urgency::Info, "BÖB.FİZ.", "Böbrek / Nefron Fizyolojisi & Diüretik Bölgeleri",
        "GFR & Otoregülasyon · Proksimal · Henle · Distal · Toplayıcı",
        "PROKSİMAL (%65 Na/Su, %100 Glukoz) · HENLE (Loop!) · DİSTAL (Tiyazid!) · TOPLAYICI (ADH/Ald.)!",
        TopicVisual::NephronMap, 6,
        {
            "GFR (~125 mL/dk) & Otoregülasyon: Afferent arteriyolü Prostaglandinler açar (NSAİİ bunu kapatıp ABY yapar!); Efferent arteriyolü Ang-II daraltır (ACEi efferenti açıp GFR'yi hafif düşürür!).",
            "Proksimal Tübül (İşçi Arı): Na+/suyun %65'i, HCO3-'ün %85'i, Glukoz ve aminoasitlerin %100'ü emilir (SGLT2i & Asetazolamid burada çalışır; bozukluğu = Fanconi Sendromu!).",
            "Henle Kulpu: İnen ince kol YALNIZ SUYA geçirgen (konsantre eder); Çıkan kalın kol SUYA GEÇİRİMSİZ, Na-K-2Cl pompalar (Loop Diüretik Furosemid burada çalışır; Ca++/Mg++ atılımını artırır!).",
            "Distal Tübül: Na-Cl kotransporter (Tiyazid diüretikleri burada çalışır — Ca++ geri emilimini ARTIRIR, böbrek taşında yararlı!). Makula Densa NaCl algılayıp Renin salgısını yönetir.",
            "Toplayıcı Kanal: Esas hücrelerde Aldosteron (ENaC Na+ tutar, K+ atar -> Spironolakton bloklar!) ve ADH (V2 -> Akuaporin-2 ile su tutar -> SIADH / Diabetes Insipidus!).",
            "İnterkale Hücreler: Alfa-interkale hücreler H+ salgılar ve HCO3- geri alır (Bozukluğu = Distal Tip 1 RTA -> İdrar pH >5.5 + hipokalemi + böbrek taşı!)."
        }
    },
    {
        54, ClinicGroup::Physiology, Urgency::Info, "ASİT-BAZ", "Asit–Baz Dengesi, Tamponlar & Kompanzasyon",
        "Henderson-Hasselbalch · 3 Savunma Hattı · AG & Winters",
        "3 HAT: 1) Kimyasal Tampon (Sn) · 2) Akciğer/CO2 (Dk) · 3) Böbrek/HCO3 (Gün)!",
        TopicVisual::AbgMeter, 6,
        {
            "Temel Denklem: CO2 + H2O <-> H2CO3 <-> H+ + HCO3-. Normal pH 7.35-7.45 (pCO2 35-45 mmHg, HCO3 22-26 mEq/L). Akciğer pCO2'yi (asit!), böbrek HCO3-'ü (baz!) yönetir.",
            "3 Savunma Hattı: 1) Saniyeler (HCO3-, Hb, fosfat, protein tamponları) · 2) Dakikalar (Solunum hızı — Kussmaul derin solunum!) · 3) 3-5 Gün (Böbrek H+ atar, yeni HCO3- üretir!).",
            "Altın Kural: Fizyolojik kompanzasyon pH'ı ASLA aşırı düzeltip karşı tarafa geçirmez! pH normal ama pCO2 ve HCO3 çok saptıysa = MİKST BOZUKLUK!",
            "Anyon Açığı: AG = Na - (Cl + HCO3) [Normal 8-12]. Albümin 4.0'dan her 1 g/dL düşükse ölçülen AG'ye +2.5 ekle! HAGMA = GOLDMARK; NAGMA = İshal, RTA, aşırı %0.9 SF.",
            "Winters Formülü (Metabolik Asidoz): Beklenen pCO2 = (1.5 × HCO3) + 8 ± 2. Ölçülen pCO2 daha yüksekse = Ek Resp. Asidoz; daha düşükse = Ek Resp. Alkaloz (Salisilat/Sepsis!).",
            "H+ / K+ Değişimi: Asidozda H+ hücre içine girer, K+ dışarı çıkar (Hiperkalemi!); Alkalozda tersi olur (Hipokalemi!) — DKA düzelirken K+ bu yüzden hızla düşer!"
        }
    },
    {
        55, ClinicGroup::Physiology, Urgency::Info, "ENDOKRİN", "Endokrin Eksenler: HPA, Tiroid, Pankreas & Ca++",
        "Negatif Geri Bildirim · İnsülin vs. Glukagon · PTH / D Vit.",
        "KORTİZOL (Sabah Pik, Stres↑) · T3 (Aktif!) · İNSÜLİN (Anabolik) · PTH (Ca↑, PO4↓)!",
        TopicVisual::LabPanel, 6,
        {
            "Hipotalamus–Hipofiz (Ön vs. Arka): Ön hipofiz (FSH, LH, ACTH, TSH, Prolaktin [Dopamin inhibe eder!], GH); Arka hipofiz (Hipotalamusta yapılıp depolanan ADH ve Oksitosin!).",
            "Tiroid Ekseni: TRH -> TSH -> T4 (çoğunluk, uzun ömür) -> Periferde 5'-deiyodinaz ile AKTİF T3'e döner! (Propranolol ve Steroid bu dönüşümü engeller). Primer hipotiroidide TSH↑↑, sT4↓!",
            "Adrenal Korteks (3 Zon — GFR: Salt, Sugar, Sex): Glomerulosa (Aldosteron — RAAS yönetir!) · Fasikülata (Kortizol — ACTH yönetir, sabah 08:00 pik!) · Retikülaris (Androjenler). Medulla = Katekolamin!",
            "Glukoz Dengesi: İnsülin (Beta hücresi, tek kan şekeri düşüren — GLUT-4 kas/yağ, K+'yı hücreye sokar!) vs. Kontr-regülatör 4'lü (Glukagon, Adrenalin, Kortizol, GH).",
            "Kalsiyum & Fosfat Dengesi: PTH (Kemikten rezorpsiyon + Böbrekte Ca++ tut, PO4 at + 1-alfa hidroksilaz ile Aktif D vit!) -> Ca↑, PO4↓! Aktif D Vit -> Bağırsaktan Ca++ VE PO4↑!",
            "Kalsitonin (Tiroid C hücresi): PTH'nin zıttıdır -> Kemik rezorpsiyonunu baskılayıp Ca++ düşürür (akut ağır hiperkalsemide hızlı köprü tedavi!)."
        }
    },
    {
        56, ClinicGroup::Physiology, Urgency::Info, "OTONOM", "Sinir Sistemi & Otonom (Sempatik / Parasempatik)",
        "Alfa-1/2 · Beta-1/2 · Muskarinik M1-3 · Beyin Perfüzyonu",
        "CPP = MAP - ICP (Hedef >60 mmHg)! Sempatik = Savaş/Kaç · Parasempatik = Dinlen/Sindir!",
        TopicVisual::NeuroExam, 6,
        {
            "Sempatik Reseptörler (Noradrenalin/Adrenalin): Alfa-1 (Damar kasılması/SVR↑, Midriyazis, Sfinkter kasılması) · Alfa-2 (Presinaptik fren -> Klonidin!) · Beta-1 (Kalp hızı/Kasılma↑, Renin↑) · Beta-2 (Bronkodilatasyon, Uterus gevşeme, K+ hücreye!).",
            "Parasempatik (Asetilkolin — Muskarinik): M2 (Kalp hızı ve AV iletim↓) · M3 (Miyozis, Bronkokonstriksiyon, Salya/Ter/Bronkore↑, Peristaltizm↑, Mesane boşalması!). Ter bezleri sempatik ama ACh/M3 kullanır!",
            "Beyin Kan Akımı & Monro–Kellie: Kafatası sabit hacimlidir (Beyin %80 + Kan %10 + BOS %10). CPP = MAP - ICP (Normal ICP <15 mmHg). CO2 en güçlü serebral vazodilatatördür!",
            "Kan-Beyin Bariyeri: Sıkı bağlantılı endotel + astrosit ayakçıkları; lipofilik küçük moleküller geçer. Menenjitte geçirgenlik artar!",
            "Uyku & Sirkadiyen Ritim: Suprakiazmatik çekirdek (Melatonin); REM uykusunda hızlı göz hareketi, rüya ve kas atonisi; NREM derin uykuda büyüme hormonu (GH) pik yapar.",
            "Ağrı Yolu: A-delta (hızlı keskin) ve C lifleri (yavaş künt) -> Dorsal boynuz -> Spinotalamik yol -> Talamus -> Korteks; endojen opioidler ve inen serotonin/NE yolları ağrıyı baskılar."
        }
    },
    {
        57, ClinicGroup::Physiology, Urgency::Info, "HEMO/KOAG", "Hematoloji, Eritropoez & Koagülasyon Kaskadı",
        "Primer (Trombosit) vs. Sekonder (Fibrin) · PT vs. aPTT",
        "PT/INR = Ekstrinsik (Faktör VII — Varfarin) · aPTT = İntrinsik (VIII/IX/XI/XII — Heparin)!",
        TopicVisual::LabPanel, 6,
        {
            "Eritropoez: Böbrek hipokside Eritropoietin (EPO) salar; kemik iliğinde Demir + B12 + Folat ile eritrosit üretilir (ömür 120 gün -> dalakta yıkılır, Hem -> İndirekt Bilirubin!).",
            "Primer Hemostaz (Trombosit Tıkacı): Damar hasarında vWF kolajene ve trombosit GpIb'ye bağlanır -> Trombosit aktivasyonu (TXA2/ADP -> Aspirin/Klopidogrel!) -> GpIIb/IIIa + Fibrinojen agregasyonu!",
            "Sekonder Hemostaz (Fibrin Ağı): Ekstrinsik Yol (Doku Faktörü + F-VII -> PT/INR ölçer!) ve İntrinsik Yol (XII-XI-IX-VIII -> aPTT ölçer!) -> Ortak Yol (F-X -> Trombin IIa -> Fibrin!).",
            "K Vitamini Bağımlı Faktörler (1972): II, VII, IX, X + Protein C ve S (Varfarin bunları inhibe eder; Protein C kısa ömürlü olduğundan ilk gün geçici pıhtı riski -> Heparin köprüsü!).",
            "Doğal Antikoagülanlar & Fibrinoliz: Antitrombin III (Heparin bunu 1000× güçlendirir!), Protein C/S ve tPA (Plazminojeni Plazmine çevirip pıhtıyı eritir -> D-Dimer oluşur! TXA bunu durdurur!).",
            "Kan Grupları (ABO/Rh): O Rh(-) = Evrensel Eritrosit Vericisi (acil travma!); AB = Evrensel Plazma (TDP) Vericisi! Rh(-) gebede Rh(+) temas -> 72 saat içinde Anti-D (RhoGAM)!"
        }
    },
    {
        58, ClinicGroup::Physiology, Urgency::Info, "GİS/KC", "GİS Fizyolojisi, Sindirim & Bilirubin Metabolizması",
        "Mide Asidi · Safra & Pankreas · İndirekt vs. Direkt Sarılık",
        "PARYETAL HÜCRE = HCl + İntrinsik Faktör (B12 Emilimi — Terminal İleum!)!",
        TopicVisual::Abdomen9Quad, 6,
        {
            "Mide Salgısı: Paryetal hücre (HCl + B12 için İntrinsik Faktör — Gastrin, Histamin [H2] ve ACh uyarır; PPI H+/K+-ATPazı bloke eder!) · Şef hücre (Pepsinojen) · Mukus/HCO3- bariyeri (Prostaglandin -> NSAİİ bunu bozar!).",
            "Pankreas & Safra: Sekretin (duodenum asidiyle -> pankreastan HCO3- salar!) · Kolesistokinin/CCK (yağ/protein -> safra kesesini kasar + pankreas enzimleri!).",
            "Emilim Bölgeleri (Sınav Klasiği!): Duodenum = DEMİR · Jejunum = Folat ve çoğu besin · Terminal İleum = B12 VİTAMİNİ ve Safra Tuzları (Crohn/rezeksiyonda B12 eksikliği & safra taşı!).",
            "Bilirubin Metabolizması: Hem -> İndirekt (yağda çözünür, albüminle taşınır, idrara geçmez!) -> Karaciğerde UDP-GT ile konjuge = Direkt (suda çözünür, idrarı koyu çay rengi yapar!).",
            "Sarılık 3 Tipi: Prehepatik (Hemoliz/Gilbert -> İndirekt↑) · Hepatoselüler (Hepatit/Siroz -> AST/ALT↑↑ + karma) · Posthepatik/Kolestatik (Taş/Pankreas başı -> Direkt↑ + ALP/GGT↑↑ + akolik gaita!).",
            "Karaciğer 4 Hayati Görevi: Protein sentezi (Albümin, pıhtılaşma faktörleri -> INR!), Glukoneogenez/Glikojen, Üre döngüsü (Amonyak temizliği!) ve CYP450 ilaç detoksifikasyonu."
        }
    },
    {
        59, ClinicGroup::Physiology, Urgency::Info, "İMMÜN.", "İmmünoloji & Tip I–IV Aşırı Duyarlılıklar",
        "Doğal vs. Kazanılmış · IgG/M/A/E · Tip I–IV Mekanizmaları",
        "TİP I: IgE (Anafilaksi) · TİP II: Sitotoksik · TİP III: İmmün Kompleks · TİP IV: T-Hücre (Geç)!",
        TopicVisual::CognitiveBias, 6,
        {
            "Doğal (Dakikalar — Nötrofil, Makrofaj, NK, Kompleman, Toll-like) vs. Kazanılmış İmmünite (Günler — B hücre [Antikor], CD4 T-helper, CD8 Sitotoksik T ve Bellek hücreleri!).",
            "Antikorlar (GAMED): IgM (İlk yanıt, akut enfeksiyon, pentamer, kompleman!) · IgG (En bol, tek plasentayı geçen, uzun bağışıklık!) · IgA (Mukoza/anne sütü!) · IgE (Anafilaksi & Parazit!).",
            "Tip I (Anında — IgE + Mast/Bazofil): 2. temasta histamin/lökotrien/triptaz fırtınası -> Anafilaksi, alerjik astım, ürtiker!",
            "Tip II (Sitotoksik — IgG/IgM doğrudan hücreye): ABO transfüzyon reaksiyonu, Yenidoğan hemolitik hastalığı, ITP, Goodpasture, Miyastenia Gravis, Graves!",
            "Tip III (İmmün Kompleks — Antijen+Antikor damar/dokuya çöker): SLE nefriti, Post-streptokokal GN (PSGN), Serum hastalığı, Arthus reaksiyonu, PAN!",
            "Tip IV (Hücresel / Geç — T-Lenfosit, Antikor YOK!, 48-72 saat): PPD (Tüberkülin) testi, Kontakt dermatit (nikel/zehirli sarmaşık), SJS/TEN, Tip 1 DM, MS!"
        }
    },
    {
        60, ClinicGroup::Ucep, Urgency::Info, "AŞILAR", "Ulusal Çocukluk & Erişkin Aşı Takvimi (UÇEP)",
        "Doğum -> 13 Yaş Takvim · Erişkin & Gebe Aşıları · Soğuk Zincir",
        "CANLI AŞILAR (KKK, Suçiçeği, BCG, OPA): Gebede & Ağır İmmünsüpresyonda KONTRENDİKE!",
        TopicVisual::VaccineScreen, 6,
        {
            "Çocukluk Takvimi (TR): Doğum (HepB-1) · 1. Ay (HepB-2) · 2. Ay (BCG + 5'li Karma + KPA) · 4. Ay (5'li + KPA) · 6. Ay (HepB-3 + 5'li + OPA) · 9. Ay (KKK ek).",
            "12. Ay ve Sonrası: 12. Ay (KPA rapel + KKK-1 + Suçiçeği) · 18. Ay (5'li rapel + OPA + HepA-1) · 24. Ay (HepA-2) · 48. Ay (4'lü Karma + KKK-2) · 13 Yaş (Td rapel!).",
            "Gebe Aşıları: İnaktif Grip (her trimesterde!) ve Tdap/Td (her gebelikte 27-36. hf veya Td şeması); Canlı aşılar (KKK, Suçiçeği) gebelikte YASAK!",
            "Erişkin & Risk Grupları: ≥65 yaş veya kronik kalp/akciğer/DM -> Yıllık Grip + Pnömokok (PCV/PPSV23) · Sağlık çalışanı (HepB — Anti-HBs >10 koruyucu!) · Splenektomi (Pnömokok+Meningokok+Hib!).",
            "Aşı Kontrendikasyonları: Kesin = Önceki dozda anafilaksi veya ağır immünyetmezlikte canlı aşı. YANLIŞ Engel = Hafif soğuk algınlığı, düşük ateş (<38°C) veya antibiyotik kullanımı aşıya engel DEĞİLDİR!",
            "Soğuk Zincir: Aşılar +2°C ile +8°C arasında saklanır (dondurulmaz!); anafilaksi riski için aşı odasında mutlaka Adrenalin hazır bulunur."
        }
    },
    {
        61, ClinicGroup::Ucep, Urgency::Info, "TARAMA", "Ulusal Kanser & Yenidoğan Taramaları (UÇEP)",
        "KETEM (Meme · Serviks · Kolon) · Topuk Kanı · GKD · İşitme",
        "KETEM: Meme (40-69y / 2y) · Serviks (30-65y / 5y HPV) · Kolon (50-70y / 2y GGK)!",
        TopicVisual::VaccineScreen, 6,
        {
            "Meme Kanseri (KETEM): 40-69 yaş arası kadınlara 2 yılda bir Mamografi (+ 20 yaşından itibaren aylık kendi kendine meme muayenesi ve yıllık klinik muayene).",
            "Serviks Kanseri (KETEM): 30-65 yaş arası kadınlara 5 yılda bir HPV-DNA ve/veya Pap-Smear testi (son 2 testi negatifse 65'te sonlandırılır!).",
            "Kolorektal Kanser (KETEM): 50-70 yaş arası tüm kadın/erkeklere 2 yılda bir Gaitada Gizli Kan (GGK) + 10 yılda bir Kolonoskopi!",
            "Yenidoğan Topuk Kanı (İlk 48-72 saat beslenme sonrası!): Fenilketonüri (PKU), Konjenital Hipotiroidi, Biyotinidaz Eksikliği, Kistik Fibrozis, KAH ve SMA taraması!",
            "Yenidoğan Diğer Taramalar: İşitme taraması (taburcu öncesi OAE/ABR), Kırmızı Refle (konjenital katarakt/retinoblastom!) ve 1-2. ayda Kalça USG (Gelişimsel Kalça Displazisi!).",
            "Erişkin Kardiyometabolik Tarama: Her erişkinde TA ölçümü, riskli/≥40 yaşta AKŞ/HbA1c ve Lipid profili; 65-75 yaş sigara içmiş erkekte tek seferlik AAA Abdominal USG!"
        }
    },
    {
        62, ClinicGroup::Ucep, Urgency::Critical, "ADLİ TIP", "Adli Vaka Bildirimi & TCK Yaralama Raporu",
        "TCK 280 Bildirim · BTM · Yaşamsal Tehlike · Geçici vs. Kesin",
        "TCK 280: Suç Belirtisi Görüp Bildirmemek Suçtur! Tüm Bulguları Santim/Renkle Kaydet!",
        TopicVisual::CognitiveBias, 6,
        {
            "Adli Vaka Kapsamı: Ateşli silah, kesici-delici alet, darp/şiddet, trafik/iş kazası, zehirlenme, intihar girişimi, yanık/elektrik, cinsel saldırı, çocuk/yaşlı ihmali ve şüpheli ölümler!",
            "Adli Rapor Temel 5 Sorusu: 1) Basit Tıbbi Müdahale (BTM) ile giderilebilir mi? 2) Yaşamsal tehlike var mı? 3) Kırık/çıkık (skor 1-6)? 4) Duyuda/organda sürekli zayıflama/kayıp? 5) Yüzde sabit iz?",
            "Yaşamsal Tehlike Örnekleri: Kafatası kırığı, intrakraniyal kanama, pnömo/hemotoraks, batın/toraks nafiz yaralanma, büyük damar/organ rüptürü, >%20 yanık, ciddi zehirlenme!",
            "Geçici vs. Kesin Rapor: Konsültasyon, BT/grafi veya takip tamamlanmadan 'KESİN RAPOR' verme; 'Geçici Rapor' düzenleyip hastanın durumunu koru!",
            "Muayene & Gizlilik: Güvenlik görevlisi muayene odası DIŞINDA bekler (hekimin güvenliği tehlikede değilse!); tüm ekimoz/sıyrık/kesilerin yerini, boyutunu (cm) ve rengini ayrıntılı yaz!",
            "Cinsel Saldırı / İstismar: Hastayı yıkama/giysilerini atma (biyolojik delil!), empatik yaklaş, acil gebelik/CYBE profilaksisi ve derhal adli bildirim + uzman merkez!"
        }
    },
    {
        63, ClinicGroup::Ucep, Urgency::Caution, "ÖLÜM/BİL", "Ölüm Belgesi & Bildirimi Zorunlu Hastalıklar",
        "Doğal vs. Adli Ölüm · ÖBS · Grup A/B/C/D Bildirimleri",
        "ŞÜPHELİ / TRAVMATİK / ANİ AÇIKLANAMAYAN ÖLÜMDE DEFIN RUHSATI VERME -> SAVCILIK!",
        TopicVisual::CognitiveBias, 6,
        {
            "Ölüm Belirleme: Nabız/solunum yokluğu, kalp sesleri yok, pupiller dilate fiks + kornea refleksi yok, düz EKG (hipotermi ve ilaç entoksikasyonu dışlanmış olmalı!).",
            "Adli Ölüm (Ölüm Belgesi Düzenleme -> Cumhuriyet Savcısına Bildir!): Kaza, cinayet, intihar, zehirlenme, iş kazası, cezaevi/gözaltı ölümü, kimliği belirsiz veya nedeni bilinmeyen ani ölüm!",
            "Ölüm Nedeni Yazımı (ÖBS): 'Kardiyak arrest / solunum durması' ölüm nedeni DEĞİLDİR! Altta yatan gerçek zinciri (örn. Akut MI -> Koroner Ateroskleroz) yaz!",
            "Grup A Bildirimi Zorunlu (Anında/24 saat): Kolera, Şarbon, Kuduz, Meningokok, Kızamık, Polio, Kırım-Kongo (KKKA), Tetanos, Difteri, Boğmaca, Tifo, Tüberküloz, Sıtma, HIV, Hepatit B/C!",
            "Sürveyans & İzolasyon: Hava yolu (N95 + negatif basınç: TB, Kızamık, Suçiçeği) · Damlacık (Cerrahi maske: Meningokok, Grip, Boğmaca) · Temas (Önlük+Eldiven: MRSA, C. diff, Uyuz)!",
            "Kesici-Delici Yaralanma (Sağlık Çalışanı): Yarayı sıkmadan bol sabunlu suyla yıka, kaynak hastanın HBsAg/Anti-HCV/Anti-HIV'ine bak (HIV yüksek riskte ilk 72 saatte PEP başla!)."
        }
    },
    {
        64, ClinicGroup::Ucep, Urgency::Info, "SEVK/RAP", "Güvenli Hasta Sevki (SBAR) & Sağlık Raporları",
        "112 Komuta · Sevk Güvenliği · İstirahat · Sürücü/Spor Raporu",
        "ALTIN KURAL: Stabilize Etmeden Hasta Sevk Etme (Cerrahi Kanama Hariç) · SBAR İle Devret!",
        TopicVisual::AbcdeFlow, 6,
        {
            "Güvenli Sevk Kuralı: Sevk öncesi hava yolu/solunum/dolaşım (2 IV, monitör, O2, atel/pelvik kuşak) stabilize edilir; kabul eden hastane/hekimle önceden mutlaka konuşulur!",
            "SBAR Devir Teslimi: S (Situation — kim, şu anki acil sorun) · B (Background — öykü, ilaç, alerji) · A (Assessment — vitaller, muayene, lab/EKG) · R (Recommendation — istenen işlem/konsültasyon)!",
            "Sevk Belgeleri: Eksiksiz epikriz, yapılan tüm ilaçların SAATİ ve DOZU, çekilen EKG/BT/lab çıktıları hastayla birlikte gönderilir.",
            "Tek Hekim Sağlık Raporları (ASM/Poliklinik): Spor/ehliyet/işe giriş öncesi mutlaka tam anamnez (senkop, ailede ani ölüm, epilepsi, görme!), TA, kalp/akciğer oskültasyonu ve gerekirse EKG yap!",
            "Kırmızı Bayrakta Sevk: Ehliyet/spor muayenesinde açıklanamayan üfürüm, ritim bozukluğu, kontrolsüz epilepsi veya ileri görme kaybında tek hekim 'uygundur' verme -> Uzman kurula sevk et!",
            "İstirahat Raporu: Tek hekim bir seferde en fazla 10 gün (kontrol ile +10 gün, yılda toplam 40 gün) istirahat verebilir; üzeri Sağlık Kurulu gerektirir."
        }
    },
    {
        65, ClinicGroup::Ucep, Urgency::Info, "REÇETE", "Akılcı İlaç Kullanımı & Reçete Yazma İlkeleri",
        "WHO 6 Adım · E-Reçete · Kırmızı/Yeşil · Gebe/Yaşlı Güvenliği",
        "5'Lİ GÜVENLİK KİLİDİ: Alerji · Böbrek/KC (eGFR) · Gebelik/Emzirme · Etkileşim · Doz/Süre!",
        TopicVisual::CognitiveBias, 6,
        {
            "WHO Akılcı Reçete 6 Adımı: 1) Sorunu tanımla · 2) Tedavi hedefini koy · 3) Etkililik/güvenlik/maliyetle K-ilacını seç · 4) Net reçete yaz · 5) Hastaya anlat (ne zaman kes/geri gel!) · 6) İzle!",
            "Reçete Zorunlu Unsurları: Tanı (ICD-10), ilaç adı/formu/dozu, kutu sayısı (Romen rakamı), kullanım şekli (S: 2×1 tok/aç), süre ve hekim imza/kaşe/diploma no!",
            "Özel Reçete Renkleri: Beyaz (Normal/E-Reçete) · Yeşil (Psikotrop: Diazepam, Midazolam, Tramadol) · Kırmızı (Uyuşturucu: Morfin, Fentanil, Metilfenidat) · Mor (Kan ürünleri) · Turuncu (Faktörler).",
            "Reçete Öncesi 5 Kilit Kontrol: 1) Gerçek ilaç alerjisi? 2) eGFR/KCFT doz ayarı? 3) Gebe/emziren (ACEi/Statin/Kinolon/Varfarin YASAK!)? 4) Majör etkileşim (QTc/Varfarin/CYP)? 5) Süre net mi?",
            "İlaç Geçimsizliği Örnekleri (Acil!): Seftriakson + Kalsiyum (aynı hattan çökelti!), Prednol + Avil (aynı enjektörde çökelti — karıştırılmaz!), Dekort + Avil (IM karıştırılabilir), Dikloron (ASLA IV!).",
            "Hasta Eğitimi: Her reçetede ilacın amacını, en sık yan etkisini, antibiyotiği tam sürede bitirmeyi ve acil kırmızı bayrak belirtilerini sade dille açıkla (Teach-Back!)."
        }
    },
    {
        66, ClinicGroup::Ucep, Urgency::Info, "ETİK/SPK", "İletişim, Kötü Haber (SPIKES) & Tıp Etiği",
        "Aydınlatılmış Onam · 4 Etik İlke · Karar Kapasitesi · AMA",
        "SPIKES: Ortam · Algı · Davet · Bilgi · Empati · Strateji! 4 İlke: Özerklik · Yarar · Zarar Verme · Adalet!",
        TopicVisual::CognitiveBias, 6,
        {
            "4 Temel Tıp Etiği İlkesi: 1) Özerkliğe Saygı (Aydınlatılmış Onam!) · 2) Yararlılık · 3) Zarar Vermeme (Primum Non Nocere) · 4) Adalet (Kaynakların hakkaniyetli paylaşımı).",
            "SPIKES (Kötü Haber Verme): S (Setting: sessiz özel oda, otur) · P (Perception: hasta ne biliyor?) · I (Invitation: ne kadar bilmek ister?) · K (Knowledge: uyarı cümlesi + sade dil, jargonsuz!) · E (Emotions: empatiyle sessizliğe izin ver) · S (Strategy: sonraki adımı planla!).",
            "Karar Verme Kapasitesi (4 Kriter): Hasta 1) Bilgiyi Anlıyor mu, 2) Durumunu Kavrayıp kendine uyguluyor mu, 3) Seçenekleri Akıl yürüterek tartıyor mu, 4) Tutarlı bir Karar bildiriyor mu?",
            "Tedavi Reddi (AMA — Kendi İsteğiyle Çıkış): Kapasitesi tamsa hasta hayati tedaviyi bile reddedebilir! Riskleri açıkla, alternatif sun, belgelendir ve imzalat; 'istediğin an geri gel' kapısını açık bırak!",
            "Acil Onam İstisnası: Bilinci kapalı, karar kapasitesi olmayan yaşamı tehdit eden acilde yakınlarına ulaşılamıyorsa varsayılan onamla hayat kurtarıcı müdahale DERHAL yapılır!",
            "Tıbbi Hata Açıklaması: Gizleme ve savunmaya geçme -> Hastayı önce stabilize et, dürüst/şeffaf açıkla, içten özür dile, tekrarını önleyecek adımı anlat ve kayda geçir."
        }
    },
    {
        67, ClinicGroup::Ucep, Urgency::Info, "KDT/HATA", "15 Bilişsel Hata, Bayes & Kanıta Dayalı Tıp",
        "3 Katmanlı Piramit · Duyarlılık/Özgüllük · NNT · FAST HUGS",
        "SnNOut (Duyarlı test negatifse DIŞLAR!) · SpPIn (Özgül test pozitifse DOĞRULAR!)!",
        TopicVisual::CognitiveBias, 6,
        {
            "3 Katmanlı Ayırıcı Tanı: 1) En Olası Tanı · 2) Mutlaka Ekarte Edilecek Ölümcül (Can't-Miss) · 3) Nadir Taklitçi. 'Ölümcül olanı eledim mi?' sorusunu her vakada sor!",
            "En Ölümcül 5 Bilişsel Hata: Anchoring (ilk fikre saplanma), Premature Closure (erken kapanma), Confirmation Bias, Diagnostic Momentum (önceki tanıyı sorgusuz taşıma), Stigma!",
            "Tarama & Tanı Testi Matematiği: Duyarlılık = GP/(GP+YN) [SnNOut -> D-Dimer/ANA] · Özgüllük = GN/(GN+YP) [SpPIn -> Troponin/Anti-dsDNA] · PPV prevalansa bağlıdır!",
            "Tedavi Etkisi (KDT): ARR = Kontrol riski - Tedavi riski · NNT (Tedavi Edilmesi Gereken Hasta) = 1 / ARR (ne kadar küçükse ilaç o kadar etkili!) · Meta-analiz & RKÇ en yüksek kanıt!",
            "Yatan Hasta Vizit Kontrolü (FAST HUGS BID): Feeding, Analgesia, Sedation, Tromboemboli prof., Head-up 30°, Ulcer prof., Glisemi, Spontan solunum, Bağırsak, Kateter çıkar, Antibiyotik daralt!",
            "Akılcı Tetkik Kuralı: Sonucu tanını veya tedavini değiştirmeyecek hiçbir testi isteme; her taburculukta net kırmızı bayrak geri dönüş (Safety-Netting) kuralı ver!"
        }
    }
}};

inline const ClinicTopic& get_clinic_topic(size_t idx) noexcept {
    return kClinicTopics[idx < kClinicTopicCount ? idx : 0u];
}

} // namespace acil3ds
