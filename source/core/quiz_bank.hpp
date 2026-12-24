#pragma once

#include "acil_engine.hpp"
#include "acil_models.hpp"
#include "acil_topics.hpp"
#include "drug_formulary.hpp"
#include "exam_atlas.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <string>
#include <vector>

namespace acil3ds {

enum class QuizMode : uint8_t {
    RedFlag   = 0, // Kırmızı Bayrak & Acil Yönetim (28 Vaka)
    OralExam  = 1, // Acil Stajı Sözlü/Teorik Sınavı (28 Soru)
    DrugExam  = 2, // İlaç, Doz & Antidot Testi (24 Soru)
    AbgRad    = 3  // Kan Gazı & Görüntüleme Yorumu (24 Soru)
};

struct QuizItem {
    TopicVisual visual;
    const char* stem;
    const char* options[4];
    uint8_t     correct_idx;
    const char* rationale;
};

// ==================== 1. KIRMIZI BAYRAK & ACİL YÖNETİM (28 Vaka) ====================
inline constexpr size_t kRedFlagBankSize = 32;
inline constexpr std::array<QuizItem, kRedFlagBankSize> kRedFlagBank = {{
    {TopicVisual::ProcedureMap, "28K fıstık yerken nefes darlığı, ürtiker, stridor ve TA 70/40! İlk 1 dakikada ne yaparsın?",
     {"IM Adrenalin 0.5 mg (uyluk dış yan)", "IV Feniramin + Prednol bekle", "Sadece Salbutamol nebül", "Serum triptaz sonucunu bekle"},
     0, "Anafilaksinin TEK birincil ilacı 1:1000 IM Adrenalindir (0.3-0.5 mg uyluk dış yan); lab beklenmez!"},
    {TopicVisual::ChestXrayPnx, "Trafik kazası, TA 72/44, SpO2 %82, sol akciğer sesi YOK, boyun veni dolgun, trakea sağa itilmiş!",
     {"Grafi beklemeden İğne Dekompresyon!", "Acil PA Akciğer Grafisi çek", "IV Furosemid 40 mg ver", "Sadece maske O2 ile izle"},
     0, "Tansiyon Pnömotoraks klinik tanıdır — grafi beklemeden 4-5. İKA (veya 2. İKA) iğne dekompresyon yap!"},
    {TopicVisual::Abdomen9Quad, "26K ani alt karın ağrısı, baş dönmesi, TA 82/52, nabız 126, adet 2 hafta gecikmiş!",
     {"Hızlı beta-hCG + 2 IV yol + POCUS", "Sadece oral Buscopan + taburcu", "Önce Batın BT'ye gönder", "Oral antibiyotik başla"},
     0, "Doğurgan kadında ani karın ağrısı + şok = Rüptüre Ektopik Gebelik! Acil resüsitasyon + K.Doğum!"},
    {TopicVisual::ShockVital, "64E sırta vuran ani 'yırtıcı' göğüs ağrısı, sağ kol TA 198/110, sol kol TA 156/86!",
     {"IV Beta-Bloker (Labetalol) + BT Anjiyo", "Aspirin + Heparin + Fibrinolitik", "Yalnızca Dilaltı Nitrat", "Efor testi planla"},
     0, "Aort Diseksiyonu! Önce IV Beta-Bloker ile HR <60 ve dP/dt düşür; antikoagülan/fibrinolitik ÖLDÜRÜR!"},
    {TopicVisual::BrainCt, "48K 'hayatımın en şiddetli ani göğüs/baş ağrısı' ile geldi, ense hafif sert, GKS 15!",
     {"Acil kontrastsız Beyin BT (SAK!)", "Sadece Migren kokteyli + taburcu", "BT çekmeden hemen LP yap", "IV Aspirin 300 mg ver"},
     0, "Gök gürültüsü baş ağrısı aksi kanıtlanana dek SAK'tır! İlk 6 saatte kontrastsız BT >%98 duyarlıdır!"},
    {TopicVisual::PupilToxidrome, "45E sokakta bilinçsiz bulunmuş, GKS 6, solunum 6/dk, pupiller toplu iğne, Glukoz 92!",
     {"Solunum desteği + IV/IM Nalokson", "IV Flumazenil 0.5 mg", "IV Haloperidol 5 mg", "Aktif kömür içir"},
     0, "Opioid zehirlenmesi (miyozis + solunum depresyonu)! Önce BVM/O2 + Nalokson (hedef solunumun dönmesi)!"},
    {TopicVisual::NeuroExam, "34E 39.5°C ateş, şiddetli baş ağrısı, ense sertliği, konfüzyon ve bacakta solmayan peteşiler!",
     {"Kan kültürü + hemen IV Seftriakson+Deksa", "BT ve LP sonucu çıkana dek bekle", "Oral Amoksisilin + eve gönder", "Yalnızca Parasetamol ver"},
     0, "Bakteriyel Menenjit / Meningokoksemi! Antibiyotik ve Deksametazon BT/LP yüzünden ASLA geciktirilmez!"},
    {TopicVisual::Abdomen9Quad, "74E AF'li, ani çok şiddetli göğüs/karın ağrısı ama batın muayenesi yumuşak! Laktat 5.2!",
     {"BT Anjiyografi (Mezenter İskemi!)", "Gastrit deyip PPI ile gönder", "Sadece lavman yap", "24 saat oral izle"},
     0, "AF'li yaşlıda 'muayene bulgusundan çok daha şiddetli ağrı' + yüksek laktat = Akut Mezenter İskemi!"},
    {TopicVisual::MskOrtho, "Deprem enkazında bacağı 8 saat sıkışmış hasta çıkarılmak üzere! En kritik İLK hamle?",
     {"Çıkarmadan ÖNCE IV yol + %0.9 SF başla!", "Çıkarınca Ringer Laktat başla", "Önce kas ağrısı için Diklofenak", "Turnike olmadan bekle"},
     0, "Crush Sendromu: Ekstremite kurtarılmadan ÖNCE damar yolu açıp K+ içermeyen %0.9 SF (1-1.5 L/sa) başla!"},
    {TopicVisual::MskOrtho, "Tibia kırığına alçı sonrası şiddetli ağrı, pasif parmak germeyle çığlık atıyor! Nabız hâlâ var!",
     {"Alçıyı tamamen kes + Fasyotomi (Kompartman)", "Nabız var deyip Morfin yap", "Bacağı kalpten çok yukarı kaldır", "Buz koyup sabaha bekle"},
     0, "Kompartman Sendromunda nabız kaybı ÇOK GEÇ bulgudur! Pasif germeyle orantısız ağrı = Alçıyı kes + Cerrahi!"},
    {TopicVisual::NeuroExam, "56E ani bel ağrısı + idrar yapamama (glob 800 mL) + perinede uyuşma (eyer anestezisi)!",
     {"Acil Lomber MR + Beyin Cerrahisi (Kauda!)", "IM Diklofenak + Muscoril + eve", "Sadece 1 hafta yatak istirahati", "Fizik tedavi randevusu ver"},
     0, "Kauda Ekina Sendromu kesin cerrahi acildir! Gecikme kalıcı felç ve inkontinans yapar!"},
    {TopicVisual::Abdomen9Quad, "17E ani tek taraflı skrotal ağrı ve kusma (2 saat önce). Testis yukarıda, kremaster refleksi YOK!",
     {"Acil Üroloji / Cerrahi (Testis Torsiyonu!)", "Oral Siprofloksasin 10 gün", "Sadece buz + NSAİİ ile izle", "24 saat sonra poliklinik USG"},
     0, "Ani testis ağrısı + kremaster kaybı = Testis Torsiyonu! İlk 6 saatte detorsiyon testi kurtarır!"},
    {TopicVisual::ShockVital, "32 hf gebe, ani şiddetli ağrısız parlak kırmızı vajinal kanama ile acile geldi! İLK KURAL?",
     {"USG ile Previa dışlanmadan TUŞE YAPMA!", "Derhal spekulum ve bimanuel tuşe", "IV Oksitosin infüzyonu başla", "Oral Aspirin 100 mg ver"},
     0, "3. trimester ağrısız parlak kanama = Plasenta Previa! Dijital vajinal tuşe ölümcül masif kanama başlatır!"},
    {TopicVisual::ShockVital, "28 hf gebe, TA 174/112, şiddetli baş ağrısı, görme bulanıklığı ve tonik-klonik nöbet (Eklampsi)!",
     {"IV Magnezyum Sülfat 4-6 g yükleme!", "IV Fenitoin 20 mg/kg ilk tercih", "Sadece oral Metildopa", "IV Mannitol 1 g/kg"},
     0, "Eklampsi nöbetinde birincil ilaç Diazepam değil IV MgSO4 (4-6 g yükleme + 1-2 g/sa) + Labetalol/Nifedipin!"},
    {TopicVisual::EfastPocus, "Trafik kazası, TA 76/48, HR 132, eFAST'ta Morison poşunda bol serbest sıvı görüldü!",
     {"BT'ye götürmeden Acil Laparotomi!", "Önce kontrastlı tüm vücut BT çek", "24 saat serviste gözlemle", "Sadece oral analjezik ver"},
     0, "Hemodinamik anstabil künt batın travması + eFAST(+) = BT'ye GÖTÜRME, doğrudan ameliyathane!"},
    {TopicVisual::BurnRule9, "Kapalı oda yangınından çıkarılan hasta: Yüzde is, yanmış burun kılı ve yeni ses kısıklığı!",
     {"Ödem kapanmadan ERKEN ENTÜBASYON!", "SpO2 %98 deyip bekle", "Sadece soğuk buhar ver", "Oral ağrı kesici ile izle"},
     0, "İnhalasyon yanığında üst hava yolu ödemi dakikalar içinde kapanır — erken entübasyon hayat kurtarır!"},
    {TopicVisual::BrainCt, "61E 2 saat önce başlayan ani sağ kol/yüz felci ve afazi. Glukoz 108, BT'de kanama YOK, TA 170/96!",
     {"IV Tromboliz (tPA) + BT Anjiyo değerlendir", "TA'yı hemen 110/70'e düşür", "BT normal deyip taburcu et", "Hemen IV Heparin başla"},
     0, "İlk 4.5 saatte kanamasız akut iskemik inmede (TA <185/110) IV Tromboliz + büyük damar için trombektomi!"},
    {TopicVisual::NeuroExam, "40E 7 dakikadır kesintisiz tonik-klonik nöbet geçiriyor, IV damar yolu henüz açılamadı!",
     {"IM Midazolam 10 mg (veya Rektal Diazem)", "IV açılana dek 15 dk bekle", "Ağzına tahta kaşık yerleştir", "Oral Levetirasetam içir"},
     0, "Status Epileptikus (>5 dk): IV yol yoksa IM Midazolam (10 mg) en hızlı ve etkili 1. basamaktır!"},
    {TopicVisual::ShockVital, "72K ateş 39°C, idrar yanması, TA 82/50, SS 26, konfüze, Laktat 4.6! İlk 1 saat paketi?",
     {"2 Kültür + Geniş IV AB + 30 mL/kg SF!", "Önce sadece ateş düşürücü bekle", "Oral Fosfomisin + eve gönder", "Yalnızca Furosemid ver"},
     0, "Septik Şok! İlk 1 saatte 2 set kan kültürü, geniş spektrumlu IV antibiyotik, 30 mL/kg sıvı ve gerekirse Noradrenalin!"},
    {TopicVisual::ShockVital, "58E sirozlu, bol taze kan kusuyor, TA 84/52, Hb 6.4! IV SF + ES + Pantoprazol yanına ne ekle?",
     {"IV Oktreotid + IV Seftriakson!", "Yalnızca oral antasit", "IV Heparin 5000 Ü", "IM Diklofenak 75 mg"},
     0, "Varis kanamasında IV Oktreotid (portal basıncı düşürür) + profilaktik IV Seftriakson mortaliteyi azaltır!"},
    {TopicVisual::AbcdeFlow, "54E tip 1 DM, Glukoz 490, pH 7.14, HCO3 8, K+ 3.0 mEq/L! İnsülin infüzyonundan ÖNCE ne yap?",
     {"Önce %0.9 SF + IV Potasyum (K+ >3.3 ol!)", "Derhal yüksek doz IV İnsülin puşe", "Önce IV NaHCO3 4 ampul", "Sadece oral su içir"},
     0, "DKA'da K+ <3.3 mEq/L iken insülin başlanırsa K+ hızla çöküp ölümcül aritmi/arrest yapar — önce K+ ver!"},
    {TopicVisual::PupilToxidrome, "67E ani tek taraflı görme azalması, şakakta hassasiyet, çiğnerken çene ağrısı, CRP 110!",
     {"Körlüğü önlemek için DERHAL IV Steroid!", "Biyopsi sonucu çıkana dek 1 hafta bekle", "Sadece Parasetamol yaz", "Göz damlası antibiyotik ver"},
     0, "Temporal (Dev Hücreli) Arterit! Diğer gözde kalıcı körlüğü önlemek için biyopsiyi beklemeden steroid başla!"},
    {TopicVisual::PupilToxidrome, "62K ani şiddetli sağ göz/baş ağrısı, kusma, kırmızı göz, ışıkta hale, orta-dilate fiks sert göz!",
     {"Akut Glokom -> Acil Göz + Asetazolamid!", "Konjonktivit damlası yaz", "Pupili genişleten Tropikamid damlat", "Sadece Migren ilacı ver"},
     0, "Akut Açı Kapanması Glokomu! Midriyatik damla YASAK -> Acil Göz Konsültasyonu + göz içi basıncı düşür!"},
    {TopicVisual::MskOrtho, "55E sağ dizde 1 gündür şişlik, kızarıklık, 38.6°C ateş ve eklemi hiç oynatamıyor!",
     {"Acil Artrosentez + IV Antibiyotik (Septik!)", "Gut deyip sadece Kolşisin ver", "Sadece buz ve elastik bandaj", "1 hafta sonra ortopedi randevusu"},
     0, "Akut sıcak monoartrit + ateş aksi kanıtlanana dek SEPTİK ARTRİTTİR -> Eklem yıkımını önlemek için acil aspirasyon + AB!"},
    {TopicVisual::Abdomen9Quad, "68E yüksek ateş, sarılık ve sağ üst kadran ağrısı (Charcot) + konfüzyon + TA 84/54 (Reynolds)!",
     {"Akut Kolanjit -> IV AB + Sıvı + Acil ERCP!", "Sadece oral safra taşı ilacı", "Evde 3 gün diyet izlemi", "Yalnızca Buscopan yap"},
     0, "Reynolds Pentadı = Süpüratif Akut Kolanjit (sepsis)! Acil geniş IV antibiyotik + safra yolu drenajı (ERCP)!"},
    {TopicVisual::ChestXrayPnx, "Bıçaklanma sonrası göğüste nefesle hava emen açık yara (Açık Pnömotoraks)! İlk müdahale?",
     {"3 kenarı bantlı steril örtü + Göğüs Tüpü!", "4 kenarını hava geçmez sıkıca kapat", "Yarayı acilde hemen dik", "Yalnızca oral antibiyotik"},
     0, "4 kenarı kapatırsan Tansiyon Pnx'e döner! 3 kenarlı tek yönlü valf örtüsü + ayrı yerden Tüp Torakostomi!"},
    {TopicVisual::NeuroExam, "65E sürekli akut vertigo, yürüyemiyor, yön değiştiren nistagmus ve Head Impulse NORMAL!",
     {"Santral (Serebellar/Beyin Sapı) İnme -> MR!", "Basit BPPV -> Epley yap eve gönder", "Yalnızca Dramamine ver", "Kulak kiri yıka"},
     0, "HINTS'te Normal Head Impulse + yön değiştiren nistagmus + gövde ataksisi = Posterior sistem İNMESİ!"},
    {TopicVisual::AbcdeFlow, "Pelvik travmalı anstabil hastada üretral meada kan ve yüksek prostat palpe edildi! Ne YAPILMAZ?",
     {"Foley İdrar Sondası takılmaz!", "Pelvik kuşak bağlanmaz", "Kan ürünü verilmez", "eFAST yapılmaz"},
     0, "Üretra rüptürü şüphesinde (meada kan / skrotal hematom / yüksek prostat) FOLEY TAKMA -> Retrograd Üretrografi!"},
    {TopicVisual::PupilToxidrome, "Kimyasal alkali lavabo açıcı göze sıçradı! Acil serviste İLK 10 saniyede ne yaparsın?",
     {"Görme testi beklemeden 30 dk bol SF yıkama!", "Önce detaylı görme keskinliği ölç", "Asit damla ile nötralize et", "Sadece antibiyotikli pomad sür"},
     0, "Kimyasal göz yanığında (özellikle alkali!) her saniye korneayı yakar -> Önce 30 dk bol SF/RL yıkama!"},
    {TopicVisual::ShockVital, "Dirençli hipotansiyon + hiponatremi + hiperkalemi + hipoglisemi + hiperpigmentasyon (Adrenal Kriz)!",
     {"Kortizol beklemeden IV Hidrokortizon 100 mg!", "Sadece oral tuz tableti ver", "Yalnızca IV Furosemid yap", "Kortizol sonucu çıkana dek bekle"},
     0, "Akut Adrenal Krizde laboratuvar beklemeden derhal IV Hidrokortizon 100 mg + bol %0.9 SF + Dekstroz!"},
    {TopicVisual::AbcdeFlow, "4 yaş çocukta ani 39.5°C ateş, salya akması, tripod postürü ve inspiratuar stridor (Epiglottit)!",
     {"Ağzına bakma -> Ameliyathanede entüb.+Seftri.", "Abeslangla boğazını zorla muayene et", "Sadece oral soğuk su içir", "Evde buhar öner"},
     0, "Epiglottitte abeslangla muayene ani ölümcül laringospazm tetikler -> Çocuğu ağlatma, uzmanla hava yolu!"},
    {TopicVisual::LabPanel, "Ateş + anemi (şistosit!) + trombosit 14.000 + konfüzyon + kreatinin 2.8 (TTP)! Hangi işlem YASAK?",
     {"Trombosit transfüzyonu (Plazmaferez yap!)", "Acil Plazmaferez başlatma", "Periferik yaymaya bakma", "IV sıvı desteği"},
     0, "TTP de trombosit vermek mikrovasküler trombüsleri ateşler (ölümcül!) -> Derhal Acil Plazmaferez!"}
}};

// ==================== 2. ACİL STAJI SÖZLÜ / TEORİK SINAVI (28 Çıkmış Soru) ====================
inline constexpr size_t kOralExamBankSize = 32;
inline constexpr std::array<QuizItem, kOralExamBankSize> kOralExamBank = {{
    {TopicVisual::DecontamFlow, "Sağlık çalışanlarında ICRP'ye göre maksimum yıllık radyasyon maruziyet dozu (5 yıllık ortalama)?",
     {"20 mSv/yıl (Halk için 1 mSv/yıl)", "1 mSv/yıl", "100 mSv/yıl", "5 mSv/yıl"},
     0, "ICRP doz sınırı: Radyasyon çalışanları 20 mSv/yıl (5 yıllık ortalama; tek yılda maks 50), halk 1 mSv/yıl!"},
    {TopicVisual::DecontamFlow, "Akut Radyasyon Sendromunda (ARS) >10 Gy maruziyette ve LD50/60 hakkında hangisi DOĞRUDUR?",
     {">10 Gy'de palyatif bakım uygulanır", ">10 Gy'de tüm kaynaklar seferber edilir", "LD50/60 değeri 50 Gy'dir", "İlk 48s lenfosit sayımı yararsızdır"},
     0, "LD50/60 ~3.5-4.5 Gy'dir; >10 Gy nörovasküler sendrom ölümcüldür -> palyatif bakım! Lenfosit en iyi biyobelirteçtir!"},
    {TopicVisual::DecontamFlow, "Radyasyondan korunmada ICRP'nin 3 temel ilkesi hangisidir?",
     {"Gerekçelendirme · ALARA · Doz Sınırlama", "Sadece kurşun önlük giymek", "Yalnızca mesafeyi açmak", "Rutin potasyum iyodür dağıtmak"},
     0, "ICRP 3 temel ilke: Justification (Gerekçelendirme), Optimizasyon (ALARA) ve Doz Sınırlaması!"},
    {TopicVisual::DecontamFlow, "İyonlaştırıcı radyasyon türleri ve doğru zırhlama eşleştirmesi hangisidir?",
     {"Alfa:Kağıt · Beta:Plastik · Gama:Kurşun", "Alfa:Kurşun · Gama:Kağıt", "Beta:Kurşun · Nötron:Kağıt", "Hepsi yalnızca kağıtla durur"},
     0, "Alfa kağıt/cilt, Beta plastik/Al, Gama/X-ışını kurşun, Nötron su/beton ile zırhlanır!"},
    {TopicVisual::PupilToxidrome, "Organofosfat zehirlenmesinde aşağıdakilerden hangisi EN AZ beklenir?",
     {"Midriyazis (Göz bebeği büyümesi)", "Bronkore ve hipersekresyon", "Bradikardi", "Ürinasyon ve fasikülasyon"},
     0, "Organofosfat kolinerjik toksidrom yapar (DUMBELS + MİYOZİS + bradikardi); midriyazis antikolinerjik bulgusudur!"},
    {TopicVisual::PupilToxidrome, "Organofosfat zehirlenmesinde IV Atropin tedavisini SONLANDIRMA / YETERLİLİK ölçütü nedir?",
     {"Akciğer sekresyonlarının (bronkore) kuruması", "Pupillerin tam dilate olması", "Nabzın 160/dk'ya çıkması", "Sadece 1 ampul verilmesi"},
     0, "Atropin hedefi pupil çapı değil, hastayı öldüren BRONKORE/RAL'in kuruması ve HR>80 / SBP>80 olmasıdır!"},
    {TopicVisual::DecontamFlow, "Aktif kömürün TEKRARLAYAN ÇOKLU DOZ (MDAC) verilmesinin endike olduğu klasik ilaç grubu?",
     {"Karbamazepin, Teofilin, Fenobarbital, Dapson", "Etanol, Metanol ve Etilen Glikol", "Demir, Lityum ve Kurşun", "Kostik asit ve hidrokarbonlar"},
     0, "Enterohepatik dolaşıma giren/yavaş salınımlı 5'li (ABCD-T: Karbamazepin, Dapson, Fenobarbital, Kinin, Teofilin) MDAC ister!"},
    {TopicVisual::DecontamFlow, "Aşağıdaki zehirlenmelerden hangisinde Aktif Kömür ve Gastrik Lavaj KESİN KONTRENDİKEDİR?",
     {"Kostik (asit/baz) ve Hidrokarbon alımı", "1 saat içinde Parasetamol alımı", "1 saat içinde TCA alımı", "Teofilin aşırı dozu"},
     0, "Kostik maddeler perforasyon, hidrokarbonlar ise kimyasal aspirasyon pnömonisi yapar -> Kömür/Lavaj YASAK!"},
    {TopicVisual::AbgMeter, "Sahte içki sonrası görme kaybı + Yüksek AG Metabolik Asidoz gelişen hastada ilk tanı?",
     {"Metanol zehirlenmesi (Formik asit!)", "İzopropil alkol zehirlenmesi", "Basit etanol sarhoşluğu", "Benzodiazepin aşırı dozu"},
     0, "Metanol formik aside dönüşerek optik sinir hasarı (körlük) ve ağır HAGMA yapar -> Fomepizol/Etanol + Diyaliz!"},
    {TopicVisual::AbgMeter, "İzopropil alkol (dezenfektan) zehirlenmesini Metanol ve Etilen Glikolden ayıran kilit özellik?",
     {"Ketonüri vardır ama METABOLİK ASİDOZ YOK!", "Ağır körlük ve optik atrofi yapar", "İdrarda oksalat kristali ve ABY yapar", "Kesinlikle Fomepizol gerekir"},
     0, "İzopropil alkol asetona dönüşür -> Meyvemsi nefes + ketonüri + yüksek ozmolal açık ama ASİDOZ YOKTUR!"},
    {TopicVisual::ChestXrayPnx, "Dalıştan yüzeye çıktıktan İLK 10 DAKİKADA ani bilinç kaybı ve hemiparezi gelişti! Tanı?",
     {"Arteriyel Gaz Embolisi (AGE) -> HBOT!", "Basit kulak barotravması", "Tip I Dekompresyon ('Bends')", "Hiperventilasyon sendromu"},
     0, "Çıkışta ilk 10 dakikadaki nörolojik/kardiyak çöküş = AGE! Dekompresyon (DCS) genelde 15 dk - 24 saatte çıkar!"},
    {TopicVisual::ChestXrayPnx, "Dekompresyon hastalığında (DCS) 'Chokes' tablosu neyi ifade eder ve tedavisi nedir?",
     {"Pulmoner DCS (Tip II) -> %100 O2 + SF + HBOT", "Hafif cilt kaşıntısı -> Aspirin + Steroid", "Orta kulak ağrısı -> Dekonjestan", "Sadece su içi rekompresyon"},
     0, "Chokes, pulmoner dolaşıma azot embolisidir (Tip II ağır DCS)! Tedavi: %100 O2 + IV SF + HBOT (Steroid/Aspirin yok!)."},
    {TopicVisual::ProcedureMap, "IgE bağımlı klasik Anafilaksi patofizyolojisi hakkında hangisi DOĞRUDUR?",
     {"2. temasta mast hücre degranülasyonu olur", "1. temasta hemen mediatör salınır", "Tip III immün kompleks reaksiyonudur", "Sadece cilt döküntüsüyle tanı konur"},
     0, "IgE bağımlı Tip I reaksiyonda ilk temasta duyarlanma, 2. temasta mast/bazofil degranülasyonu olur!"},
    {TopicVisual::ProcedureMap, "Beta-bloker kullanan hastada IM Adrenaline dirençli refrakter Anafilaksi şokunda ne verilir?",
     {"IV Glukagon 1-5 mg (cAMP artışı!)", "IV Verapamil 5 mg", "Yalnızca oral Setirizin", "IV Furosemid 40 mg"},
     0, "Beta-blokerler adrenalinin beta etkisini engeller -> IV Glukagon beta reseptöründen bağımsız cAMP artırır!"},
    {TopicVisual::MskOrtho, "Crush sendromunda Akut Böbrek Yetmezliğine (ABY) yol açan temel patofizyolojik mekanizma?",
     {"Kas yıkımından salınan Miyoglobin birikimi", "Trombositoz ve hiperkalsemi", "Hipokalemiye bağlı tübül spazmı", "Aşırı su içilmesi"},
     0, "Miyoglobin renal tübüllerde çökerek obstrüksiyon ve tübüler nekroz yapar -> Erken bol %0.9 SF + alkalinizasyon!"},
    {TopicVisual::ProcedureMap, "AHA Temel Yaşam Desteği (TYD) sırasında aşağıdakilerden hangisi YANLIŞTIR?",
     {"Her 30 basıdan sonra nabız kontrolü yapılır", "Hız 100-120/dk, derinlik 5-6 cm olmalıdır", "30 göğüs basısı : 2 soluk uygulanır", "OED analiz ederken hastaya dokunulmaz"},
     0, "Her 30 basıda değil, 2 dakikada (5 siklus) bir ritim/nabız kontrolü yapılır; kesintiler <10 sn olmalıdır!"},
    {TopicVisual::ProcedureMap, "Kardiyak arrestte 60-90 saniyede IV damar yolu açılamazsa Adrenalin için İLK alternatif yol?",
     {"Kemik İçi (IO — İntraosseöz) yol!", "İntramüsküler (IM) gluteal yol", "Subkutan yol", "Oral / Nazogastrik yol"},
     0, "IV yol açılamıyorsa 1. alternatif IO (proksimal tibia/humerus) yoldur; tüm arrest ilaçları/sıvılar verilir!"},
    {TopicVisual::ProcedureMap, "Kardiyak arrest sırasında Spontan Dolaşımın Geri Dönüşünün (ROSC) en erken monitör göstergesi?",
     {"Kapnografide EtCO2'nin ani >35-40 mmHg artışı", "SpO2'nin %80'e düşmesi", "Vücut ısısının 35°C olması", "Pupillerin büyümesi"},
     0, "Kalp yeniden kan pompalamaya başlayınca akciğere gelen CO2 hızla artar -> EtCO2 ani sıçrama yapar!"},
    {TopicVisual::ChestXrayPnx, "Göğüs travmasında ≥2 ardışık kostada ≥2 yerden kırıkla paradoks solunum (Flail Chest) tedavisi?",
     {"Güçlü Analjezi + O2 + Dengeli Sıvı (+NIV)", "Göğsü elastik bandajla sıkıca sarmak", "Agresif 5 L kristalloid yüklemek", "Rutin acil torakotomi"},
     0, "Yelken göğüste asıl ölüm nedeni alttaki PULMONER KONTÜZYONDUR! Güçlü analjezi, O2 ve sıvı kısıtlaması esastır!"},
    {TopicVisual::ChestXrayPnx, "Toraks travmasında Tüp Torakostomi sonrası ACİL TORAKOTOMİ gerektiren Masif Hemotoraks eşiği?",
     {"İlk >1500 mL veya saatte >200 mL (2-4 sa)", "İlk 300 mL seröz sıvı gelmesi", "50 mL/saat kan gelmesi", "Yalnızca hava kaçağı olması"},
     0, "Başlangıçta >1500 mL kan veya 2-4 saat boyunca >200 mL/saat devam eden kanama = Acil Torakotomi!"},
    {TopicVisual::Abdomen9Quad, "Sirozlu hastada tanısal/terapötik Parasentez için KESİN kontrendikasyon hangisidir?",
     {"Klinik belirgin DİK / primer fibrinoliz", "INR değerinin 1.8 olması", "Trombositin 60.000 olması", "Hafif ateş bulunması"},
     0, "Sirozda izole yüksek INR veya orta trombositopeni engel değildir; kesin kontrendikasyon klinik DİK'tir!"},
    {TopicVisual::ChestXrayPnx, "Plevral sıvıda Light Kriterlerine göre aşağıdakilerden hangisi EKSÜDA lehinedir?",
     {"Plevra/Serum Protein >0.5 veya LDH >0.6", "Plevra/Serum Protein <0.3", "Plevra/Serum LDH <0.4", "Sadece KKY bulunması"},
     0, "Light'ta 3 kriterden 1'i bile pozitifse EKSÜDA (Pnömoni, TB, Malignite, PE)! Hepsi negatifse Transüda (KKY/Siroz)!"},
    {TopicVisual::MskOrtho, "Aksiyel yüklenme (sığ suya balıklama) sonucu oluşan C1 Atlas halkası patlama kırığının özel adı?",
     {"Jefferson Kırığı (C1)", "Hangman Kırığı (C2)", "Clay-Shoveler Kırığı (C7)", "Monteggia Kırığı"},
     0, "C1 patlama = Jefferson · C2 pars hiperekstansiyon = Hangman · C7 spinöz avülsiyon = Clay-Shoveler!"},
    {TopicVisual::CognitiveBias, "Acil servise ajitasyonla gelen, konuşulabilen ve yakın şiddet riski olmayan hastada İLK yaklaşım?",
     {"Sözel yatıştırma ve sakin ortam sağlama", "Derhal 4 nokta fiziksel kısıtlama", "Yüksek doz IV sedasyon puşesi", "Değerlendirmeden taburcu etme"},
     0, "İletişim kurulabilen ajite hastada ilk basamak sözel de-eskalasyon ve güvenli ortamdır; tıbbi nedenleri dışla!"},
    {TopicVisual::BrainCt, "Bilateral veya kronik Subdural Hematom ile Epidural Hematom kıyaslandığında hangisi DOĞRUDUR?",
     {"Subdural venözdür, sütür geçer, hilal şekilli", "Epidural venözdür, sütürleri geçer", "Subdural bikonveks lens şeklindedir", "Epidural daima daha mortaldir"},
     0, "Subdural köprü ven kaynaklı hilal şeklindedir, sütür geçer ve alttaki beyin hasarı nedeniyle mortalitesi yüksektir!"},
    {TopicVisual::AbcdeFlow, "ATLS Primer Bakı 'Ölümcül 6'lı' içinde OLMAYIP Sekonder Bakı 8'lisinde yer alan yaralanma?",
     {"Torasik Aort Yaralanması / Pulm. Kontüzyon", "Tansiyon Pnömotoraks", "Açık Pnömotoraks", "Masif Hemotoraks"},
     0, "Ölümcül 6'lı: Hava yolu, Tans.Pnx, Açık Pnx, Masif Hemo, Yelken Göğüs, Tamponad. Aort ve kontüzyon Sekonder 8'lidedir!"},
    {TopicVisual::AbcdeFlow, "Dehidratasyonda NICE CG174'e göre oral alamayan erişkinde rutin günlük idame su miktarı?",
     {"25–30 mL/kg/gün (+ ~1 mmol/kg Na/K)", "100 mL/kg/gün %0.9 SF", "5 mL/kg/gün saf su", "Sadece 500 mL/gün"},
     0, "NICE CG174 rutin idame: 25-30 mL/kg/gün (yaşlı/KKY/KBY'de 20-25 mL/kg/gün) + 50-100 g glukoz!"},
    {TopicVisual::ProcedureMap, "Anafilaksi hastasında IM Adrenalin sonrası 5. dk'da TA 80/50 ve SpO2 %84 devam ediyor! Öncelik?",
     {"Yüksek O2 + Hızlı IV SF + 2. IM Adrenalin!", "Sadece 1 saat daha bekle", "Oral antihistaminik verip gönder", "IV Beta-bloker başla"},
     0, "Hipotansiyon ve hipoksi sürüyorsa eşzamanlı O2 + hızlı IV SF resüsitasyonu + 5 dk'da tekrar IM Adrenalin gerekir!"},
    {TopicVisual::VaccineScreen, "Ulusal KETEM kanser taramasında Meme, Serviks ve Kolon başlama yaşları sırasıyla kaçtır?",
     {"Meme 40 · Serviks 30 · Kolon 50 yaş", "Meme 20 · Serviks 50 · Kolon 30 yaş", "Hepsi 65 yaşında başlar", "Meme 55 · Serviks 45 · Kolon 70"},
     0, "KETEM: Meme 40-69 (2y mamografi) · Serviks 30-65 (5y HPV) · Kolon 50-70 (2y GGK + 10y kolonoskopi)!"},
    {TopicVisual::O2HbCurve, "Oksihemoglobin (O2-Hb) ayrışma eğrisini SAĞA kaydırıp dokuya O2 bırakmayı kolaylaştıran grup?",
     {"pH↓ (Asidoz) · CO2↑ · 2,3-DPG↑ · Ateş↑", "Alkaloz · Hipotermi · Fetal Hb (HbF)", "Karbonmonoksit · Düşük CO2", "Methemoglobinemi"},
     0, "CADET Face Right (Bohr Etkisi): CO2↑, Asit(pH↓), 2,3-DPG↑, Egzersiz ve Ateş↑ eğriyi sağa kaydırır!"},
    {TopicVisual::NephronMap, "Nefronda glukoz ve aminoasitlerin %100'ünün ve sodyumun ~%65'inin geri emildiği segment?",
     {"Proksimal Tübül (SGLT2i bölgesi)", "Henle inen ince kol", "Distal tübül", "Toplayıcı kanal"},
     0, "Proksimal tübül glukoz/aminoasidin %100'ünü, Na/suyun %65'ini ve HCO3'ün %85'ini geri emer!"},
    {TopicVisual::CognitiveBias, "Şüpheli, travmatik veya nedeni bilinmeyen ani ölümle acile getirilen hastada hekimin yasal görevi?",
     {"Defin ruhsatı verme -> Cumhuriyet Savcılığı!", "Doğrudan doğal ölüm belgesi imzala", "Sadece kardiyak arrest yazıp ver", "Aileye sorup karar ver"},
     0, "Adli/şüpheli/travmatik ölümlerde hekim defin ruhsatı düzenlemez -> Adli bildirim / Cumhuriyet Savcısı!"}
}};

// ==================== 3. İLAÇ, DOZ & ANTİDOT TESTİ (24 Soru) ====================
inline constexpr size_t kDrugExamBankSize = 32;
inline constexpr std::array<QuizItem, kDrugExamBankSize> kDrugExamBank = {{
    {TopicVisual::DecontamFlow, "Parasetamol zehirlenmesinde (4. saat >150 mcg/mL) glutatyonu yenileyen özgül antidot?",
     {"IV N-Asetilsistein (NAC)", "IV Flumazenil", "IV Pralidoksim (PAM)", "IV Atropin"},
     0, "NAC toksik NAPQI metabolitini detoksifiye eder (150 mg/kg -> 50 -> 100 mg/kg IV)!"},
    {TopicVisual::ProcedureMap, "%2 Aritmal (Lidokain) ampulün 1 mL'sinde kaç mg etken madde bulunur?",
     {"20 mg/mL (5 mL ampul = 100 mg)", "2 mg/mL", "200 mg/mL", "10 mg/mL"},
     0, "Altın sulandırma kuralı: %X solüsyon = X × 10 mg/mL! Yani %2 = 20 mg/mL, %10 = 100 mg/mL!"},
    {TopicVisual::ShockVital, "Unfraksiyone Heparin (UFH) aşırı dozunda son 1 saatte verilen her 100 Ü için antidot?",
     {"Protamin Sülfat 1 mg (yavaş IV, maks 50)", "IV K Vitamini 10 mg", "IV Traneksamik Asit 1 g", "IV Kalsiyum Glukonat 10 mL"},
     0, "Protamin Sülfat 1 mg / 100 Ü UFH oranıyla heparinle tuz kompleksi oluşturur (yavaş IV — anafilaksi riski!)."},
    {TopicVisual::AbgMeter, "TCA aşırı dozunda QRS 146 ms ve aVR'de R >3 mm görüldüğünde 1. seçenek antidot?",
     {"IV Sodyum Bikarbonat (1-2 mEq/kg bolus)", "IV Fizostigmin 2 mg", "IV Flumazenil 0.5 mg", "IV Prokainamid"},
     0, "IV NaHCO3 kanı alkalize edip Na+ yükleyerek hızlı Na+ kanal blokajını çözer; Fizostigmin TCA'da asistoli yapar!"},
    {TopicVisual::PupilToxidrome, "Yangın dumanı sonrası koma, şok ve Laktat 12 mmol/L (Siyanür şüphesi)! En güvenli antidot?",
     {"IV Hidroksokobalamin 5 g (Cyanokit)", "IV Nalokson 2 mg", "Oral Aktif Kömür 50 g", "IV Atropin 3 mg"},
     0, "Hidroksokobalamin siyanürü zararsız B12'ye (siyanokobalamin) bağlar; CO eşliğinde de güvenlidir!"},
    {TopicVisual::ShockVital, "Lokal anestezik (Bupivakain) yanlışlıkla IV gidip kardiyak arrest yaptı (LAST)! Özgül kurtarma?",
     {"IV İntralipid %20 (1.5 mL/kg bolus!)", "IV Propofol 200 mg", "IV Lidokain 100 mg", "IV Vazopresin 40 Ü"},
     0, "LAST arrestinde İntralipid %20 'lipid sink' etkisiyle ilacı çeker; Propofol ve Lidokain KULLANILMAZ!"},
    {TopicVisual::PupilToxidrome, "Metoklopramid (Metpamid) sonrası boyun kasılması ve gözlerin yukarı kayması (Akut Distoni)!",
     {"Biperiden (Akineton) 2.5-5 mg IM/IV", "IV Haloperidol 5 mg", "IV Adrenalin 1 mg", "IV Furosemid 40 mg"},
     0, "D2 blokajına bağlı akut distoni santral antikolinerjik Biperiden (veya Difenhidramin) ile hızla düzelir!"},
    {TopicVisual::ShockVital, "Hipotansif travma veya ağır astım hastasında RSI entübasyon için en uygun indüksiyon ilacı?",
     {"Ketamin (1-2 mg/kg IV)", "Yüksek doz Propofol", "Yüksek doz Tiyopental", "Tek başına Midazolam"},
     0, "Ketamin hem sempatik destekle tansiyonu korur hem güçlü bronkodilatasyon sağlar!"},
    {TopicVisual::AbcdeFlow, "Ağır Crush Sendromu veya geniş yanık (>48 saat) hastasında RSI'da KESİN YASAK paralitik?",
     {"Süksinilkolin (Ölümcül Hiperkalemi!)", "Roküronyum", "Veküronyum", "Sisatraküryum"},
     0, "Süksinilkolin depolarizan blokerdir; yanık, crush ve nöromüsküler hastalıkta K+'yı fırlatıp VF yapar -> Roküronyum!"},
    {TopicVisual::ShockVital, "Multipl travma ve postpartum kanamada (PPK) IV Traneksamik Asit (TXA) için altın pencere?",
     {"İlk 3 saat içinde (1 g IV 10 dk)", "24 saat sonra başlanmalı", "Yalnızca Hb <5 olunca", "Sadece oral tablet olarak"},
     0, "CRASH-2 ve WOMAN: TXA ilk 3 saatte mortaliteyi anlamlı azaltır; 3 saatten sonra travmada verilmez!"},
    {TopicVisual::AbgMeter, "Hiperkalemide geniş QRS görüldüğünde 1-3 dakikada membranı koruyan (K+'yı düşürmeyen) ilaç?",
     {"IV %10 Kalsiyum Glukonat 10 mL (1 g)", "Oral K+ bağlayıcı", "IV Furosemid tek başına", "IV Magnezyum Sülfat"},
     0, "IV Ca Glukonat eşik potansiyelini yükselterek kalbi 30-60 dk korur; ardından İnsülin+Dekstroz ile K+ düşürülür!"},
    {TopicVisual::AbcdeFlow, "Alkolik malnütrisyonlu hipoglisemik hastada %20 Dekstrozdan ÖNCE/BİRLİKTE hangi vitamin?",
     {"IV Tiamin (B1 Vitamini) 100 mg", "IV B12 (Dodex) 1000 mcg", "Oral D Vitamini", "IV K Vitamini"},
     0, "Tiamin eksikliğinde glukoz yüklenmesi akut Wernicke Ensefalopatisi (konfüzyon, oftalmopleji, ataksi) tetikler!"},
    {TopicVisual::ShockVital, "Komplike olmayan kadın akut sistitinde gebelikte de güvenle kullanılan tek doz antibiyotik?",
     {"Fosfomisin (Monurol) 3 g Şase", "Siprofloksasin 500 mg", "Doksisiklin 100 mg", "Trimetoprim 1. trimesterde"},
     0, "Fosfomisin (Kategori B) alt İYE'de tek dozla etkilidir (Piyelonefritte kullanılmaz!); kinolon ve tetrasiklin gebede YASAK!"},
    {TopicVisual::ShockVital, "Aşağıdaki analjeziklerden hangisi YALNIZCA IM uygulanır ve ASLA IV verilmez?",
     {"Diklofenak (Dikloron / Voltaren 75 mg)", "Parasetamol (Parol flakon)", "Fentanil", "Deksketoprofen (Arveles)"},
     0, "Diklofenak (Dikloron/Voltaren ampul) sadece derin intragluteal IM uygulanır, asla IV verilmez!"},
    {TopicVisual::ShockVital, "Hipotansif kafa travmalı hastada herniasyon/beyin ödeminde Mannitol yerine hangisi tercih edilir?",
     {"%3 Hipertonik NaCl (250 mL IV)", "IV Deksametazon 16 mg", "%5 Dekstroz hipotonik sıvı", "IV Furosemid 80 mg"},
     0, "Mannitol ozmotik diürezle hipotansiyonu derinleştirir; %3 NaCl hem ICP'yi düşürür hem tansiyonu korur! Steroid travmada YASAK!"},
    {TopicVisual::PupilToxidrome, "Kokain zehirlenmesinde göğüs ağrısı, HT ve ajitasyon için 1. basamak tedavi nedir?",
     {"IV Benzodiazepin + Nitrat", "Tek başına IV Propranolol", "IV Haloperidol yüksek doz", "IV Atropin 1 mg"},
     0, "Benzodiazepin santral sempatik fırtınayı keser; saf Beta-bloker karşılanmamış Alfa-1 vazospazmı artırabilir!"},
    {TopicVisual::AbgMeter, "İlaç/madde zehirlenmesinde Flumazenil'in rutin KULLANILMAMASININ en önemli nedeni?",
     {"Kronik kullanıcı/TCA'da dirençli NÖBET!", "Ağır hipoglisemi yapması", "Böbrek yetmezliği yapması", "Ağır bradikardi yapması"},
     0, "Flumazenil kronik benzodiazepin kullanıcılarında veya karma TCA alımında tedaviye dirençli status epileptikus yapar!"},
    {TopicVisual::ShockVital, "Erişkin bakteriyel menenjitte ampirik tedaviye (Seftriakson+Vankomisin) ne zaman Deksametazon eklenir?",
     {"İlk antibiyotikle BİRLİKTE veya 15 dk ÖNCE", "Antibiyotikten 3 gün sonra", "Yalnızca ateş düşünce", "Menenjitte steroid yasaktır"},
     0, "Deksametazon (10 mg IV) pnömokok menenjitinde bakteriyel lizis inflamasyonunu, mortaliteyi ve sağırlığı azaltır!"},
    {TopicVisual::AbcdeFlow, "IV Potasyum Klorür (KCl) replasmanında periferik damardan maksimum güvenli hız nedir?",
     {"Maks 10 mEq/saat (ASLA puşe yapılmaz!)", "40 mEq 2 dakikada IV puşe", "50 mEq/saat periferikten", "Sadece IM enjeksiyon"},
     0, "IV KCl puşesi ani kardiyak arrest (VF/asistoli) yapar! Periferik maks 10 mEq/saat, santral maks 20 mEq/saat!"},
    {TopicVisual::ShockVital, "Akut migren atağında acil serviste opioid yerine 1. basamak tercih edilen antiemetik + analjezik?",
     {"IV Metoklopramid 10 mg + NSAİİ + SF", "IV Morfin 10 mg", "IV Diazepam 20 mg", "Oral Amoksisilin"},
     0, "Metoklopramid (dopamin antagonisti) + NSAİİ + IV SF migrende çok etkilidir; opioidler ribound ağrı yapar!"},
    {TopicVisual::DecontamFlow, "Demir zehirlenmesinde (çocukta GİS kanama + HAGMA + radyoopak haplar) özgül şelatör antidot?",
     {"IV Deferoksamin (Pembe şarap idrar!)", "Oral Aktif Kömür", "IV Nalokson", "IV Protamin Sülfat"},
     0, "Aktif kömür demiri bağlamaz! Ağır demir toksisitesinde IV Deferoksamin verilir (ferrioksamin idrarı pembe-turuncu yapar!)."},
    {TopicVisual::ShockVital, "Akut kanlı ateşli bakteriyel gastroenteritte (dizanteri) hangi ilaç KULLANILMAMALIDIR?",
     {"Loperamid (Toksik megakolon / HÜS!)", "Oral Rehidratasyon Sıvısı (ORS)", "IV %0.9 SF", "Ondansetron (kusmada)"},
     0, "İnvaziv/kanlı ishalde antimotilite (Loperamid) toksini içeride tutup toksik megakolon ve HÜS riskini artırır!"},
    {TopicVisual::ShockVital, "Akut KKB (Verapamil/Amlodipin) şokunda miyokard inotropisini kurtaran metabolik tedavi?",
     {"Yüksek Doz İnsülin Öglisemi (1 Ü/kg) + Ca!", "Yalnızca oral su içirme", "IV Furosemid 80 mg", "IV Beta-bloker"},
     0, "KKB insülin salınımını da bloke eder; Yüksek Doz İnsülin (HIE + Dekstroz) + IV Kalsiyum miyokard kasılmasını kurtarır!"},
    {TopicVisual::ProcedureMap, "Yara pansumanında yara İÇİNE Batikon/alkol/H2O2 sürülmemesinin temel nedeni nedir?",
     {"Sağlıklı dokuya/fibroblastlara toksiktir!", "Hiçbir mikrobu öldürmez", "Alerji yapmaz", "Sadece maliyetlidir"},
     0, "Yara içi bol steril %0.9 SF ile yıkanır; Batikon yalnızca yaranın dış çevre sağlam derisini silmek içindir!"},
    {TopicVisual::LabPanel, "Metformin kullanan diyabetik hastada hangi eGFR eşiğinin altında laktik asidoz riski nedeniyle KESİLİR?",
     {"eGFR < 30 mL/dk", "eGFR < 90 mL/dk", "Hiçbir zaman kesilmez", "Yalnızca eGFR < 5"},
     0, "Metformin eGFR <30 mL/dk, ağır hipoksi, şok ve sepsiste laktik asidoz riski nedeniyle kesilir!"},
    {TopicVisual::LabPanel, "SGLT2 inhibitörü (Empagliflozin) kullanan diyabetikte kan şekeri 190 iken HAGMA + keton(+) gelişti!",
     {"Öglisemik DKA (İnsülin + Dekstroz + SF!)", "DKA olamaz çünkü şeker <250", "Basit açlık ketozu", "Sadece Metformin ekle"},
     0, "SGLT2i idrarla glukoz attığı için kan şekeri <250 iken bile ağır Öglisemik DKA yapabilir!"},
    {TopicVisual::ShockVital, "Mekanik protez kalp kapağı veya orta-ağır Mitral Darlığı olan AF hastasında hangi antikoagülan ŞART?",
     {"Varfarin (DOAC kesin KONTRENDİKE!)", "Apiksaban 5 mg 2×1", "Rivaroksaban 20 mg", "Tek başına Aspirin 100 mg"},
     0, "Mekanik kapak ve orta-ağır Mitral Darlıkta DOAC'lar kontrendikedir -> Mutlaka Varfarin + INR takibi!"},
    {TopicVisual::LabPanel, "Megaloblastik anemide B12 eksikliğini dışlamadan tek başına Folik Asit verilmesinin temel tehlikesi?",
     {"Anemi düzelir ama NÖROLOJİK HASAR ilerler!", "Ağır hiperkalemi yapar", "Hemen karaciğer yetmezliği yapar", "Hiçbir riski yoktur"},
     0, "Tek başına Folik Asit hematolojik tabloyu düzeltip subakut kombine kord dejenerasyonunu maskeler/ilerletir!"},
    {TopicVisual::ShockVital, "Akut gut atağı (podagra) ile gelen ve düzenli Allopürinol kullanan hastada doğru ilaç yönetimi?",
     {"Allopürinolü KESME + NSAİİ/Kolşisin ekle!", "Allopürinolü derhal kes", "Allopürinol dozunu 3 katına çıkar", "Yalnızca antibiyotik başla"},
     0, "Atak sırasında ürik asidi ani değiştirmek atağı uzatır -> Mevcut Allopürinol kesilmez, yeni de başlanmaz!"},
    {TopicVisual::DecontamFlow, "Acilde aynı enjektör içinde çökelti (geçimsizlik) yaptığı için KARIŞTIRILMAMASI gereken ikili?",
     {"Prednol (Metilpred.) + Avil (Feniramin)!", "SF + Parasetamol", "SF + Fentanil", "Deksametazon + SF"},
     0, "Prednol + Avil ve Seftriakson + Kalsiyum solüsyonları fiziksel çökelti yapar -> Asla aynı enjektör/hatta verme!"},
    {TopicVisual::PupilToxidrome, "Herpes Zoster (Zona) hastasında postherpetik nevraljiyi azaltmak için Valasiklovir ne zaman başlanmalı?",
     {"Döküntü sonrası İLK 72 SAAT içinde!", "2 hafta sonra döküntü geçince", "Yalnızca ateş 40°C olunca", "Antiviral kullanılmaz"},
     0, "Oral Asiklovir/Valasiklovir ilk 72 saatte başlandığında iyileşmeyi hızlandırır ve nevraljiyi azaltır!"},
    {TopicVisual::AbgMeter, "Lokal anestezik (Prilokain/Benzokain) sonrası çikolata rengi kan + SpO2 %85 sabit (Methemoglobinemi) antidotu?",
     {"IV Metilen Mavisi (1-2 mg/kg)", "IV Nalokson", "IV Protamin Sülfat", "IV Flumazenil"},
     0, "Methemoglobinemi O2 ile düzelmez, SpO2 ~%85'te sabitlenir -> Antidot IV Metilen Mavisi (G6PD'de C vit!)!"}
}};

// ==================== 4. KAN GAZI & GÖRÜNTÜLEME YORUMU (24 Soru) ====================
inline constexpr size_t kAbgRadBankSize = 32;
inline constexpr std::array<QuizItem, kAbgRadBankSize> kAbgRadBank = {{
    {TopicVisual::AbgMeter, "AKG: pH 7.14, pCO2 22, HCO3 8, Na 136, Cl 98! Anyon açığı ve asit-baz tanısı?",
     {"Yüksek AG Met. Asidoz (AG=30) + Uygun komp.", "Normal AG Met. Asidoz", "Akut Respiratuvar Asidoz", "Metabolik Alkaloz"},
     0, "AG = 136 - (98+8) = 30 (Yüksek!). Winters: 1.5(8)+8 = 20±2 -> pCO2 22 uygun kompanzasyon (örn. DKA)!"},
    {TopicVisual::AbgMeter, "AKG: pH 7.46, pCO2 20, HCO3 14, Na 140, Cl 104, kulak çınlaması! Bu tablo nedir?",
     {"Mikst (Resp. Alkaloz + Yüksek AG Asidoz)", "Saf Respiratuvar Alkaloz", "Normal kan gazı", "Akut Respiratuvar Asidoz"},
     0, "pH alkali ama AG = 140-(104+14) = 22 (>12)! Klasik SALİSİLAT (Aspirin) mikst asit-baz bozukluğu!"},
    {TopicVisual::AbgMeter, "AKG: pH 7.26, pCO2 28, HCO3 13, Na 138, Cl 115! Şiddetli ishal öyküsü var. Tanı?",
     {"Normal AG (Hiperkloremik) Met. Asidoz", "Yüksek AG Metabolik Asidoz", "Metabolik Alkaloz", "Kronik Respiratuvar Asidoz"},
     0, "AG = 138 - (115+13) = 10 (Normal!). İshalde HCO3 kaybı Cl tutulumu ile dengelenir (NAGMA)!"},
    {TopicVisual::AbgMeter, "AKG: pH 7.18, pCO2 70, HCO3 25, solunum 7/dk! Hangi asit-baz bozukluğu?",
     {"Akut Respiratuvar Asidoz (Hipoventilasyon)", "Kronik Respiratuvar Asidoz", "Metabolik Asidoz", "Respiratuvar Alkaloz"},
     0, "pCO2 70'e fırlamış ama HCO3 henüz 25 (böbrek kompanze etmemiş -> AKUT! Opioid/sedatif/yorgunluk ara!)."},
    {TopicVisual::AbgMeter, "AKG: pH 7.31, pCO2 66, HCO3 33! Sigara içen KOAH hastası. Hedef SpO2 ne olmalı?",
     {"Kronik Resp. Asidoz · Hedef SpO2 %88-92!", "Akut Resp. Alkaloz · Hedef %100", "Metabolik Alkaloz", "Normal AKG"},
     0, "HCO3 33'e yükselmiş = Kronik KOAH! Kontrolsüz %100 O2 hiperkapniyi ağırlaştırır -> Hedef SpO2 %88-92!"},
    {TopicVisual::AbgMeter, "AKG: pH 7.52, pCO2 48, HCO3 38, K+ 2.8, Cl 86! 3 gündür şiddetli kusuyor! Tanı & Sıvı?",
     {"Metabolik Alkaloz -> %0.9 SF + KCl!", "Metabolik Asidoz -> NaHCO3", "Respiratuvar Alkaloz", "DKA -> İnsülin"},
     0, "Kusmayla HCl ve K+ kaybedilir -> Klor-duyarlı Metabolik Alkaloz! %0.9 SF + KCl ile düzeltilir!"},
    {TopicVisual::AbgMeter, "Albümin 2.0 g/dL olan sepsis hastasında ölçülen Anyon Açığı 10! Düzeltilmiş AG kaçtır?",
     {"15 (Gizli Yüksek Anyon Açığı var!)", "10 (Tamamen normal)", "5 (Düşük AG)", "25"},
     0, "Albümin normalden (4.0) her 1 g/dL düştüğünde AG'ye +2.5 ekle: 10 + 2.5×(4-2) = 15 (Gizli HAGMA)!"},
    {TopicVisual::AbgMeter, "pH 7.20, HCO3 10 olan metabolik asidozda Winters formülüne göre beklenen pCO2 nedir?",
     {"23 ± 2 mmHg (21-25 mmHg)", "40 ± 2 mmHg", "10 ± 2 mmHg", "55 ± 2 mmHg"},
     0, "Winters: 1.5 × HCO3 + 8 ± 2 = 1.5(10) + 8 = 23 ± 2! pCO2 >25 ise hasta yoruluyor (ek Resp. Asidoz)!"},
    {TopicVisual::BrainCt, "Beyin BT'de temporal kırık altında BİKONVEKS (LENS) parlak kanama, sütürleri GEÇMİYOR!",
     {"Epidural Hematom (A. meningea media!)", "Kronik Subdural Hematom", "Subaraknoid Kanama", "İskemik MCA İnmesi"},
     0, "Epidural hematom arteriyeldir, dura periosta yapışık olduğu için sütür geçmez ve bikonveks lens şeklindedir!"},
    {TopicVisual::BrainCt, "76E düşme sonrası BT'de sol hemisfer boyunca sütürleri geçen KONKAV (HİLAL) şekilli kanama!",
     {"Subdural Hematom (Köprü venler!)", "Epidural Hematom", "Bazal Gangliyon IPH", "Normal yaşlı beyni"},
     0, "Subdural hematom köprü ven yırtığıyla oluşur, sütürleri geçer, falksı geçmez ve hilal (muz) şeklindedir!"},
    {TopicVisual::BrainCt, "Beyin BT'de bazal sisternalar parlak beyaz yıldız (pentagon) şeklinde dolmuş! Tanı?",
     {"Subaraknoid Kanama (SAK — Anevrizma!)", "Epidural Hematom", "Subdural Hematom", "Kronik laküner enfarkt"},
     0, "Bazal sisternalarda yıldız şekilli hiperdensite akut Subaraknoid Kanamanın (SAK) tipik BT görüntüsüdür!"},
    {TopicVisual::BrainCt, "Subakut Subdural Hematom (7-14 gün) neden kontrastsız BT'de kolayca gözden kaçabilir?",
     {"Beyinle İZODENS (aynı gri) olabilir -> Şifte bak!", "Her zaman simsiyah görünür", "Sadece kemik pencerede görülür", "Hiçbir zaman şift yapmaz"},
     0, "Subakut SDH beyin parankimiyle aynı gri tonda olabilir -> Sulkus silinmesi ve orta hat şiftine dikkat et!"},
    {TopicVisual::ChestXrayPnx, "PA Akciğer Grafisinde ince beyaz viseral plevra çizgisi ve dışında akciğer damar izi YOK!",
     {"Pnömotoraks", "Lober Pnömoni", "Akut Akciğer Ödemi", "Plevral Efüzyon"},
     0, "Viseral plevra hattı ve periferinde damar izlerinin tamamen kaybolması Pnömotoraksın kesin işaretidir!"},
    {TopicVisual::ChestXrayPnx, "PA Akciğer Grafisinde sağ kostofrenik sinüs küntleşmiş ve açıklığı yukarı bakan menisküs var!",
     {"Plevral Efüzyon (>200 mL sıvı)", "Pnömotoraks", "KOAH Hiperinflasyonu", "Normal grafi"},
     0, "Kostofrenik sinüs küntleşmesi ve menisküs işareti plevral sıvıyı gösterir (Light kriterleriyle değerlendir!)."},
    {TopicVisual::ChestXrayPnx, "PA Grafide sağ kalp sınırı silinmiş (Siluet İşareti +) ve hava bronkogramlı opasite var! Hangi lob?",
     {"Sağ Orta Lob Pnömonisi!", "Sağ Alt Lob Pnömonisi", "Sol Üst Lob", "Pnömotoraks"},
     0, "Sağ kalp sınırını Sağ Orta Lob, sol kalp sınırını Lingula, diyaframı ise Alt Loblar siler!"},
    {TopicVisual::ChestXrayPnx, "Akciğer grafisinde 11 arka kosta, düzleşmiş diyafram ve dar 'damla kalp' hangi hastalık?",
     {"KOAH / Amfizem (Hiperinflasyon)", "Konjestif Kalp Yetmezliği", "Masif Perikardiyal Efüzyon", "Lober Atelektazi"},
     0, "Hiperinflasyon (>10 arka kosta, düz diyafram, dar kalp) KOAH'ın klasik radyolojik bulgusudur!"},
    {TopicVisual::AbdomenXray, "Ayakta PA Akciğer / Batın Grafisinde sağ diyafram altında ince hilal şeklinde siyah hava var!",
     {"Pnömoperitoneum (İçi Boş Organ Perforasyonu!)", "Basit mide gazı", "Böbrek taşı", "Konstipasyon"},
     0, "Diyafram altı serbest hava (Pnömoperitoneum) = Ülser/bağırsak perforasyonu -> Acil Cerrahi!"},
    {TopicVisual::AbdomenXray, "ADBG'de santral yerleşimli, >3 cm, çapı boydan boya geçen sık pililer ve çoklu hava-sıvı seviyesi!",
     {"İnce Bağırsak Obstrüksiyonu (İBO)", "Sigmoid Volvulus", "Normal gaz dağılımı", "Üreter taşı"},
     0, "Santral yerleşim + Valvula Konniventes (boydan boya çizgiler) + >3 cm = İnce Bağırsak Tıkanıklığı!"},
    {TopicVisual::AbdomenXray, "Yaşlı hastada ADBG'de pelvisten sağ üst kadrana uzanan dev 'Kahve Çekirdeği' işareti!",
     {"Sigmoid Volvulus!", "Apandisit", "Safra taşı ileusu", "Renal kolik"},
     0, "Sigmoid volvulus dev U şeklinde 'kahve çekirdeği' verir -> Nekroz yoksa acil endoskopik detorsiyon!"},
    {TopicVisual::EfastPocus, "Supin yatan künt batın travmalı hastada eFAST'ta serbest kanın İLK biriktiği en duyarlı pencere?",
     {"Sağ Üst Kadran — Morison Poşu (Hepatorenal)", "Sadece sağ akciğer apeksi", "Boyun karotis bölgesi", "Diz eklemi"},
     0, "Morison poşu (karaciğer–sağ böbrek arası) supin hastada en çukur noktadır ve en erken sıvı burada görülür!"},
    {TopicVisual::EfastPocus, "Yatakbaşı Akciğer USG'sinde plevral kayma (lung sliding) YOK ve M-modda 'Barkod' işareti var!",
     {"Pnömotoraks!", "Normal akciğer (Deniz Kıyısı)", "Akut akciğer ödemi (B çizgileri)", "Kardiyak tamponad"},
     0, "Normalde M-mod 'Deniz Kıyısı' (Seashore) verir; kayma yoksa 'Barkod / Stratosfer' = Pnömotoraks!"},
    {TopicVisual::MskOrtho, "El bileği üstüne düşmede enfiye çukuru hassas ama ilk X-Ray normal! Doğru yönetim?",
     {"Skafoid kırığı say -> Başparmak ateli + 10g kontrol!", "Kırık yok deyip tamamen serbest bırak", "Sadece sıcak kompres", "Acil açık ameliyat"},
     0, "Skafoid kırıklarının %15-20'si ilk grafide gizlidir; atlanırsa avasküler nekroz gelişir -> mutlaka atelle!"},
    {TopicVisual::MskOrtho, "Dirsek travması lateral grafisinde 'Posterior Fat Pad' (arka yağ yastıkçığı) işareti ne gösterir?",
     {"Eklem içi gizli kırık (Radius başı / Suprakond.)", "Tamamen normal anatomik yapı", "Omuz çıkığı", "Karpal tünel sendromu"},
     0, "Arka yağ yastıkçığının görünmesi eklem içi hemartroz ve gizli kırık işaretidir (atelle + ortopedi)!"},
    {TopicVisual::AbgMeter, "Soba dumanı maruziyeti, baş ağrısı, SpO2 parmakta %99! Tanıyı kesinleştiren test hangisidir?",
     {"Kan gazında Co-Oksimetre ile COHb düzeyi!", "Yalnızca standart parmak SpO2", "Tam idrar tetkiki", "Düz batın grafisi"},
     0, "Standart puls oksimetre COHb ile O2Hb'yi ayıramaz ve %99 gösterir -> Co-oksimetrede COHb bak + %100 O2!"},
    {TopicVisual::MriSeqs, "Akut iskemik inmeyi dakikalar içinde parlak beyaz (ve ADC'de koyu siyah) gösteren MR sekansı?",
     {"DWI (Difüzyon Ağırlıklı MR) + ADC!", "Yalnızca T1 ağırlıklı MR", "Sadece Direkt Kafa Grafisi", "Kontrastsız T1 (BOS siyah)"},
     0, "Sitotoksik ödem su difüzyonunu kısıtlar -> DWI parlak beyaz + ADC koyu siyah = Akut İskemik İnme!"},
    {TopicVisual::MriSeqs, "Beyin MR'da BOS'un KOYU SİYAH ama periventriküler MS plakları ve ödemin PARLAK göründüğü sekans?",
     {"FLAIR (Fluid-Attenuated T2)", "Standart T1", "Standart T2 (BOS parlak)", "Kemik Pencere BT"},
     0, "FLAIR serbest BOS sinyalini bastırıp karartır; böylece ventrikül komşuluğundaki ödem ve MS plakları parlar!"},
    {TopicVisual::LabPanel, "Sadece Anti-HBs (+) olup HBsAg (-) ve Anti-HBc IgG/IgM (-) olan bir sağlık çalışanının HBV durumu?",
     {"Hepatit B Aşılı ve Bağışık!", "Akut Hepatit B pencere dönemi", "Kronik Hepatit B taşıyıcısı", "Enfeksiyonu doğal geçirmiş"},
     0, "Yalnız Anti-HBs(+) = Aşılı! Doğal geçirip bağışık olanlarda hem Anti-HBs(+) hem Anti-HBc IgG(+) olur!"},
    {TopicVisual::NephronMap, "ABY hastasında BUN/Kr = 28, FENa = %0.4 ve TİT'te yalnız hiyalen silendir var! ABY tipi?",
     {"Prerenal ABY (Sıvı/Perfüzyon düzelt!)", "İntrinsik Akut Tübüler Nekroz (ATN)", "Postrenal Obstrüksiyon", "Glomerülonefrit"},
     0, "BUN/Kr >20 ve FENa <%1 böbreğin tübüllerinin sağlam olduğunu ve su/Na tuttuğunu gösterir = Prerenal!"},
    {TopicVisual::LabPanel, "LP BOS: PMN 1800/mm^3, Glukoz 24 mg/dL (serum 110), Protein 210 mg/dL! En olası tanı?",
     {"Akut Bakteriyel Menenjit!", "Viral (Aseptik) Menenjit", "Guillain-Barre Sendromu", "Normal BOS"},
     0, "PMN baskınlığı + belirgin düşük glukoz (<40) + çok yüksek protein = Akut Bakteriyel Menenjit!"},
    {TopicVisual::LabPanel, "Asit sıvısı: Serum Alb 3.4, Asit Alb 1.9 (SAAG=1.5), PMN 420/mm^3! Tanı ve ilk tedavi?",
     {"Portal HT + SBP -> IV Seftriakson + Albümin!", "Malign asit (SAAG <1.1)", "Normal siroz asidi (tedavi yok)", "Sadece oral Furosemid"},
     0, "SAAG ≥1.1 = Portal HT; PMN ≥250 = Spontan Bakteriyel Peritonit (SBP) -> IV Seftriakson + IV Albümin!"},
    {TopicVisual::LabPanel, "64E bel ağrısı/halsizlik, Total Ca 7.4 mg/dL, Albümin 2.0 g/dL! Düzeltilmiş Kalsiyum kaçtır?",
     {"9.0 mg/dL (Gerçek Kalsiyum NORMAL!)", "7.4 mg/dL (Acil IV Ca ver!)", "5.8 mg/dL", "11.4 mg/dL (Hiperkalsemi)"},
     0, "Düzeltilmiş Ca = 7.4 + 0.8 × (4.0 - 2.0) = 7.4 + 1.6 = 9.0 mg/dL -> Hipoalbüminemiye bağlı yalancı düşüklük!"},
    {TopicVisual::VaccineScreen, "Mamografi raporunda BI-RADS 4 ve BI-RADS 3 kategorileri sırasıyla hangi klinik yönetimi gerektirir?",
     {"BI-RADS 4: Biyopsi · BI-RADS 3: 6 Ay Takip", "İkisinde de 2 yıl rutin tarama", "BI-RADS 3: Acil mastektomi", "BI-RADS 4: Ek tetkik gerekmez"},
     0, "BI-RADS 1-2 rutin, BI-RADS 3 muhtemelen benign (6 ay kontrol), BI-RADS 4-5 şüpheli/malign -> BİYOPSİ!"}
}};

struct QuizSession {
    QuizMode  mode            = QuizMode::RedFlag;
    bool      active          = false;
    bool      finished        = false;
    bool      answered        = false;
    int       picked_slot     = -1;

    int       question_num    = 0;
    int       total_questions = 10;
    uint32_t  score           = 0;
    uint32_t  correct_count   = 0;
    uint32_t  combo           = 0;
    uint32_t  rng_state       = 0xAC113D55u;
    uint32_t  session_nonce   = 1;

    std::vector<uint16_t> deck;
    size_t                deck_pos     = 0;
    int                   cur_bank_idx = 0;
    int                   correct_slot = 0;
    std::array<int, 4>    opt_map      = {0, 1, 2, 3};

    uint32_t next_rand() noexcept {
        uint32_t x = rng_state ? rng_state : 0x12345678u;
        x ^= x << 13; x ^= x >> 17; x ^= x << 5;
        rng_state = x;
        return x;
    }

    size_t bank_size() const noexcept {
        switch (mode) {
            case QuizMode::OralExam: return kOralExamBankSize;
            case QuizMode::DrugExam: return kDrugExamBankSize;
            case QuizMode::AbgRad:   return kAbgRadBankSize;
            case QuizMode::RedFlag:
            default:                 return kRedFlagBankSize;
        }
    }

    const QuizItem& current_item() const noexcept {
        size_t idx = static_cast<size_t>(cur_bank_idx) % bank_size();
        switch (mode) {
            case QuizMode::OralExam: return kOralExamBank[idx];
            case QuizMode::DrugExam: return kDrugExamBank[idx];
            case QuizMode::AbgRad:   return kAbgRadBank[idx];
            case QuizMode::RedFlag:
            default:                 return kRedFlagBank[idx];
        }
    }

    void refill_deck() {
        deck.clear();
        deck_pos = 0;
        size_t n = bank_size();
        for (size_t i = 0; i < n; ++i) deck.push_back(static_cast<uint16_t>(i));
        for (size_t i = n - 1; i > 0; --i) {
            size_t j = static_cast<size_t>(next_rand() % static_cast<uint32_t>(i + 1));
            std::swap(deck[i], deck[j]);
        }
    }

    void generate_next() {
        if (deck_pos >= deck.size()) refill_deck();
        cur_bank_idx = static_cast<int>(deck[deck_pos++]);
        const QuizItem& it = current_item();
        opt_map = {0, 1, 2, 3};
        for (int i = 3; i > 0; --i) {
            int j = static_cast<int>(next_rand() % static_cast<uint32_t>(i + 1));
            std::swap(opt_map[static_cast<size_t>(i)], opt_map[static_cast<size_t>(j)]);
        }
        for (int i = 0; i < 4; ++i) {
            if (opt_map[static_cast<size_t>(i)] == static_cast<int>(it.correct_idx)) correct_slot = i;
        }
        answered    = false;
        picked_slot = -1;
        ++question_num;
    }

    void start(QuizMode m, uint32_t seed) {
        mode            = m;
        active          = true;
        finished        = false;
        answered        = false;
        picked_slot     = -1;
        question_num    = 0;
        total_questions = 10;
        score           = 0;
        correct_count   = 0;
        combo           = 0;
        ++session_nonce;
        rng_state       = (seed ^ (session_nonce * 2246822519u) ^ 0x9E3779B9u);
        if (rng_state == 0) rng_state = 0xAC113D55u;
        refill_deck();
        generate_next();
    }

    bool submit(int slot, UserStats& stats) {
        if (!active || finished || answered || slot < 0 || slot > 3) return false;
        answered    = true;
        picked_slot = slot;
        bool ok     = (slot == correct_slot);
        stats.record_answer(ok);
        if (ok) {
            ++correct_count;
            ++combo;
            score += 100u + (combo > 1 ? (combo - 1u) * 25u : 0u);
        } else {
            combo = 0;
        }
        return ok;
    }

    void advance() {
        if (!active || finished) return;
        if (question_num >= total_questions) { finished = true; return; }
        generate_next();
    }
};

// ==============================================================================
// UNIFIED TURKISH CASE-FOLDING GLOBAL SEARCH (44 Acil + 28 Muayene + 74 İlaç/Rp)
// ==============================================================================
enum class SearchKind : uint8_t {
    Clinic = 0,
    Skill  = 1,
    Drug   = 2
};

struct SearchHit {
    SearchKind  kind  = SearchKind::Clinic;
    size_t      index = 0;
    const char* title = "";
    const char* sub   = "";
};

namespace search {

inline std::string fold_tr(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c < 0x80) {
            out.push_back(c == 'I' ? 'i' : static_cast<char>(std::tolower(c)));
        } else if (i + 1 < s.size()) {
            unsigned char n = static_cast<unsigned char>(s[i + 1]);
            if (c == 0xC4 && (n == 0xB0 || n == 0xB1)) { out.push_back('i'); ++i; }
            else if (c == 0xC3 && (n == 0x87 || n == 0xA7)) { out += "\xC3\xA7"; ++i; }
            else if (c == 0xC4 && (n == 0x9E || n == 0x9F)) { out += "\xC4\x9F"; ++i; }
            else if (c == 0xC3 && (n == 0x96 || n == 0xB6)) { out += "\xC3\xB6"; ++i; }
            else if (c == 0xC5 && (n == 0x9E || n == 0x9F)) { out += "\xC5\x9F"; ++i; }
            else if (c == 0xC3 && (n == 0x9C || n == 0xBC)) { out += "\xC3\xBC"; ++i; }
            else { out.push_back(static_cast<char>(c)); }
        } else {
            out.push_back(static_cast<char>(c));
        }
    }
    return out;
}

inline std::vector<SearchHit> query_all(const std::string& raw_query) {
    std::vector<SearchHit> hits;
    std::string needle = fold_tr(raw_query);
    while (!needle.empty() && needle.front() == ' ') needle.erase(0, 1);
    while (!needle.empty() && needle.back() == ' ') needle.pop_back();
    if (needle.empty()) return hits;

    for (size_t i = 0; i < kClinicTopicCount; ++i) {
        const auto& a = kClinicTopics[i];
        bool ok = (fold_tr(a.title).find(needle) != std::string::npos ||
                   fold_tr(a.subtitle).find(needle) != std::string::npos ||
                   fold_tr(a.cant_miss).find(needle) != std::string::npos ||
                   fold_tr(a.badge).find(needle) != std::string::npos);
        for (int p = 0; !ok && p < static_cast<int>(a.point_count); ++p) {
            if (fold_tr(a.points[p]).find(needle) != std::string::npos) ok = true;
        }
        if (ok) hits.push_back(SearchHit{SearchKind::Clinic, i, a.title, a.subtitle});
    }
    for (size_t i = 0; i < kFormularySize; ++i) {
        const auto& d = kFormulary[i];
        if (fold_tr(d.name).find(needle) != std::string::npos ||
            fold_tr(d.cls).find(needle) != std::string::npos ||
            fold_tr(d.indication).find(needle) != std::string::npos ||
            fold_tr(d.warning).find(needle) != std::string::npos) {
            hits.push_back(SearchHit{SearchKind::Drug, i, d.name, d.dose});
        }
    }
    for (size_t i = 0; i < kSkillTopicCount; ++i) {
        const auto& e = kSkillTopics[i];
        bool ok = (fold_tr(e.title).find(needle) != std::string::npos ||
                   fold_tr(e.subtitle).find(needle) != std::string::npos ||
                   fold_tr(e.pearl).find(needle) != std::string::npos ||
                   fold_tr(e.badge).find(needle) != std::string::npos);
        for (int p = 0; !ok && p < static_cast<int>(e.point_count); ++p) {
            if (fold_tr(e.points[p]).find(needle) != std::string::npos) ok = true;
        }
        if (ok) hits.push_back(SearchHit{SearchKind::Skill, i, e.title, e.subtitle});
    }
    if (hits.size() > 40) hits.resize(40);
    return hits;
}

} // namespace search
} // namespace acil3ds
