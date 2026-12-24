#pragma once

#include "acil_models.hpp"

#include <array>
#include <cstddef>

namespace acil3ds {

struct SkillTopic {
    uint16_t    id;
    SkillGroup  group;
    const char* badge;
    const char* title;
    const char* subtitle;
    const char* pearl;
    TopicVisual visual;
    uint8_t     point_count;
    const char* points[6];
};

inline constexpr size_t kSkillTopicCount = 56;

inline constexpr std::array<SkillTopic, kSkillTopicCount> kSkillTopics = {{
    {
        101, SkillGroup::Exam, "ANAMNEZ", "Kapsamlı Anamnez & OPQRST-SAMPLE",
        "Bates Görüşme Sanatı · Aktif Dinleme · ICE",
        "İyi alınan öykü doğru tanının %70-80'ini tek başına kurar!",
        TopicVisual::CognitiveBias, 6,
        {
            "Huni Yöntemi: Açık uçlu soruyla başla ('Sizi bugün ne getirdi?'), ilk 60 saniye hastayı bölmeden dinle, sonra kapalı sorularla daralt!",
            "Ağrı Analizi (OPQRST): Onset (Ani vs. yavaş), Provokasyon/Palyasyon, Quality (Baskı/yırtıcı/kolik), Radiation (Yayılım), Severity (0-10), Timing.",
            "Acil Hızlı Öykü (SAMPLE): Semptomlar, Alerjiler, Medikasyonlar (antikoagülan/beta-bloker!), Past (geçmiş/gebelik), Last meal, Events.",
            "ICE (Bates): Hastanın kendi Fikri (Ideas), Endişesi (Concerns) ve Beklentisini (Expectations) öğrenmek uyumu ve güveni artırır.",
            "Sistem Sorgulaması (ROS): Şikayetin dışındaki kritik genel bulguları (ateş, kilo kaybı, gece terlemesi, dispne, senkop, kanama) mutlaka tara.",
            "Kural: Hastanın kendisi konuşamıyorsa aile, 112 ekibi, ilaç kutuları ve eski epikrizleri ikincil kaynak olarak hızla tara!"
        }
    },
    {
        102, SkillGroup::Exam, "VİTAL", "Vital Bulgular, Şok İndeksi & Ortostaz",
        "6 Vital: TA · Nabız · Solunum · Ateş · SpO2 · Glukoz",
        "ŞOK İNDEKSİ (HR / SBP) >0.9 = Gizli Hemorajik/Septik Şok Alarmı!",
        TopicVisual::ShockVital, 6,
        {
            "Normal Erişkin Sınırları: TA <120/80, Nabız 60-100/dk, Solunum 12-20/dk, Ateş 36.5-37.5°C, SpO2 ≥%95 (KOAH'ta %88-92).",
            "Şok İndeksi (SI = Nabız / Sistolik TA): Normal 0.5-0.7! TA henüz düşmeden (kompanze şok!) SI >0.9 olması gizli kanama/sepsisi haber verir!",
            "Ortostatik Hipotansiyon: Yatar pozisyondan ayağa kalkınca 1-3 dk içinde SBP ≥20 mmHg veya DBP ≥10 mmHg düşüş (veya HR ≥20-30↑) -> Hipovolemi/Otonom!",
            "İki Kol TA Farkı (>20 mmHg): Aort diseksiyonu, subklaviyan stenoz veya aort koarktasyonu (kol-bacak farkı!).",
            "Solunum Sayısı (En Çok Atlanan Vital!): SS >22 sepsis/asidoz/PE'nin, SS >30 ciddi solunum yetmezliğinin en erken objektif habercisidir!",
            "Kapiller Geri Dolum (CRT): Tırnak/sternuma 5 sn basıp bırakınca >2-3 saniyede pembeleşmesi periferik hipoperfüzyonu gösterir."
        }
    },
    {
        103, SkillGroup::Exam, "BİLİNÇ", "Bilinç Düzeyi (AVPU / GKS) & Postürler",
        "GKS (3-15) · Dekortike vs. Deserebre · Mental Durum",
        "GKS = Göz (1-4) + Sözel (1-5) + Motor (1-6) -> En İyi Yanıtı Puanla!",
        TopicVisual::NeuroExam, 6,
        {
            "Hızlı Tarama (AVPU): Alert (Uyanık) · Verbal (Sese yanıt) · Pain (Ağrıya yanıt) · Unresponsive (Yanıtsız — GKS ~3).",
            "GKS Göz (E1-4): 4 Spontan · 3 Sese · 2 Ağrıya · 1 Yok. Sözel (V1-5): 5 Oryante · 4 Konfüze · 3 Uygunsuz kelime · 2 Anlamsız ses · 1 Yok.",
            "GKS Motor (M1-6 — En Değerli!): 6 Emirle · 5 Ağrıyı lokalize · 4 Çekme · 3 Anormal fleksiyon (Dekortike) · 2 Ekstansiyon (Deserebre) · 1 Yok.",
            "Dekortike (Kollar göğse fleksiyon — korteks/talamus üstü hasar) vs. Deserebre (Kollar/bacaklar ekstansiyon — beyin sapı/mezensefalon -> daha ağır!).",
            "Deliryum vs. Demans: Deliryum AKUT başlar, gün içinde dalgalanır, dikkat bozuktur ve acil organik nedenlidir! Demans yavaş/kroniktir.",
            "Oryantasyon: Kişi, Yer, Zaman (en erken bozulan!) ve Durum bilincini her nörolojik hastada kaydet."
        }
    },
    {
        104, SkillGroup::Exam, "DERİ", "Deri, Siyanoz, Sarılık & Gode Ödem",
        "Bates İnspeksiyon · Santral vs. Periferik · Petesi/Purpura",
        "BASMAKLA SOLMAYAN PETEŞİ/PURPURA + ATEŞ = Meningokoksemi / DİK Alarmı!",
        TopicVisual::ShockVital, 6,
        {
            "Santral Siyanoz (Dil/dudak mukozası mor — PaO2 düşük, kalp/akciğer şantı!) vs. Periferik Siyanoz (Yalnızca el/ayak uçları soğuk-mor — vazokonstriksiyon/şok).",
            "Gode Bırakan Ödem (Bates): Ayak sırtı, medial malleol ve tibia önüne 5 sn bastır -> 1+ (2 mm) .. 4+ (8 mm, >2 dk çukur). Bilateral = KKY/Siroz/Nefrotik; Tek taraflı = DVT/Selülit!",
            "Sarılık (İkter): Total bilirubin >2.5-3 mg/dL olunca önce SKLERADA ve dil altında fark edilir (karotenemide sklera beyazdır!).",
            "Döküntüler: Basmakla solan (eritem/ürtiker) vs. SOLMAYAN (peteşi <2 mm, purpura >3 mm -> Trombositopeni, Vaskülit, Meningokoksemi!).",
            "Çomak Parmak (Clubbing): Schamroth penceresinin kaybı -> Akciğer ca, bronşektazi, İPF, siyanotik kalp, endokardit, İBH, siroz.",
            "Turgor & Nem: Soğuk-nemli cilt = Şok/Hipoglisemi/MI; Sıcak-kuru-kızarık cilt = Antikolinerjik/Sıcak çarpması!"
        }
    },
    {
        105, SkillGroup::Exam, "KBB/BOY", "Baş-Boyun, Kulak, Boğaz & Tiroid Muayenesi",
        "Otoskopi · Tonsil/Peritonsiller Apse · Lenfadenopati",
        "TEK TARAFLI ŞİŞ TONSİL + UVULA SAPMASI + TRİSMUS = Peritonsiller Apse!",
        TopicVisual::PupilToxidrome, 6,
        {
            "Otoskopi: Erişkinde kulak kepçesini YUKARI-ARKAYA (çocukta aşağı-arkaya) çek! Normal zar sedef grisi + ışık üçgeni; AOM'de bombe, hiperemik, hareketsiz!",
            "Ağız & Boğaz: Eksüdalı tonsillit (Centor!), uvula deviasyonu + sıcak patates sesi + trismus = Peritonsiller apse; ağız tabanı sert şişlik = Ludwig anjini (hava yolu acili!).",
            "Servikal Lenfadenopati: Ağrılı, yumuşak, hareketli = Enfeksiyon; Ağrısız, taş sert, fikse = Malignite! Sol supraklaviküler (Virchow) = Mide/Batın ca!",
            "Tiroid Muayenesi: Yutkunmakla yukarı hareket eder (kist/lenf nodu etmez). Ekzoftalmi + tremor + taşikardi = Hipertiroidi (Graves / Tiroid Fırtınası!).",
            "Trakea & JVP: Trakea orta hatta olmalı (Tansiyon Pnx karşıya iter, atelektazi kendine çeker!). Baş 30-45°'de JVP >8 cmH2O (sternal açıdan >3-4 cm) = Yüksek sağ basınç!",
            "Sinüsler: Frontal ve maksiller sinüs perküsyon hassasiyeti + pürülan geniz akıntısı + öne eğilince artan yüz ağrısı = Akut Sinüzit."
        }
    },
    {
        106, SkillGroup::Exam, "GÖZ", "Göz Muayenesi, Pupil Refleksi & Göz Dibi",
        "Direkt/Konsensüel · RAPD · Kırmızı Göz Ayırıcı Tanısı",
        "KIRMIZI GÖZDE ALARM: Ağrı + Görme Kaybı + Fotofobi + Fiks Pupil = Acil Göz!",
        TopicVisual::PupilToxidrome, 6,
        {
            "Pupil Refleksi (CN II Afferent -> CN III Efferent): Işık tutulan göz (direkt) ve diğer göz (konsensüel) eşit daralır (Normal 2-4 mm).",
            "RAPD (Marcus Gunn Pupili): Sallanan fener testinde hasta göze ışık gelince iki pupil de GENİŞLER -> Optik sinir (CN II) veya ağır retina hasarı!",
            "Horner Sendromu (Sempatik kayıp): Pitozis + Miyozis + Anhidroz -> Akciğer apeks tümörü (Pancoast) veya Karotis Diseksiyonu dışla!",
            "Kırmızı Göz Ayrımı: Konjonktivit (akıntı, görme/pupil normal) vs. Akut Glokom (sert göz, orta-dilate fiks pupil, hale) vs. Üveit/Keratit (fotofobi, siliyer kızarıklık, kornea boyanması!).",
            "Ani Ağrısız Tek Taraflı Görme Kaybı: Santral Retinal Arter Tıkanıklığı (göz dibinde 'kiraz kırmızısı leke'!), Retina Dekolmanı, Vitreus Hemorajisi.",
            "Göz Dibi (Oftalmoskopi): Optik disk sınırları silik ve kabarık = PAPİLÖDEM (KİBAS alarmı -> BT çekmeden LP YAPMA!)."
        }
    },
    {
        107, SkillGroup::Exam, "SOLUNUM", "Solunum Sistemi Muayenesi & Akciğer Sesleri",
        "İnspeksiyon · Palpasyon · Perküsyon · Oskültasyon",
        "MATİTE + FREMİTUS↑ = Konsolidasyon · MATİTE + FREMİTUS↓ = Efüzyon!",
        TopicVisual::LungAuscult, 6,
        {
            "4 Klasik Basamak: 1) İnspeksiyon (simetri, çekilme, fıçı göğüs), 2) Palpasyon (trakea, ekspansiyon, taktil fremitus), 3) Perküsyon, 4) Oskültasyon (simetrik 8 odak!).",
            "Perküsyon & Fremitus Matrisi: Pnömoni/Konsolidasyon (Matite + Fremitus↑ + Bronşiyal ses) · Efüzyon (Matite + Fremitus↓ + Ses↓) · Pnömotoraks (Hipersonorite + Fremitus↓ + Ses↓)!",
            "Normal Veziküler Ses: Yumuşak, düşük perdeli, inspiryum ekspiryumdan uzun (I > E). Trakea üstünde sert bronşiyal ses normaldir.",
            "İnce Ral (Krepitan — Velcro): Geç inspiryumda küçük alveollerin açılması -> KKY / Akciğer ödemi ve interstisyel fibrozis!",
            "Kaba Ral / Ronkus: Büyük hava yollarındaki sekresyon (öksürükle değişebilir) -> Pnömoni, kronik bronşit, bronşektazi.",
            "Wheezing (Ekspiratuar müzikal ıslık = Astım/KOAH) vs. Stridor (İnspiratuar sert yüksek ses = Üst hava yolu tıkanıklığı/Krup/Anafilaksi — ACİL!)."
        }
    },
    {
        108, SkillGroup::Exam, "KARDİYO", "Kardiyovasküler Muayene & Periferik Nabızlar",
        "Apeks Vurusu · 4 Odak · S1-S4 · Arteriyel Nabızlar",
        "4 ODAK: Aort (Sağ 2) · Pulmoner (Sol 2) · Triküspit (Sol 4-5) · Mitral (Apeks)!",
        TopicVisual::ShockVital, 6,
        {
            "Apeks Vurusu (PMI): Normalde Sol 5. İKA midklaviküler hatta ~2 cm çapında. Sola-aşağı kaymışsa = LV dilatasyonu/KKY; güçlü-süreğen (heave) = LVH!",
            "Oskültasyon Tekniği: Diyafram (sıkı bas) -> S1, S2, yüksek frekanslı üfürümler (AD, AY, MY); Çan (hafif dokun) -> S3, S4, Mitral darlık rulmanı!",
            "S3 (Erken diyastol — volüm yükü/HFrEF) vs. S4 (Geç diyastol — sert LV/HT/AD/HKMP, AF'de duyulmaz!).",
            "Dinamik Manevralar: Carvallo (İnspiryum -> Sağ üfürümler [TY] artar) · Valsalva (Önyük↓ -> YALNIZ HKMP ve MVP artar!) · Handgrip (Ardyük↑ -> MY/AY artar).",
            "Periferik Nabız Palpasyonu (0-4+): Karotis (asla ikisini birden sıkma!), Brakiyal, Radiyal, Femoral, Popliteal, Dorsalis Pedis, Tibialis Posterior.",
            "Klasik Nabızlar: Parvus et tardus (AD) · Sıçrayıcı/Corrigan (AY) · Pulsus Alternans (ağır KKY) · Pulsus Paradoksus (Tamponad/Ağır Astım)."
        }
    },
    {
        109, SkillGroup::Exam, "KARIN 9", "9 Kadran Batın & Akut Batın İşaretleri",
        "Sıra: İnspeksiyon -> OSKÜLTASYON -> Perküsyon -> Palpasyon!",
        "ALTIN KURAL: Batında Oskültasyonu Palpasyondan ÖNCE Yap; En Ağrılı Yeri EN SON Muayene Et!",
        TopicVisual::Abdomen9Quad, 6,
        {
            "Neden Önce Oskültasyon? Palpasyon bağırsak hareketlerini yapay olarak artırır/değiştirir! Normal ses 5-34/dk; mekanik ileusta metalik tınlama↑; paralitik ileus/peritonitte SESSİZ!",
            "Periton İritasyonu: İstemli defans (hasta kasar) vs. İstemsiz rijidite (tahta karın — perforasyon!), Rebound (elini hızla çekince keskin ağrı) ve Öksürük testi!",
            "Murphy İşareti (Akut Kolesistit): Sağ kostal kenar altına bastırıp derin nefes aldır -> Ağrı ile nefesin aniden KESİLMESİ!",
            "Apandisit İşaretleri: McBurney hassasiyeti (umbilikus–SIAS dış 1/3), Rovsing (sol alta basınca sağ altta ağrı), Psoas (sağ kalça ekstansiyon), Obturator (iç rotasyon)!",
            "Asit Muayenesi: Açıklığı yukarı bakan matite, yer değiştiren matite (shifting dullness) ve sıvı dalgası (fluid wave).",
            "Karaciğer & Dalak: Normal KC dikey yüksekliği 6-12 cm (midklaviküler); Dalak ancak 2-3 kat büyüyünce sol kostal kenardan ele gelir (Traube kapalı!)."
        }
    },
    {
        110, SkillGroup::Exam, "ÜRO/REK", "Ürolojik, CVA & Rektal Tuşe Muayenesi",
        "Renal Kolik · Piyelonefrit · Testis Torsiyonu · GİS Kanama",
        "ANİ TEK TARAFLI SKROTAL AĞRI + KREMASTER KAYBI = TESTİS TORSİYONU (6 Saat)!",
        TopicVisual::Abdomen9Quad, 6,
        {
            "Kostovertebral Açı (CVA) Hassasiyeti: Böbrek lojuna yumruk ulnasıyla nazik perküsyon -> Piyelonefrit (ateş + dizüri) veya obstrüktif nefrolitiazis!",
            "Glob Vezikale: Suprapubik ağrılı dolgunluk ve perküsyonda matite -> İdrar retansiyonu (BPH, antikolinerjik, kauda ekina!) -> Mesane USG + Foley!",
            "Testis Torsiyonu vs. Epididimit: Torsiyon ani başlar, yüksek yatay testis, KREMASTER REFLEKSİ KAYIP, Prehn(-) -> İlk 6 saatte Acil Cerrahi! Epididimitte yavaş, ateş, Prehn(+)!",
            "Rektal Tuşe Endikasyonları: GİS kanama (melena/hematokezya), kauda ekina şüphesi (anal sfinkter tonusu + eyer anestezisi!), prostatit/BPH, fekal impaksiyon.",
            "Rektal Tuşede Dikkat: Akut bakteriyel prostatitte prostatı SERT MASAJ YAPMA (bakteriyemi/sepsis yapar!); nötropenik hastada rutin tuşeden kaçın!",
            "Fournier Gangreni: Diyabetikte perinede orantısız şiddetli ağrı, hızla yayılan eritem, krepitasyon -> Acil Geniş Antibiyotik + Cerrahi Debridman!"
        }
    },
    {
        111, SkillGroup::Exam, "MEME", "Meme, Aksilla & Lenfatik Muayene",
        "Bates 4 Kadran + Kuyruk · Kırmızı Bayraklar",
        "Sert, düzensiz, ağrısız kitle + cilt çekintisi (portakal kabuğu) = Malignite!",
        TopicVisual::LungAuscult, 5,
        {
            "İnspeksiyon: Hasta otururken kollar yanda, yukarıda ve bele bastırırken asimetri, cilt çekintisi (dimpling), portakal kabuğu (peau d'orange) ve meme başı retraksiyonu kontrol et!",
            "Palpasyon: Sırtüstü yatarken 2-3-4. parmak yastıklarıyla dikey şeritler halinde tüm 4 kadranı ve aksiller kuyruğu (Spence — en sık tümör yeri!) 3 derinlikte tara.",
            "Benign vs. Malign Kitle: Fibroadenom (genç, yuvarlak, lastik, çok hareketli) · Kist (fluktuan, siklusla değişir) · Kanser (sert, düzensiz, ağrısız, fikse!).",
            "Meme Başı Akıntısı: Tek taraflı, spontan, kanlı/seröz akıntı -> İntraduktal papillom veya duktal karsinom araştır!",
            "Aksiller Lenf Nodları: Hastanın kolunu kendi kolunla destekleyip pektoral kasları gevşeterek santral, apikal, pektoral ve subskapular grupları palpe et."
        }
    },
    {
        112, SkillGroup::Exam, "DAMAR", "Periferik Damar Muayenesi (Arter vs. Ven)",
        "6P Akut İskemi · ABI · DVT · Arteriyel vs. Venöz Ülser",
        "ARTERİYEL ÜLSER: Parmak ucu/zımba deliğinde, çok ağrılı! VENÖZ: Medial malleol!",
        TopicVisual::MskOrtho, 6,
        {
            "Arteriyel Yetmezlik (PAH): Kladikasyo, kıllarda dökülme, parlak ince cilt, kalın tırnak, soğuk ayak, zayıf/yok nabız, bacağı kaldırınca solukluk -> sarkıtınca morarma (Buerger)!",
            "ABI Ölçümü: Ayak bileği SBP (DP veya TP) / Yüksek kol SBP. Normal 0.9-1.3 · <0.9 PAH · <0.4 kritik iskemi · >1.3 kalsifik damar (diyabet!).",
            "Akut Arteriyel Oklüzyon (6P): Pain, Pallor, Pulselessness, Paresthesia, Paralysis, Poikilothermia -> İlk 6 saatte IV Heparin + Acil KVC!",
            "Venöz Yetmezlik: Akşamları artan bacak ödemi, medial malleol çevresinde kahverengi hemosiderin pigmentasyonu ve düzensiz yüzeyel venöz ülser.",
            "DVT Bulguları: Tek taraflı >3 cm baldır çap farkı, sıcaklık, derin ven hassasiyeti, gode ödem (Homans güvenilir değildir -> Wells DVT + Doppler USG!).",
            "Lenfödem: Başlangıçta yumuşak, kronikte sert gode bırakmayan ödem; ayak sırtında şişlik ve Stemmer işareti (+) (2. parmak cildi çimdiklenemez!)."
        }
    },
    {
        113, SkillGroup::Exam, "PED/GEBE", "Çocuk, Yenidoğan & Gebe Muayene Esasları",
        "Bates Pediatri · Fontanel · Pediatrik Üçgen (PAT)",
        "ÇOCUKTA: En az rahatsız edici (gözlem/oskültasyon) ÖNCE, boğaz/kulak EN SON!",
        TopicVisual::AbcdeFlow, 6,
        {
            "Pediatrik Değerlendirme Üçgeni (PAT — 30 Sn Dokunmadan!): 1) Görünüm (tonus, göz teması, ağlama), 2) Solunum İşi (çekilme, burun kanadı), 3) Dolaşım (solukluk/mottling)!",
            "Muayene Sırası (Bates): Çocuğu annenin kucağında sakinleştir; önce kalp/akciğer dinle ve batını palpe et; en son kulak, ağız/boğaz ve refleksleri bak!",
            "Fontaneller: Arka fontanel 2-3 ayda, Ön fontanel 9-18 ayda kapanır. Çökük = Dehidratasyon; Bombe/gergin = Menenjit / KİBAS / Hidrosefali!",
            "Çocukta Kritik Fark: Hipotansiyon ÇOK GEÇ bulgudur (çocuklar son ana kadar taşikardiyle kompanze eder, sonra aniden kollabe olurlar -> Kapiller dolum & nabza bak!).",
            "Yenidoğan Refleksleri: Moro, emme, yakalama (palmar) — simetrik olmalı (asimetrik Moro = Klavikula kırığı veya Erb-Duchenne brakiyal pleksus felci!).",
            "Gebe Muayenesi: >20 haftada sırtüstü yatırma (supin hipotansiyon -> sola çevir!). Fundus 20. haftada göbek hizasındadır; fetal kalp hızı 110-160/dk."
        }
    },
    {
        114, SkillGroup::Exam, "KRANİYAL", "12 Kraniyal Sinir (CN I–XII) Hızlı Muayene",
        "Göz Hareketleri · Santral vs. Periferik Fasiyal · Bulber",
        "SANTRAL CN VII: Alın KORUNUR (inme)! PERİFERİK CN VII (Bell): Tüm yarım yüz tutulu!",
        TopicVisual::NeuroExam, 6,
        {
            "CN I (Koku) · CN II (Görme keskinliği, görme alanı, pupil afferent, göz dibi). CN III, IV, VI (6 yöne H harfi göz hareketi + pitozis + pupil!).",
            "Göz Felçleri: CN III (Göz 'aşağı-dışa' bakar + pitozis + dilate pupil -> PCom anevrizması/herniyasyon!) · CN IV (Aşağı-içe bakamaz/merdivende diplopi) · CN VI (Dışa bakamaz -> KİBAS!).",
            "CN V (Trigeminal): Yüz 3 dal (V1-V2-V3) duyu + Kornea refleksi (afferent V1, efferent VII!) + çiğneme (masseter).",
            "CN VII (Fasiyal): Alın kırıştır, göz sık, diş göster! Alın kırışıyorsa = SANTRAL (İnme); kırışmıyorsa = PERİFERİK (Bell paralizisi -> Steroid + göz koruması!).",
            "CN VIII (İşitme/Denge — Weber/Rinne, HINTS testi!) · CN IX–X (Yumuşak damak simetrisi — uvula SAĞLAM tarafa kayar, öğürme refleksi, ses kısıklığı).",
            "CN XI (Omuz silkme trapezius + baş çevirme SKM) · CN XII (Dili çıkar — dil ZAYIF / LEZYON tarafına sapar: 'Lick the lesion'!)."
        }
    },
    {
        115, SkillGroup::Exam, "MOTOR", "Motor Kuvvet (0–5) & ÜMN vs. AMN Ayrımı",
        "MRC Skalası · Pronator Drift · Tonus & Atrofi",
        "ÜMN (Beyin/Kord): Spastisite + DTR↑ + Babinski(+) · AMN (Sinir): Flask + Atrofi + DTR↓!",
        TopicVisual::NeuroExam, 6,
        {
            "MRC Kuvvet Skalası: 0 (Kasılma yok) · 1 (Seğirme) · 2 (Yerçekimi elimine) · 3 (Yerçekimine karşı) · 4 (Dirençli ama tam değil) · 5 (Tam normal kuvvet).",
            "Pronator Drift (En Hassas ÜMN Testi!): Gözler kapalı, iki kol avuçlar yukarı önde 10 sn uzatılır -> Hafif piramidal zayıflıkta kol içe döner (pronasyon) ve aşağı düşer!",
            "Üst Motor Nöron (ÜMN — İnme, MS, Kord basısı): Spastik tonus↑ (çakı belirtisi), DTR artışı, klonus, Babinski (+), belirgin kas atrofisi/fasikülasyon YOK!",
            "Alt Motor Nöron (AMN — Radikülopati, GBS, Polio): Flask tonus↓, erken kas atrofisi, fasikülasyon, DTR kaybı, Babinski (-)!",
            "Akut Spinal Şok İstisnası: Akut omurilik kesisi/inmede ilk saatler-günlerde ÜMN olmasına rağmen geçici flask felç ve arefleksi görülebilir!",
            "Simetrik Yükselen Flask Felç + Arefleksi = Guillain-Barre Sendromu (GBS) -> Solunum (FVC/NIF) yakın izle + IVIG/Plazmaferez!"
        }
    },
    {
        116, SkillGroup::Exam, "REFLEKS", "Derin Tendon Refleksleri (C5–S1) & Babinski",
        "DTR Seviyeleri · Klonus · Patolojik Refleksler",
        "EZBER: C5-6 (Biseps) · C7 (Triseps) · L3-4 (Patella) · S1 (Aşil)!",
        TopicVisual::NeuroExam, 6,
        {
            "DTR Dereceleri: 0 (Yok) · 1+ (Azalmış) · 2+ (Normal) · 3+ (Canlı) · 4+ (Hiperaktif + KLONUS -> ÜMN!).",
            "Ana Seviyeler: Biseps (C5-C6) · Brakiyoradiyal (C5-C6) · Triseps (C7) · Patella (L2-L4) · Aşil (S1-S2).",
            "Jendrassik Manevrası: Refleks alınamıyorsa hastaya parmaklarını kenetleyip çekmesini (veya dişlerini sıkmasını) söyle -> Gerçek arefleksiyi ayırt et!",
            "Babinski (Plantar Refleks): Ayak tabanı dış kenarından topuktan başparmağa çiz -> Normal: Fleksiyon; Patolojik ÜMN: Başparmak DORSİFLEKSİYON + diğer parmaklar yelpaze!",
            "Hoffmann İşareti: Orta parmak ucunu fiske yapınca başparmak/işaret fleksiyonu -> Servikal miyelopati / ÜMN bulgusu.",
            "Ayak Bileği Klonusu: Ayağı aniden dorsifleksiyonda tutunca >3-4 ritmik kasılma -> Piramidal yol (ÜMN) hasarı veya Serotonin Sendromu!"
        }
    },
    {
        117, SkillGroup::Exam, "DUYU", "Duyu Muayenesi, Dermatomlar & Kord Sendromları",
        "Spinotalamik (Ağrı/Isı) vs. Arka Kordon (Vibrasyon/Pozisyon)",
        "DERMATOM KİLİTLERİ: C6 Başparmak · T4 Meme · T10 Göbek · L4 İç Malleol · S1 Dış Ayak!",
        TopicVisual::NeuroExam, 6,
        {
            "2 Ana Duyu Yolu: Spinotalamik (Ağrı ve Isı — omurilikte hemen çaprazlar!) vs. Arka Kordon / Medial Lemniskus (Vibrasyon [128 Hz diyapazon], eklem pozisyonu, hafif dokunma — beyin sapında çaprazlar!).",
            "Ana Dermatomlar: C5 Omuz · C6 Başparmak · C7 Orta parmak · C8 Küçük parmak · T4 Meme · T10 Göbek · L1 Kasık · L4 Diz/İç malleol · L5 Ayak başparmağı · S1 Küçük parmak/Topuk!",
            "Eldiven-Çorap Duyu Kaybı: Periferik polinöropati (Diyabet, B12 eksikliği, Alkol, Kemoterapi).",
            "Romberg Testi (Arka Kordon / Propriosepsiyon): Ayaklar bitişik göz açık dengeli -> Gözü KAPATINCA düşme = Duyusal Ataksi! (Göz açıkken de düşüyorsa = Serebellar!).",
            "Brown-Sequard (Yarım Kord Kesisi): İpsilateral motor + vibrasyon/pozisyon kaybı, KONTRALATERAL ağrı/ısı kaybı!",
            "Anterior Kord Sendromu: Bilateral motor + ağrı/ısı kaybı, ama arka kordon (vibrasyon/pozisyon) KORUNUR!"
        }
    },
    {
        118, SkillGroup::Exam, "YÜRÜYÜŞ", "Serebellar Muayene, Vertigo & Yürüyüşler",
        "Bates Yürüyüş Tipleri · HINTS (Santral vs. Periferik Vertigo)",
        "AKUT VERTİGO (HINTS): Normal Head Impulse + Yön Değiştiren Nistagmus = İNME!",
        TopicVisual::NeuroExam, 6,
        {
            "Serebellar Testler (İpsilateral bozulur!): Parmak-burun (dismetri/intansiyonel tremor), diz-topuk, hızlı ardışık hareket (disdiadokokinezi) ve tandem yürüyüş!",
            "6 Klasik Yürüyüş (Bates): Spastik Hemiparezi (oraklama/sirkümdüksiyon) · Stepaj (düşük ayak — peroneal sinir/L5) · Parkinson (küçük sürüyen adımlar, öne eğik, kol salınımı yok).",
            "Diğer Yürüyüşler: Serebellar Ataksi (geniş tabanlı sarhoşvari) · Duyusal Ataksi (yere bakarak topuk vurur, Romberg+) · Makaslama (bilateral spastik).",
            "Santral (Beyin Sapı/Serebellar İnme) vs. Periferik Vertigo (BPPV/Nörit): Santralde hasta ayakta duramaz (gövde ataksisi!), vertikal/yön değiştiren nistagmus ve nörolojik bulgu (diplopi/dizartri)!",
            "HINTS Testi (Sürekli akut vertigoda): Head Impulse normal, Nistagmus yön değiştiriyor veya Test of Skew (+) ise -> Beyin sapı/serebellar İNME -> Acil MR!",
            "BPPV (En Sık Periferik): Baş hareketiyle <1 dk dönme -> Dix-Hallpike ile tanı, Epley manevrası ile yatakbaşı tedavi!"
        }
    },
    {
        119, SkillGroup::Exam, "OMUZ/EL", "Omuz Muayenesi & Üst Ekstremite Sinirleri",
        "Rotator Cuff · Median · Ulnar · Radial Sinir Felçleri",
        "EL SİNİRLERİ: Radial=Düşük El · Median=Maymun Eli/Karpal · Ulnar=Pençe El!",
        TopicVisual::MskOrtho, 6,
        {
            "Omuz Sıkışma & Rotator Cuff: Ağrılı ark (60-120° abdüksiyon), Neer ve Hawkins testleri (+); Supraspinatus için Empty Can (Jobe) testi, tam yırtıkta 'Drop Arm' (+).",
            "Donmuş Omuz (Adhezif Kapsülit): Hem aktif hem PASİF tüm omuz hareketlerinde (özellikle dış rotasyon) belirgin kısıtlılık (DM hastalarında sık!).",
            "Radial Sinir (Humerus şaft kırığı / Cumartesi gecesi felci): El bileği ve parmak ekstansiyon kaybı ('DÜŞÜK EL') + 1. web aralığı sırtında duyu kaybı!",
            "Median Sinir (Karpal Tünel): İlk 3.5 parmak palmar yüzde uyuşma, tenar atrofi, Phalen (bilek fleksiyonu 60 sn) ve Tinel (bileğe perküsyon) pozitif!",
            "Ulnar Sinir (Kübital tünel / Guyon): 4. ve 5. parmakta uyuşma, interosseöz atrofi, parmak abdüksiyon zayıflığı ('Pençe El'), Froment işareti (+)!",
            "Tendon / El Acili (Kanavel 4 İşareti — Fleksör Tenosinovit): Parmakta sosis şişlik, hafif fleksiyon postürü, tendon kılıfı hassasiyeti, pasif ekstansiyonda ağrı -> Acil El Cerrahisi!"
        }
    },
    {
        120, SkillGroup::Exam, "BEL/KAUDA", "Vertebra, Bel Ağrısı & Kauda Ekina Sendromu",
        "Lasegue · L4/L5/S1 Kökleri · Kırmızı Bayraklar",
        "KAUDA EKİNA ACİLİ: Eyer Anestezisi + İdrar Retansiyonu/İnkontinans -> Acil MR + Cerrahi!",
        TopicVisual::MskOrtho, 6,
        {
            "Bel Ağrısı Kırmızı Bayrakları: Kauda ekina, ilerleyici motor kayıp, ateş/IV ilaç (Epidural Apse!), kanser öyküsü/gece ağrısı, travma/osteoporoz, >50 yaş ani ağrı (AAA!).",
            "Kauda Ekina Sendromu (Cerrahi Acil!): Bilateral siyatalji, perinede eyer şeklinde uyuşma, idrar retansiyonu (rezidü >200 mL) veya gaita inkontinansı, anal tonus↓ -> Acil MR!",
            "Düz Bacak Kaldırma (Lasegue): 30-70° arası bacağa yayılan elektriklenme (diz altına!) -> L5-S1 disk hernisi (Çapraz Lasegue çok daha özgüldür!).",
            "3 Ana Kök Ayrımı: L4 (Kuadriseps zayıf, Patella↓, iç malleol duyu) · L5 (Ayak başparmak/dorsifleksiyon zayıf — topukta yürüyemez!) · S1 (Plantar fleksiyon zayıf — parmak ucunda yürüyemez, Aşil↓!).",
            "Schober Testi: L5'ten 10 cm yukarı işaretle, öne eğilince mesafe <5 cm artıyorsa (normal ≥15 cm) -> Ankilozan Spondilit kısıtlılığı!",
            "Spinal Epidural Apse Triadı: Ateş + Lokal omurga hassasiyeti + Nörolojik defisit (triadın tamamı <%20'de bulunur — riskli hastada erken MR çek!)."
        }
    },
    {
        121, SkillGroup::Exam, "KALÇA/DİZ", "Kalça & Diz Özel Muayene Testleri",
        "Lachman · McMurray · Septik Artrit vs. Gut",
        "TEK SICAK ŞİŞ EKLEM + ATEŞ + HAREKET KISITLILIĞI = Aksi Kanıtlanana Dek SEPTİK ARTRİT!",
        TopicVisual::MskOrtho, 6,
        {
            "Kalça Kırığı (Yaşlı düşme): Bacak KISALMIŞ ve DIŞA ROTASYONDA durur! (Posterior kalça çıkığında: Kısa, fleksiyon, addüksiyon ve İÇE rotasyon!).",
            "Diz Bağ Testleri: Ön Çapraz Bağ (ACL) -> LACHMAN testi (20-30° fleksiyonda en hassas!) ve Öne Çekmece; Arka Çapraz Bağ (PCL) -> Arkaya Çekmece / Sag işareti.",
            "Kollateral Bağlar: 30° fleksiyonda Valgus stresi -> Medial Kollateral Bağ (MCL); Varus stresi -> Lateral Kollateral Bağ (LCL).",
            "Menisküs Testleri: Eklem aralığı hassasiyeti + McMurray testi (dizi fleksiyondan döndürerek ekstansiyona alırken tıkırtı/ağrı) + kilitlenme öyküsü!",
            "Diz Efüzyonu: Patellar Şok (Ballotman) testi (+) ve suprapatellar poş dolgunluğu -> Akut monoartritte ARTROSENTEZ şart!",
            "Sinoviyal Sıvı: Septik Artrit (WBC >50.000, >%75 PMN, Gram boya -> Acil IV Antibiyotik + Drenaj!) vs. Gut (iğne negatif kristaller) vs. Psödogut (eşkenar dörtgen pozitif)."
        }
    },
    {
        122, SkillGroup::Exam, "RUHSAL", "Ruhsal Durum Muayenesi (MSE — Bates)",
        "Görünüm · Duygudurum · Düşünce Süreci/İçeriği · Algı · İçgörü",
        "DÜŞÜNCE UÇUŞMASI (Mani) · ÇAĞRIŞIM DAĞINIKLIĞI (Şizofreni) · İNTİHARI DOĞRUDAN SOR!",
        TopicVisual::CognitiveBias, 6,
        {
            "1. Görünüm, Davranış & Konuşma: Özbakım, göz teması, psikomotor ajitasyon/retardasyon, konuşma hızı ve basınçlı konuşma (mani!).",
            "2. Duygudurum (Mood — hastanın kendi ifadesi) & Duygulanım (Affect — hekimin gözlemi: uygun, künt, labil, sınırlı).",
            "3. Düşünce Süreci (Nasıl düşünüyor?): Teğetsellik, çevresellik, düşünce uçuşması (mani), çağrışım çözülmesi/inkoherans (psikoz), düşünce bloğu!",
            "4. Düşünce İçeriği (Ne düşünüyor?): Sanrılar (perseküsyon/büyüklük), obsesyonlar, fobiler ve MUTLAKA intihar/homisid planı!",
            "5. Algı & Biliş: Halüsinasyonlar (işitsel=şizofreni; görsel/taktil=organik deliryum/madde!), oryantasyon, dikkat (100'den 7 çıkar), bellek (3 kelime).",
            "6. İçgörü & Yargılama: Hasta rahatsızlığının farkında mı ve güvenli karar verebiliyor mu? (Yatış ve tedavi reddi kapasitesinde kilit!)."
        }
    },
    {
        123, SkillGroup::Procedures, "HAVAYOLU", "Hava Yolu Yönetimi, LMA & Entübasyon (RSI)",
        "BVM · OPA/NPA · Entübasyon 5 Malzemesi · Kapnografi",
        "ENTÜBASYON DOĞRULAMA ALTIN STANDART: Sürekli Dalga Formu KAPNOGRAFİ (EtCO2)!",
        TopicVisual::ProcedureMap, 6,
        {
            "Temel Hava Yolu: Çene itme (travmada!), OPA (bilinçsiz, öğürme yoksa), NPA (bilinçli/trismusta, kafa tabanı kırığında takma!) ve çift elle C-E tekniği BVM!",
            "Entübasyon 5 Temel Malzemesi (Çıkmış Soru!): 1) Laringoskop (blade+pil), 2) Uygun ETT + Stile + 10 mL enjektör, 3) BVM + O2, 4) Aspiratör, 5) EtCO2 (Kapnografi) + Tespit bağı!",
            "RSI (Hızlı Ardışık Entübasyon): Preoksijenizasyon (3 dk %100 O2) -> İndüksiyon (Ketamin 1-2 mg/kg [şokta/astımda ideal!] veya Etomidat 0.3 mg/kg) -> Paralitik (Roküronyum 1.2 mg/kg veya Süksinilkolin 1.5 mg/kg — hiperkalemi/yanık/crush'ta Süks YASAK!).",
            "LMA (Supraglottik): Entübasyon başarısızsa kurtarıcı hava yolu olarak hızla takılır; ancak aspirasyondan ETT kadar kesin korumaz.",
            "Tüp Yeri Doğrulama: Sürekli EtCO2 dalga formu (altın standart!) + 5 nokta oskültasyon (mide sessiz + iki akciğer eşit; sağ ana bronşta sol ses azalır -> tüpü 2 cm çek!).",
            "Krikotirotomi ('Cannot Intubate, Cannot Oxygenate'): Krikotiroid membran üzerinden acil cerrahi hava yolu!"
        }
    },
    {
        124, SkillGroup::Procedures, "GÖĞÜS", "İğne Dekompresyon, Göğüs Tüpü & Torasentez",
        "Güvenlik Üçgeni · Kostanın ÜST Kenarı · Kontrendikasyon",
        "ALTIN ANATOMİ: Damar-Sinir Paketi Alt Kenardadır -> İğne/Tüp Kosta ÜST Kenarından!",
        TopicVisual::ProcedureMap, 6,
        {
            "İğne Dekompresyon (Tansiyon Pnx): 14G uzun kateterle Erişkinde 4-5. İKA ön/orta aksiller hat (veya 2. İKA midklaviküler) — kostanın ÜST kenarından dik gir!",
            "Göğüs Tüpü (Güvenlik Üçgeni): 4-5. İKA, ön ve orta aksiller hat arası (pektoralis majör arkası, latissimus dorsi önü, meme ucu hizası) -> Kapalı su altı drenajı!",
            "Torasentez Endikasyonları: Yeni/nedeni bilinmeyen plevral efüzyon (>1 cm dekübitte/USG'de) tanısı (Light kriterleri!) veya dispne yapan büyük sıvıda terapötik boşaltım.",
            "Torasentez Tekniği: Hasta oturup öne yaslanır; sırtta skapula alt ucu altı (7-9. İKA orta skapular) kostanın ÜST kenarından USG eşliğinde gir; tek seferde >1.5 L boşaltma (re-ekspansiyon ödemi!).",
            "Torasentez Rölatif Kontrendikasyonlar: Ağır koagülopati/trombositopeni, giriş yerinde cilt enfeksiyonu/zona, çok az sıvı, koopere olmayan hasta.",
            "Perikardiyosentez: Subksifoid açıdan sol omuza 30-45° açıyla USG eşliğinde. Kesin kontrendikasyon: Aort Diseksiyonu (rüptürü büyütür!) ve miyokard rüptürü!"
        }
    },
    {
        125, SkillGroup::Procedures, "IV / DOZ", "Damar Yolu, IO & İlaç Sulandırma Pratiği",
        "Kanül Çapları · Kemik İçi (IO) · %2 Aritmal & Fentanil",
        "SULANDIRMA KURALI: %X Solüsyon = X × 10 mg/mL (örn. %2 Aritmal = 20 mg/mL)!",
        TopicVisual::ProcedureMap, 6,
        {
            "IV Kanül Akım Hızı (Poiseuille r^4!): 14G Turuncu (~270 mL/dk) · 16G Gri (~200) · 18G Yeşil (~100 — travma/kan!) · 20G Pembe (~60) · 22G Mavi (~35) · 24G Sarı (pediatri).",
            "Kemik İçi (IO) Yol: Arrest veya şokta 60-90 sn'de IV açılamazsa proksimal tibia (tuberositas tibia 2 cm iç-alt) veya proksimal humerus -> Tüm IV ilaçlar ve kan verilebilir!",
            "Yüzde (%) Hesabı: %1 = 10 mg/mL · %2 Aritmal (Lidokain) = 20 mg/mL (5 mL ampul = 100 mg; 100 mL SF'de 1 mg/mL)! %10 Ca Glukonat = 100 mg/mL (10 mL = 1 g).",
            "Fentanil Sulandırma: 100 mcg (2 mL) ampul + 8 mL SF = 10 mL -> Her 1 mL = 10 mcg (Erişkin analjezi 25-50 mcg yavaş IV titre et!).",
            "Adrenalin Sulandırma: 1:1000 (1 mg/mL -> IM anafilaksi!) vs. 1:10.000 (1 mg + 9 mL SF = 0.1 mg/mL -> Pediatrik arrest 0.1 mL/kg IV!) vs. Push-Dose (10 mcg/mL).",
            "İlaç Güvenliği 5 Doğrusu: Doğru hasta, doğru ilaç, doğru doz/sulandırma, doğru yol/hız ve doğru zaman (çift kontrol!)."
        }
    },
    {
        126, SkillGroup::Procedures, "NG/FOLEY", "Nazogastrik Sonda, Foley & Parasentez",
        "Kontrendikasyonlar · Kesin Parasentez Kuralı (DİK!)",
        "PARASENTEZDE KESİN KONTRENDİKASYON: Klinik Belirgin DİK / Fibrinoliz!",
        TopicVisual::Abdomen9Quad, 6,
        {
            "Nazogastrik (NG) Sonda: İleus dekompresyonu, masif GİS kanama, toksin/ilaç (seçilmiş). KESİN KONTRENDİKASYON: Kafa tabanı/orta yüz kırığı (kafa içine girer!), özofagus yanığı!",
            "Foley İdrar Sondası: İdrar retansiyonu, şokta saatlik idrar takibi. Travmada meada kan / skrotal hematom / yüksek prostat varsa TAKMA (önce Retrograd Üretrografi!).",
            "Parasentez Endikasyonları: Yeni asit etyolojisi (SAAG ≥1.1 = Portal HT/Siroz!), ateş/karın ağrısında SBP dışlama (PMN ≥250/mm^3 = Seftriakson!), gergin asit rahatlatma.",
            "Parasentez Tekniği: Sol alt kadran (umbilikus–SIAS dış 1/3, epigastrik damarlardan uzak!) Z-track tekniği + USG. >5 L alınırsa her litre için 6-8 g IV Albümin!",
            "Parasentez Kontrendikasyonları (Çıkmış Soru!): Kesin = Klinik belirgin DİK / primer fibrinoliz! (Tek başına yüksek INR veya trombositopeni sirozda kesin kontrendikasyon DEĞİLDİR!).",
            "NG Yeri Doğrulama: Mide içeriği aspirasyonu + pH <5 veya PA/Batın grafisinde diyafram altında mide gölgesinde görülmesi."
        }
    },
    {
        127, SkillGroup::Procedures, "YARA/ATEL", "Yara Bakımı, Pansuman, Tetanos & Atel",
        "Pansuman Kuralları · Tetanos Tablosu · PRICE & Atel",
        "YARA İÇİNE BATİKON SÜRME (Doku Hasarı!) -> Bol İzotonik SF ile Yıka!",
        TopicVisual::MskOrtho, 6,
        {
            "Yara Yıkama & Pansuman: Önce bol steril %0.9 SF ile yüksek basınçlı yıkama! Yara İÇİNE Batikon/alkol/oksijenli su SÜRME (fibroblast toksik); Batikon sadece dış çevre deriye!",
            "Sütür & Kapatma: Temiz yüz yaraları 24 saate, gövde/ekstremite 12-18 saate kadar primer kapatılabilir. Hayvan ısırığı (el/ayak), delici kirli yara ve apseyi KAPATMA!",
            "Sütür Alma Zamanı: Yüz 4-5 gün · Saçlı deri 7-10 gün · Gövde/kol 7-10 gün · Bacak/eklem üstü 10-14 gün!",
            "Tetanos Profilaksisi: Temiz yarada son aşı >10 yıl ise Td yap (TIG yok). Kirli yarada >5 yıl ise Td yap; <3 doz veya bilinmiyorsa Td + 250 Ü Tetanos İmmünglobulin (TIG) farklı koldan!",
            "Burkulma (PRICE): Koruma, İstirahat, Buz (ıslak havluyla saatte 15 dk), Elastik Bandaj (Kompresyon), Elevasyon!",
            "Atel Güvenliği: Alçı kururken ısınır (sıcak suyla ıslatma, havluya sarma!), kemik çıkıntılara ek pamuk koy; atel ÖNCESİ ve SONRASI nabız/duyu/kapiller dolum kaydet!"
        }
    },
    {
        128, SkillGroup::Procedures, "LP / AKG", "Lomber Ponksiyon (LP) & Arteriyel Kan Gazı",
        "L3-L4 / L4-L5 · Önce BT Kriterleri · Allen Testi",
        "LP ÖNCESİ BT ŞART: Fokal Defisit · Papilödem · Yeni Nöbet · GKS <15 · İmmünsüpresyon!",
        TopicVisual::AbgMeter, 6,
        {
            "LP Endikasyonları: Menenjit/ensefalit şüphesi, BT(-) ama yüksek SAK şüphesi (6-12. saat ksantokromi!), GBS (albüminositolojik disosiyasyon), psödotümör serebri.",
            "LP Öncesi Mutlaka Beyin BT Çek: >60 yaş, immünsüpresyon, bilinen SSS lezyonu, yeni nöbet, bilinç değişikliği, papilödem veya fokal nörolojik defisit (herniyasyon riski!).",
            "LP Tekniği: İliyak krest hattı = L4! L3-L4 veya L4-L5 aralığından açılış basıncı ölç (normal 10-20 cmH2O), 4 tüp al (Hücre, Glukoz/Protein, Gram/Kültür, Hücre 4. tüp).",
            "BOS Yorumu: Bakteriyel (PMN↑↑, Glukoz ↓↓ [<40], Protein ↑↑) · Viral (Lenfosit↑, Glukoz NORMAL) · TB/Mantar (Lenfosit↑, Glukoz↓, Protein↑↑).",
            "Arteriyel Kan Gazı (AKG): Radiyal arter öncesi modifiye Allen testi ile ulnar kollateral dolaşımı doğrula; heparinli enjektörle 30-45° açıyla gir, hava kabarcığını çıkar, buzda hızla gönder!",
            "AKG Sonrası: En az 5 dakika (antikoagülan alanda 10-15 dk) sıkı lokal bası uygula; hematom ve radiyal nabzı kontrol et!"
        }
    },
    {
        129, SkillGroup::Procedures, "EPLEY", "Dix-Hallpike Testi & Epley Manevrası (UÇEP)",
        "Posterior Kanal BPPV Yatakbaşı Tanı & İlaçsız Tedavisi",
        "POZİTİF DİX-HALLPİKE: 2-10 sn Gecikme + <1 dk Yukarı-Rotatuvar Nistagmus + Yorulma!",
        TopicVisual::NeuroExam, 6,
        {
            "Endikasyon: Baş hareketiyle saniyeler süren periferik vertigo (BPPV — %90 posterior semisirküler kanal!). Önce santral inme (HINTS) ve servikal instabiliteyi dışla!",
            "Dix-Hallpike Tanı: Hasta otururken başı 45° test edilen kulağa çevir, hızla sırtüstü yatırıp başı yatak kenarından 20° sarkıt; 30 sn gözleri izle!",
            "Pozitif Yanıt: 2-10 sn gecikmeyle başlayan, <60 sn süren, yere doğru torsiyonel-yukarı nistagmus + şiddetli dönme (tekrarla azalır/yorulur!).",
            "Epley Adım 1-2: Pozitif tarafta 30-60 sn bekle -> Baş sarkıkken başı 90° KARŞI kulağa çevir (30-60 sn bekle).",
            "Epley Adım 3-4: Hastayı omuz/gövdesiyle karşı yanına 90° daha döndür (burun yere baksın, 30-60 sn bekle) -> Çeneyi göğse eğip yavaşça oturt!",
            "Sonuç: Tek veya 2 seans Epley manevrası BPPV'yi %80-90 anında iyileştirir; gereksiz uzun süreli antihistaminik verme!"
        }
    },
    {
        130, SkillGroup::Procedures, "EPİ/GÖZ", "Epistaksis Tampon & Gözden Yabancı Cisim",
        "Kiesselbach Bası · Ön Tampon · Göz Kapağı Çevirme · Flöresein",
        "EPİSTAKSİS: Baş Öne Eğik + 15 dk Kesintisiz Kıkırdak Bası (Geriye Yatırma!)!",
        TopicVisual::PupilToxidrome, 6,
        {
            "Epistaksis (%90 Ön — Kiesselbach Pleksusu): Hastayı öne eğ, pıhtıları sümkürt, topikal vazokonstriktör (Oksimetazolin) + burun kanatlarına 15 dk kesintisiz bası!",
            "Ön Burun Tamponu: Basıyla durmazsa lidokain+vazokonstriktörlü sünger/Merocel tamponu burun tabanına PARALEL (yukarı değil!) ilerlet + 48 saatte KBB kontrolü (+ antibiyotik).",
            "Arka Epistaksis (Yaşlı/HT/Antikoagülan): Ağız arkasına sürekli kan akar -> Foley/Çift balonlu arka tampon + yatış + KBB (hipoksi/bradikardi izle!).",
            "Gözden Yabancı Cisim: Önce görme keskinliği + penetran perforasyon (Seidel testi, damla pupil -> GÖZÜ SERT KALKANLA KAPAT, DAMLATMA!) dışla!",
            "Yüzeyel Cisim Çıkarma: Topikal anestezik (Proparakain) damlat, ÜST GÖZ KAPAĞINI ÇEVİR (tarsal gizli cisim!), bol SF ile yıka veya nemli pamuklu çubukla nazikçe al.",
            "Takip: Flöresein ile kornea abrazyonunu değerlendir, topikal antibiyotik pomad (Tobramisin/Sipro) ver; kontakt lens kullananda Psödomonas kapsamlı kinolon seç (gözü kapatma!)."
        }
    },
    {
        131, SkillGroup::Procedures, "O2 / NIV", "Oksijen Cihazları, HFNC & Non-İnvaziv (NIV)",
        "Nazal Kanül · Venturi · Rezervuar · CPAP vs. BiPAP",
        "CPAP = Akut Akciğer Ödemi (Hipoksi)! BiPAP = KOAH Hiperkapnik Asidoz (pH <7.35)!",
        TopicVisual::O2HbCurve, 6,
        {
            "Nazal Kanül (1-6 L/dk -> FiO2 %24-44): Her 1 L/dk artış FiO2'yi ~%3-4 artırır; >4 L/dk nemlendirici gerekir.",
            "Basit Maske (6-10 L/dk -> %40-60) · Venturi Maskesi (Kesin FiO2 %24-%50 -> KOAH hastasında kontrollü %88-92 hedefi için altın standart!).",
            "Geri Solumasız Rezervuarlı Maske (10-15 L/dk -> %80-95): Şok, travma, CO zehirlenmesi, ağır hipokside ilk yüksek akım maskesi (torba şiş olmalı!).",
            "HFNC (Yüksek Akım Nazal Kanül — 30-60 L/dk, ısıtılmış/nemli %100'e kadar): Hipoksemik Tip 1 solunum yetmezliğinde konforlu, ölü boşluğu yıkar, hafif PEEP verir!",
            "NIV — CPAP (Tek sürekli basınç 5-10 cmH2O -> KKY akciğer ödemi/OSAS) vs. BiPAP (IPAP 10-16 + EPAP 5-6 -> KOAH hiperkapnik asidozda CO2 atar!).",
            "NIV Kontrendikasyonları: Kardiyak/solunum arresti, korumasız hava yolu (GKS düşük/kusma!), yüz travması, drenajız Pnömotoraks -> Doğrudan Entübasyon!"
        }
    },
    {
        132, SkillGroup::Procedures, "ASEPSİ", "El Hijyeni, Steril Eldiven & İzolasyon Kuralları",
        "DSÖ 5 Endikasyon · Steril Saha · Hava/Damlacık/Temas",
        "EL HİJYENİ: C. diff & Norovirüste Alkol Değil SU+SABUN! Sterilde Bel Altı Kirli!",
        TopicVisual::DecontamFlow, 6,
        {
            "DSÖ 5 El Hijyeni Anı: 1) Hasta temasından ÖNCE · 2) Aseptik işlemden ÖNCE · 3) Vücut sıvısı riskinden SONRA · 4) Hasta temasından SONRA · 5) Hasta çevresinden SONRA!",
            "Alkol Bazlı vs. Su+Sabun: Gözle görülür kirlenme varsa veya C. difficile / sporlu bakteri / Norovirüs şüphesinde mutlaka SU ve SABUNLA yıka!",
            "Steril Eldiven (Açık Teknik): İlk eldiveni yalnız katlı İÇ manşetinden tutarak giy; ikinci eldiveni steril eldivenli elinle DIŞ katının altına sokarak (cilde değmeden) giy!",
            "Steril Saha Kuralı: Steril alan bel hizasının üstünde ve görüş alanında tutulur; sırtını dönme, kenarlardan 2.5 cm sınır dışı ve ıslanan örtü kontamine kabul edilir!",
            "İzolasyon 3 Ana Tipi: Temas (Eldiven+Önlük: MRSA, VRE, C. diff, Uyuz) · Damlacık (Cerrahi maske: Meningokok, Grip, Boğmaca) · Hava Yolu (N95 + Negatif basınç: TB, Kızamık, Suçiçeği)!",
            "Kesici-Delici Güvenliği: Kullanılmış iğneye ASLA kapağını geri takma (recapping YASAK!) -> Doğrudan sarı tıbbi kesici-delici kutusuna at!"
        }
    },
    {
        133, SkillGroup::Imaging, "PAAC", "Akciğer Grafisi (PAAC) & Light Kriterleri",
        "Pnömotoraks · Plevral Efüzyon · Pnömoni · KOAH vs. KKY",
        "PNÖMOTORAKS: Viseral Plevra Çizgisi + Dışında Damar İzinin Tamamen Kaybı!",
        TopicVisual::ChestXrayPnx, 6,
        {
            "Sistematik Okuma (ABCDE): Airway (trakea orta hatta mı?) · Bones (kırık) · Cardiac (PA'da KTO <0.50) · Diaphragm (kostofrenik sinüs açık mı, serbest hava?) · Effusion/Fields.",
            "Pnömotoraks: İnce beyaz viseral plevra çizgisi ve periferinde akciğer damar izi YOK! Tansiyon Pnx'te karşı tarafa mediastinal şift ve diyafram düzleşmesi!",
            "Plevral Efüzyon: Kostofrenik sinüs küntleşmesi (>200 mL) ve menisküs işareti -> Torasentez + Light Kriterleri (1 tanesi pozitifse EKSÜDA!).",
            "Light Kriterleri (Eksüda): 1) Plevra/Serum Protein >0.5 · 2) Plevra/Serum LDH >0.6 · 3) Plevra LDH >2/3 normal serum üst sınırı! (Transüda: KKY, Siroz, Nefrotik; Eksüda: Pnömoni, TB, Malignite, PE!).",
            "KOAH vs. KKY Radyoloji: KOAH (Hiperinflasyon >10 arka kosta, düz diyafram, damla kalp) vs. KKY (KTO >0.50, sefalizasyon, Kerley B, kelebek ödem, efüzyon!).",
            "Pnömoni: Lober konsolidasyon + hava bronkogramı (Siluet İşareti: Sağ kalp sınırı silinmişse Sağ Orta Lob, sol kalp silinmişse Lingula!)."
        }
    },
    {
        134, SkillGroup::Imaging, "ABDOMEN", "Direkt Batın Grafisi (ADBG) Okuma",
        "Serbest Hava · İnce vs. Kalın Bağırsak İleusu · 3 Polo Testi",
        "DİYAFRAM ALTI SERBEST HAVA (Pnömoperitoneum) = Acil Cerrahi Perforasyon!",
        TopicVisual::AbdomenXray, 6,
        {
            "Sistematik ABCDE: Air (Serbest hava, Rigler işareti!) · Bowel (3-6-9 Kuralı) · Calcifications (Böbrek/safra taşı, AAA kalsifikasyonu) · Organs/Psoas · Everything else (yabancı cisim).",
            "Pnömoperitoneum (Perforasyon): Ayakta PAAC/ADBG'de sağ diyafram altında hilal şeklinde serbest hava (ayakta duramıyorsa Sol Lateral Dekübit grafi çek!).",
            "3-6-9 Çap Kuralı: İnce bağırsak >3 cm · Kolon >6 cm · Çekum >9 cm (Çekum >9-12 cm rüptür riski!).",
            "İnce vs. Kalın Bağırsak Tıkanıklığı: İnce bağırsak (Santral yerleşim, tüm çapı boydan boya geçen sık Valvula Konniventes, çoklu hava-sıvı seviyesi); Kolon (Periferik, yarım geçen Haustralar).",
            "Sigmoid Volvulus: Pelvisten sağ üst kadrana uzanan dev 'Kahve Çekirdeği' işareti! (Çekal volvulus sol üste bakar).",
            "3 Polo Yüzük / Kalsifikasyon: Böbrek taşlarının ~%80-90'ı, safra taşlarının sadece ~%15-20'si direkt grafide radyoopak görünür!"
        }
    },
    {
        135, SkillGroup::Imaging, "BEYİN BT", "Acil Beyin BT: 4 Kanama & Erken İskemi",
        "Epidural (Lens) · Subdural (Hilal) · SAK (Yıldız) · Şift",
        "EPİDURAL (Sütür Geçmez, Lens) vs. SUBDURAL (Sütür Geçer, Hilal — Daha Mortal)!",
        TopicVisual::BrainCt, 6,
        {
            "1. Epidural Hematom (EDH): Arteriyel (A. meningea media), temporal kırık, BİKONVEKS (LENS) şekil, sütür hatlarını GEÇMEZ! Klasik 'Lucid Interval' (uyanık ara dönem)!",
            "2. Subdural Hematom (SDH): Venöz (köprü venler), yaşlı/alkolik/antikoagülan, KONKAV (HİLAL) şekil, sütürleri GEÇER ama falksı geçmez! Parankim hasarı nedeniyle mortalitesi yüksektir!",
            "SDH Dansite Evreleri: Akut (<3g — parlak beyaz/hiperdens), Subakut (3-21g — izodens, gizlenebilir -> şift/sulkus silinmesine bak!), Kronik (>3hf — koyu/hipodens).",
            "3. Subaraknoid Kanama (SAK): Bazal sisternalarda (pentagonal/yıldız!) ve sulkuslarda parlak beyaz kan; hidrosefaliye dikkat!",
            "4. İntraparankimal Hemoraji (IPH): Beyin dokusu içinde (bazal gangliyon/talamus -> HT; lober -> amiloid anjiyopati) parlak hematom + çevresi ödem.",
            "Kitle Etkisi & Erken İskemi: Orta hat şifti (>5 mm), bazal sisterna silinmesi, hiperdens MCA işareti ve insüler şerit kaybını mutlaka kontrol et!"
        }
    },
    {
        136, SkillGroup::Imaging, "SERVİKAL", "Servikal BT, Özel Kırıklar & NEXUS",
        "4 Spinal Çizgi · Jefferson · Hangman · Odontoid · SLIC",
        "NEXUS (5'İ DE YOKSA GÖRÜNTÜLEME YOK): Hassasiyet · Defisit · Bilinç · İntoks · Dikkat Dağıtıcı!",
        TopicVisual::MskOrtho, 6,
        {
            "NEXUS Kriterleri (1 tanesi bile varsa BT çek!): Orta hat servikal hassasiyet, fokal nörolojik defisit, bilinç değişikliği, intoksikasyon, ağrılı dikkat dağıtıcı yaralanma.",
            "Sagittal 4 Çizgi: 1) Anterior vertebral, 2) Posterior vertebral, 3) Spinolaminar, 4) İnterspinöz hatların düzgün devamlılığını kontrol et! (+ Prevertebral yumuşak doku: C3 <7 mm, C6 <22 mm).",
            "Jefferson Kırığı (C1): Aksiyel yüklenme (sığ suya balıklama!) -> Atlas halkasının patlama (burst) kırığı!",
            "Hangman Kırığı (C2): Hiperekstansiyon -> C2 pars interartikülaris bilateral kırığı (stabil olmayan kırık!).",
            "Odontoid (Dens) Kırığı (C2): Tip I (uç), Tip II (taban — EN SIK ve kaynamama/instabilite riski en yüksek!), Tip III (C2 gövdeye uzanır).",
            "Clay-Shoveler (C7 spinöz çıkıntı avülsiyonu — stabil) vs. Flexion Teardrop (ön-alt köşe gözyaşı kırığı — ÇOK ANSTABİL, spinal kord hasarı!)."
        }
    },
    {
        137, SkillGroup::Imaging, "ORTO XRAY", "Kas-İskelet Grafisi: Kırık, Çıkık & Tuzaklar",
        "2 Yönlü Grafi · Üst-Alt Eklem · Çocuk Salter-Harris",
        "KURAL: Her Kırıkta Önce ve Sonra Nörovasküler Muayene + 2 Yön + Komşu Eklemler!",
        TopicVisual::MskOrtho, 6,
        {
            "Altın Kural (Rule of 2s): En az 2 ortogonal yön (AP + Lateral), üst ve alt eklem görüntüye dahil, atel/redüksiyon öncesi ve sonrası nabız/duyu/motor kaydı!",
            "Gizli Kırık Tuzakları: Skafoid (enfiye çukuru hassasiyeti -> ilk grafi normal olsa da başparmak destekli atel + 10-14g kontrol!), Dirsekte arka yağ yastıkçığı (posterior fat pad = gizli kırık!).",
            "Çift Kemik Kırık-Çıkıkları: Monteggia (Ulna kırığı + Radius başı çıkığı) vs. Galeazzi (Radius kırığı + Distal RU eklem çıkığı)!",
            "Omuz Çıkığı (%95 Anterior — Aksiller sinir/deltoid duyusu bak!); Posterior çıkık (Elektrik çarpması/nöbet -> grafide 'ampul işareti'!).",
            "Ottawa Ayak Bileği Kuralları: Lateral/medial malleol arka 6 cm hassasiyeti, naviküler/5. metatars tabanı hassasiyeti veya 4 adım atamama varsa grafi çek!",
            "Çocuk Kırıkları: Salter-Harris I-V (SALTER: Straight, Above, Lower, Through, ERasure/ezilme) ve Suprakondiler Humerus (Brakiyal arter + Anterior interosseöz sinir!)."
        }
    },
    {
        138, SkillGroup::Imaging, "eFAST", "Yatakbaşı eFAST & POCUS 4 Pencere",
        "Morison · Splenorenal · Pelvis · Subksifoid + Akciğer",
        "eFAST (+): Hemoperitoneum, Tamponad ve Pnömotoraksı 90 Saniyede Yakalar!",
        TopicVisual::EfastPocus, 6,
        {
            "1. Sağ Üst Kadran (Morison Poşu): Karaciğer ile sağ böbrek arası — supin hastada serbest sıvının İLK ve EN SIK biriktiği yer (~200 mL+)!",
            "2. Sol Üst Kadran (Splenorenal / Koller): Dalak-sol böbrek ve subdiyafragmatik alan (+ sol kostofrenik hemotoraks kontrolü).",
            "3. Pelvik (Suprapubik): Mesane arkası (Kadında Douglas, erkekte rektovezikal poş) — mesane doluyken en net görülür!",
            "4. Subksifoid (Perikardiyal): Perikard kesesinde anekoik (siyah) sıvı ve sağ ventrikül diyastolik kollapsı (Tamponad!).",
            "5. 'e' (Extended — Toraks): Ön göğüste 2-4. İKA'da plevral kayma (lung sliding) ve M-modda 'Deniz Kıyısı' normalken, kayma yoksa 'Barkod / Stratosfer' = Pnömotoraks!",
            "Önemli Sınır: eFAST negatif olması retroperitoneal kanama veya içi boş organ perforasyonunu DIŞLAMAZ! Şüphede seri eFAST veya BT!"
        }
    },
    {
        139, SkillGroup::Imaging, "TOR/BAT BT", "Toraks & Batın BT Temelleri (BTPA · Disek. · Apand.)",
        "Hounsfield (HU) · BTPA Dolum Defekti · İntimal Flep · Apandisit",
        "HOUNSFIELD: Hava -1000 · Yağ -100 · Su 0 · Kan +50/+80 · Kemik +1000!",
        TopicVisual::ChestXrayPnx, 6,
        {
            "Hounsfield Ünitesi (HU): Hava (-1000, siyah) · Yağ (-100..-50, koyu gri) · Su/BOS (0) · Yumuşak doku (+30..+60) · Taze Kan (+50..+80, parlak!) · Kemik/Kontrast (+400..+1000)!",
            "BT Pulmoner Anjiyografi (BTPA — PE Altın Standart): Kontrastla parlak dolan pulmoner arter içinde siyah/gri intraluminal DOLUM DEFEKTİ (+ RV/LV >0.9 ise sağ kalp yüklenmesi!).",
            "Aort Diseksiyonu BT Anjiyo: Aort lümenini Gerçek ve Yalancı lümen olarak bölen ince siyah İNTİMAL FLEP! Stanford Tip A (Çıkan aort -> Acil Cerrahi) vs. Tip B (İnen).",
            "Akut Apandisit Batın BT: Apendiks çapı >6 mm, duvar kalınlaşması, çevre yağ dokuda kirlenme (fat stranding) ve apendikolit (+ perforasyonda serbest hava/apse!).",
            "Üriner Taş BT (Kontrastsız!): Neredeyse %99 duyarlı — parlak taş + proksimal üreter dilatasyonu (hidronefroz) + perinefrik kirlenme!",
            "Akut Divertikülit / Mezenter İskemi: Divertikülitte sigmoid duvar kalınlaşması+kirlenme; Mezenter iskemide SMA dolum defekti + bağırsak duvarında hava (pnömatozis intestinalis!)."
        }
    },
    {
        140, SkillGroup::Imaging, "MR TEMEL", "Beyin & Omurga MR: T1 · T2 · FLAIR · DWI/ADC",
        "Sıvı vs. Yağ Parlaklığı · Akut İnme DWI · Kauda Ekina MR",
        "MR KİLİDİ: T1 = Yağ Parlak/BOS Koyu · T2 = Su/Ödem Parlak · DWI = Akut İnme Parlak!",
        TopicVisual::MriSeqs, 6,
        {
            "T1 Ağırlıklı (Anatomi — 'T1 = Yağ Parlak!'): Yağ, subakut kan (methemoglobin) ve Gadolinyum kontrast PARLAK beyaz; BOS ve su KOYU siyah görünür!",
            "T2 Ağırlıklı (Patoloji — 'WW2: Water is White!'): BOS, ödem, enfeksiyon, tümör ve çoğu patoloji PARLAK beyaz görünür!",
            "FLAIR (Fluid-Attenuated T2): Serbest BOS'u SİYAH bastırır ama patolojik ödem/MS plaklarını/SAK'ı PARLAK bırakır -> Periventriküler MS plakları (Dawson parmakları) en net buradadır!",
            "DWI + ADC (Akut İskemik İnme — Dakikalar İçinde!): Sitotoksik ödem su difüzyonunu kısıtlar -> DWI'da PARLAK BEYAZ + ADC haritasında KOYU SİYAH (gerçek akut enfarkt!)!",
            "Acil MR Endikasyonları: Kauda Ekina Sendromu, Spinal Epidural Apse, Posterior dolaşım/erken iskemik inme (DWI), Serebral Venöz Tromboz (MRV) ve Herpes Ensefaliti!",
            "MR Güvenlik & Kontrendikasyonlar: Ferromanyetik anevrizma klipsi, gözde metalik yabancı cisim, MR-uyumsuz kalp pili/koklear implant YASAK! (Gebelikte kontrastsız MR güvenlidir!)."
        }
    },
    {
        141, SkillGroup::Imaging, "POCUS", "Yatakbaşı POCUS: Safra · Böbrek · AAA · DVT · EKO",
        "Prob Seçimi · Rüptüre AAA (>3 cm) · Hidronefroz · 2-Nokta DVT",
        "PROB KURALI: Lineer (Yüzeyel: DVT/Pnx/IV) · Konveks (Batın) · Sektör (Kalp/EKO)!",
        TopicVisual::EfastPocus, 6,
        {
            "3 Ana Prob: Lineer (Yüksek frekans 7-12 MHz -> damar/DVT/pnömotoraks/apse) · Konveks (2-5 MHz -> batın/eFAST/gebelik/AAA) · Sektör/Phased Array (kalp/EKO/toraks)!",
            "Abdominal Aort Anevrizması (AAA): Transvers planda vertebra gölgesinin hemen önünde pulsatil aortu dıştan dışa ölç -> >3.0 cm anevrizma (>5.5 cm yüksek rüptür riski!).",
            "Safra Kesesi POCUS: Akustik gölgeli parlak taşlar + duvar kalınlığı >3 mm + perikolesistik sıvı + Prob ile doğrudan Sonografik Murphy (+) = Akut Kolesistit!",
            "Renal & Mesane POCUS: Böbrek pelvisinde anekoik (siyah) genişleme = Hidronefroz (taş obstrüksiyonu); mesanede volüm hesabı = Glob vezikale doğrulama!",
            "2-Nokta Kompresyon DVT: Femoral ve Popliteal venlere lineer probla bastır -> Normal ven tamamen KAPANIR; kapanmıyorsa = İntraluminal DVT trombüsü!",
            "Odaklı Kalp (FoCUS): 5 E = Effusion (Tamponad!), Ejection (EF düşük mü?), Equality (RV>LV -> Masif PE!), Exit (Aort kökü >4 cm?), Entrance (IVC kollapsı -> Volüm durumu!)."
        }
    },
    {
        142, SkillGroup::Imaging, "BI/TI-RADS", "Mamografi (BI-RADS) & Tiroid USG (TI-RADS)",
        "Tarama Raporlarını Okuma · Malignite Riski · Biyopsi Kararı",
        "BI-RADS 0: Ek Tetkik · 1-2: Rutin · 3: 6 Ay Takip · 4-5: BİYOPSİ!",
        TopicVisual::VaccineScreen, 6,
        {
            "BI-RADS 0 (Yetersiz — Ek USG/grafi gerekir) · BI-RADS 1 (Tamamen normal) · BI-RADS 2 (Kesin benign: kalsifiye fibroadenom/kist -> rutin 2 yıllık tarama!).",
            "BI-RADS 3 (Muhtemelen benign, <%2 malignite -> 6 ay sonra kontrol!) · BI-RADS 4 (Şüpheli, %2-95 -> BİYOPSİ!) · BI-RADS 5 (>%95 malign -> Kesin biyopsi!) · BI-RADS 6 (Kanıtlı kanser).",
            "Mamografi vs. Meme USG: <35-40 yaş yoğun memede ilk seçenek Meme USG; ≥40 yaş tarama ve mikrokalsifikasyonlarda altın standart Mamografidir!",
            "Tiroid USG Malignite Kırmızı Bayrakları: Belirgin hipoekojen solid nodül, dikey/uzun şekil ('taller-than-wide'), düzensiz/spiküle sınır, noktasal mikrokalsifikasyon!",
            "TI-RADS 1-2 (Benign — biyopsi yok) · TI-RADS 3 (≥2.5 cm İİAB) · TI-RADS 4 (≥1.5 cm İİAB) · TI-RADS 5 (Yüksek şüphe — ≥1.0 cm İİAB biyopsi!).",
            "Tiroid Nodülünde İlk 2 Tetkik: Her palpabl nodülde önce SERUM TSH + TİROİD USG istenir! TSH baskılıysa (sıcak nodül) sintigrafi çek (sıcak nodüller neredeyse daima benigndir!)."
        }
    },
    {
        143, SkillGroup::Imaging, "KONTRAST", "Kontrast Güvenliği, CIN & Gebelikte Radyoloji",
        "eGFR <30 · Metformin Kuralı · Gebelik Doz Eşiği (<50 mGy)",
        "GEBELİKTE HAYAT KURTARICI BT (PE/Travma/İnme) ASLA GECİKTİRİLMEZ (<50 mGy Güvenli!)!",
        TopicVisual::DecontamFlow, 6,
        {
            "İyotlu IV Kontrast (BT) & Böbrek: eGFR ≥45 güvenlidir; eGFR <30 (veya ABY) yüksek risk -> En etkili koruma işlem öncesi/sonrası IV %0.9 SF hidrasyonudur (NAC/NaHCO3 üstün değil!).",
            "Metformin Kuralı: eGFR ≥30 ise kontrast sonrası kesmeye gerek yok; eGFR <30 veya ABY gelişirse laktik asidoz riski nedeniyle 48 saat kes ve kreatinin kontrol et!",
            "Kontrast Alerjisi: 'Deniz ürünü/kabuklu alerjisi' kontrast kontrendikasyonu DEĞİLDİR! Önceki orta-ağır kontrast anafilaksisinde premedikasyon (Steroid + H1) veya alternatif (MR/USG).",
            "Gadolinyum (MR Kontrastı): Ağır KBY (eGFR <30) hastalarında eski lineer ajanlarla Nefrojenik Sistemik Fibrozis (NSF) riski -> Yalnızca yeni makrosiklik grup II ajan kullan!",
            "Gebelikte Görüntüleme: 1. Tercih USG ve Kontrastsız MR (iyonizan yok!). Fetal deterministik hasar eşiği ~50-100 mGy'dir; 1 PAAC (~0.01 mGy) ve 1 BTPA (<1 mGy) bu eşiğin çok altındadır!",
            "Emzirme Kuralı: İyotlu BT kontrastı ve Gadolinyum anne sütüne <%1 geçer ve bebek bağırsağından neredeyse emilmez -> Emzirmeyi kesmeye gerek YOKTUR!"
        }
    },
    {
        144, SkillGroup::Imaging, "SEÇİM", "Akılcı Görüntüleme: Hangi Hastaya Hangi Tetkik?",
        "Altın Standart Hızlı Eşleştirme · Gereksiz BT'den Kaçın",
        "KURAL: İlk Basamakta Radyasyonsuz USG/Klinik Kural; Akut Kanama/Travmada BT; Kordda MR!",
        TopicVisual::CognitiveBias, 6,
        {
            "Nöroloji: Akut kafa travması/SAK/inme kanama dışlama -> Kontrastsız Beyin BT · Erken iskemik inme/Kauda ekina/Epidural apse/MS/SVT -> Beyin/Omurga MR!",
            "Toraks: Pnömoni/KKY/Pnx tarama -> PA Akciğer Grafisi · Pulmoner Emboli -> BTPA · Aort Diseksiyonu -> Kontrastlı Torakoabdominal BT Anjiyo!",
            "Batın: Safra taşı/Kolesistit, Gebe/Çocuk apandisit, Hidronefroz, AAA -> İlk seçenek USG · Erişkin apandisit/Divertikülit/Pankreatit komplikasyonu -> Kontrastlı Batın BT!",
            "Böbrek Taşı: Kontrastsız Taş Protokolü Batın BT (gebede ve çocukta önce Renal USG!) · İçi boş organ perforasyonu -> Ayakta PAAC / Sol Lateral Dekübit (kesin: Batın BT).",
            "Damar & Ekstremite: DVT -> Venöz Kompresyon Doppler USG · Kırık/çıkık -> 2 yönlü X-Ray (Ottawa/Kanada/NEXUS/PECARN ile gereksiz radyasyonu önle!).",
            "Gereksiz Tetkik Uyarısı: Kırmızı bayraksız <6 hafta mekanik bel ağrısında, basit viral sinüzitte ve PECARN=0 çocukta radyolojik görüntüleme İSTENMEZ!"
        }
    },
    {
        145, SkillGroup::Labs, "HEMOGRAM", "Tam Kan Sayımı (Hemogram) & Periferik Yayma",
        "Hb · MCV · WBC/Formül · Trombosit · Retikülosit · Yayma",
        "PANİK: Hb <7 · Trombosit <20.000 (Spontan Kanama) · ANC <500 (Nötropenik Ateş)!",
        TopicVisual::LabPanel, 6,
        {
            "Hemoglobin (Hb): Erkek 13.5-17.5 · Kadın 12.0-15.5 g/dL (Hct ~3×Hb). MCV: 80-100 fL (<80 mikrositer: Demir/Talasemi; >100 makrositer: B12/Folat/Alkol/Hipotiroidi).",
            "Lökosit (WBC): 4.000-11.000/mm^3. Nötrofili + Sola Kayma (>%10 bant) = Bakteriyel sepsis · Lenfositoz = Viral/KLL · Eozinofili = Alerji/Parazit/İlaç · ANC <500 = Acil Nötropeni!",
            "Trombosit (PLT): 150.000-450.000/mm^3 (<50.000 kanama/işlem riski, <20.000 spontan kanama!). İzole düşükse önce EDTA'ya bağlı PSÖDOTROMBOSİTOPENİ'yi periferik yaymayla dışla!",
            "Retikülosit (%0.5-2.0): Yüksek (>%2) = Kemik iliği çalışıyor (Kanama/Hemoliz) · Düşük = Üretim yetersizliği (Demir/B12 eksikliği, aplastik anemi, KBY!).",
            "Periferik Yayma İmzaları: Şistosit (parçalanmış RBC -> TTP/HÜS/DİK!) · Hipersegmente nötrofil (B12/Folat) · Hedef hücre (Talasemi/KC) · Blast (Akut Lösemi -> Acil Hematoloji!).",
            "RDW (11.5-14.5%): Demir eksikliğinde RDW YÜKSEKTİR; Talasemi taşıyıcılığında RDW NORMALDİR (Mentzer İndeksi MCV/RBC <13 = Talasemi!)."
        }
    },
    {
        146, SkillGroup::Labs, "ELEKTROL", "Elektrolitler: Na · K · Cl · Ca · Mg · Fosfor",
        "Normal Sınırlar · Panik Eşikler · EKG & Nörolojik Bulgular",
        "PANİK: K+ >6.0 veya <2.5 (EKG!) · Na+ <120 (Nöbet!) · Ca++ <7 veya >13!",
        TopicVisual::LabPanel, 6,
        {
            "Sodyum (Na+): 135-145 mEq/L. <125 konfüzyon/nöbet (kronikte maks 6-8 mEq/24s düzelt -> ODS!). Hiperglisemide Katz düzeltmesi: Her +100 glukoz için Na'ya +1.6 ekle!",
            "Potasyum (K+): 3.5-5.0 mEq/L. >5.5 Hiperkalemi (Sivri T -> Geniş QRS -> VF! Turnike/hemoliz yalancı yüksekliğine dikkat!). <3.5 Hipokalemi (Düz T + U dalgası + TdP!).",
            "Kalsiyum (Total 8.5-10.5 mg/dL · İyonize 1.1-1.3 mmol/L): Düzeltilmiş Ca = Ca + 0.8×(4 - Albümin)! Hipokalsemi = Uzun QT + Chvostek/Trousseau; Hiperkalsemi = Kısa QT!",
            "Magnezyum (Mg++): 1.7-2.4 mg/dL. Düşük Mg++ varsa DİRENÇLİ HİPOKALEMİ ve HİPOKALSEMİ düzelmez; Torsades de Pointes riski artar!",
            "Fosfor (PO4): 2.5-4.5 mg/dL. Ağır hipofosfatemi (<1.0 -> Refeeding/DKA/Alkol) kas güçsüzlüğü, solunum yetmezliği ve hemoliz yapar; KBY/Crush/Tümör liziste yükselir!",
            "Klor (Cl-): 98-106 mEq/L. Kusmada hipokloremik alkaloz; ishal ve aşırı %0.9 SF yüklemesinde hiperkloremik normal anyon açıklı asidoz (NAGMA)!"
        }
    },
    {
        147, SkillGroup::Labs, "BÖBREK", "Böbrek Paneli: Üre · Kreatinin · eGFR · FENa",
        "Prerenal vs. İntrinsik ATN · KDIGO ABY & KBY Evreleri",
        "BUN/Kr >20 + FENa <%1 = PRERENAL (Sıvı!) · FENa >%2 = İNTRİNSİK ATN!",
        TopicVisual::NephronMap, 6,
        {
            "Normal Değerler: Kreatinin 0.6-1.2 mg/dL (kas kütlesine bağlıdır — yaşlıda 1.2 bile düşük GFR olabilir!) · BUN 7-20 mg/dL (Üre 15-45) · eGFR ≥90 mL/dk.",
            "KDIGO ABY Tanımı: 48 saatte Kreatinin ≥0.3 mg/dL artışı VEYA 7 günde bazalin ≥1.5 katı VEYA 6 saat boyunca idrar <0.5 mL/kg/saat!",
            "Prerenal vs. ATN: Prerenal (BUN/Kr >20, İdrar Na <20, FENa <%1, İdrar Ozmolalite >500) · ATN (BUN/Kr <15, İdrar Na >40, FENa >%2, çamurlu kahverengi silendir!).",
            "Diüretik Tuzağı: Hasta Furosemid aldıysa FENa yanıltıcı yüksek çıkar -> yerine FEÜre (<%35 prerenal) kullan!",
            "KBY Evreleri (eGFR): Evre 1 (≥90+hasar) · Evre 2 (60-89) · Evre 3 (30-59 -> ilaç doz ayarı!) · Evre 4 (15-29 -> Metformin/NSAİİ/Kontrast yasak!) · Evre 5 (<15 -> Diyaliz).",
            "Üst GİS Kanama İpucu: Kreatinin normalken BUN'un orantısız yükselmesi (BUN/Kr >30) bağırsakta sindirilen kan proteini (Üst GİS kanama!) göstergesidir!"
        }
    },
    {
        148, SkillGroup::Labs, "KARACİĞER", "Karaciğer Paneli: AST · ALT · ALP · GGT · Bil · Alb",
        "Hepatoselüler vs. Kolestatik · Ritis Oranı · Sentetik Fonksiyon",
        "GERÇEK KC YETMEZLİĞİ ENZİMLE DEĞİL INR (PT) VE ALBÜMİNLE ÖLÇÜLÜR!",
        TopicVisual::LabPanel, 6,
        {
            "Normal Değerler: AST 10-40 · ALT 7-45 · ALP 40-130 · GGT 8-60 U/L · Total Bilirubin <1.2 (Direkt <0.3) · Albümin 3.5-5.0 g/dL.",
            "Hepatoselüler Hasar (AST/ALT ↑↑): >1000 U/L = 3 Büyük Neden -> İskemik hepatit ('Şok karaciğeri'), Parasetamol/Toksin veya Akut Viral Hepatit!",
            "AST / ALT Oranı (De Ritis): ALT karaciğere daha özgüldür. AST/ALT >2 (ve genellikle <300 U/L) + GGT↑ + MCV↑ = ALKOLİK KARACİĞER! (AST izole yüksekse CK bak -> Kas/MI!).",
            "Kolestatik Patern (ALP + GGT ↑↑ + Direkt Bilirubin ↑): Safra yolu tıkanıklığı (taş/tümör), primer biliyer kolanjit, ilaç. ALP yüksek ama GGT NORMAL = Kemik (büyüme/Paget/metastaz) veya Plasenta!",
            "Sentetik Fonksiyon (Gerçek Karaciğer Rezervi): Akut yetmezlikte en erken bozulan PT/INR (Faktör VII yarı ömrü 6 saat!), kronik sirozda Albümin düşüşü (yarı ömür 20 gün)!",
            "Amonyak (NH3): Rutin ensefalopati tanısı koymak için şart değildir (sirozda klinik tanıdır); ancak normal amonyak hepatik ensefalopatiyi sorgulatır (Valproat toksisitesinde bak!)."
        }
    },
    {
        149, SkillGroup::Labs, "KOAGÜL.", "Koagülasyon Paneli: PT/INR · aPTT · Fibrinojen · D-Dimer",
        "Karışım Testi · DİK Skorlama · Antikoagülan Takibi",
        "DİK İMZASI: PT↑ + aPTT↑ + Trombosit↓ + Fibrinojen↓ + D-Dimer ↑↑↑!",
        TopicVisual::LabPanel, 6,
        {
            "PT (11-13.5 sn) & INR (0.8-1.2): Ekstrinsik yol (F-VII) -> Varfarin (hedef INR 2.0-3.0; mekanik kapak 2.5-3.5), Karaciğer yetmezliği ve K vitamini eksikliğinde uzar!",
            "aPTT (25-35 sn): İntrinsik yol (VIII, IX, XI, XII) -> UFH Heparin takibi, Hemofili A/B, vWH ve Lupus Antikoagülanında (pıhtı yapar ama aPTT uzar!) uzar.",
            "Karışım (Mixing) Testi: Hasta plazması + 1:1 normal plazma -> Düzeliyorsa FAKTÖR EKSİKLİĞİ (Hemofili); düzelmiyorsa İNHİBİTÖR (Antikor / Lupus Antikoagülanı)!",
            "Fibrinojen (200-400 mg/dL): Akut faz reaktanıdır (normalde enfeksiyonda yükselir!); sepsis/travma/PPK'da <150-200'e düşmesi tüketim koagülopatisini (DİK!) kanıtlar -> Kriyopresipitat!",
            "D-Dimer (<500 ng/mL; >50 yaşta Yaş × 10!): Fibrin yıkım ürünü — DUYARLILIĞI >%95 (negatifse düşük riskte PE/DVT/Diseksiyon dışlar!), ama özgüllüğü düşüktür (enfeksiyon/gebe/cerrahi yükseltir!).",
            "Kanama Zamanı / PFA-100: Trombosit sayı/fonksiyon (Aspirin, üremi, vWH) bozukluğunda uzar; normal PT + normal aPTT + mukokutanöz kanama = Trombosit/vWH sorunu!"
        }
    },
    {
        150, SkillGroup::Labs, "KARD/KAS", "Kardiyak & Kas Belirteçleri: Troponin · BNP · CK · Lipaz",
        "hs-Troponin Kinetiği · BNP · Rabdomiyoliz · Pankreatit",
        "PANKREATİTTE LİPAZ (>3×) AMİLAZDAN DAHA ÖZGÜL VE DAHA UZUN SÜRE YÜKSEKTİR!",
        TopicVisual::LabPanel, 6,
        {
            "hs-Troponin I/T (99. persantil üstü): Miyokard hasarının altın standardı! 1-3 saatte yükselir, 12-24 saatte pik, 7-14 gün yüksek kalır -> Akut MI için 0-1/3. saat DİNAMİK DEĞİŞİM (>%20) şart!",
            "Tip 1 MI vs. Tip 2 Hasar: Troponin yalnız MI'da değil; PE, miyokardit, sepsis, taşiaritmi, KKY, ağır anemi ve KBY'de de yükselir -> Daima klinik ve seri EKG ile yorumla!",
            "BNP (<100 pg/mL) / NT-proBNP (<300 pg/mL): Ventrikül gerilmesi -> Nefes darlığında KKY'yi KOAH/astımdan ayırır (negatifse akut KKY çok düşük; obezitede yalancı düşük, KBY'de yüksek!).",
            "CK (Kreatin Kinaz: 30-200 U/L): >5× (genelde >1000-5000 U/L) + çay rengi idrar + TİT kan(+) eritrosit(-) = RABDOMİYOLİZ (Crush, statin, NMS, nöbet, ağır efor!).",
            "Lipaz vs. Amilaz: Akut pankreatit tanısı için Lipaz >3× normal üst sınır (Amilaz tükrük bezi/ektopik/barsak iskemisinde de yükselir ve erken düşer -> Lipaz altın standart!).",
            "LDH (120-240 U/L): Hücre yıkımı göstergesi — Hemoliz (+ Haptoglobin↓ + İndirekt Bil↑), Plevral eksüda (Light!), Lenfoma/Tümör lizis ve Pneumocystis (PCP) pnömonisinde yükselir."
        }
    },
    {
        151, SkillGroup::Labs, "ENF.LAB", "Enfeksiyon & İnflamasyon: CRP · Prokalsitonin · ESR",
        "Bakteriyel vs. Viral · Akut Faz Reaktanları · Kan Kültürü",
        "PROKALSİTONİN (<0.25) = Düşük Bakteriyel Risk · (>2.0) = Ağır Bakteriyel Sepsis!",
        TopicVisual::LabPanel, 6,
        {
            "CRP (<5 mg/L): Karaciğerden IL-6 uyarısıyla 6-12 saatte yükselir; yarı ömrü ~19 saat olduğu için enfeksiyon ve tedavi yanıtının takibinde ESR'den çok daha hızlıdır!",
            "Prokalsitonin (PCT <0.1 ng/mL): Bakteriyel endotoksinle 3-6 saatte yükselir, viral enfeksiyonlarda (IFN-gama ile) baskılanır! Sepsis şiddeti ve antibiyotik kesme kararında çok değerlidir.",
            "ESR / Sedimantasyon (E: Yaş/2 · K: [Yaş+10]/2 mm/sa): Yavaş yükselir, yavaş düşer! >100 mm/sa = Temporal Arterit / PMR, Multipl Miyelom, Osteomiyelit, Endokardit, TB, Malignite!",
            "Ferritin (30-300 ng/mL): Pozitif akut faz reaktanıdır! <30 kesin demir eksikliği (inflamasyonda <100 bile eksiklik olabilir!); >10.000 = Makrofaj Aktivasyon (HLH) / Erişkin Still!",
            "Kan Kültürü Altın Kuralı: Antibiyotik başlamadan ÖNCE, 2 ayrı venöz giriş yerinden (2 set = 4 şişe, aerob+anaerob, şişe başı 10 mL) klorheksidinle antisepsi sonrası al!",
            "Negatif Akut Faz Reaktanı: Albümin ve Transferrin ağır inflamasyon/sepsiste düşer (bu yüzden akut hastalıkta Albümin beslenme göstergesi olarak tek başına kullanılmaz!)."
        }
    },
    {
        152, SkillGroup::Labs, "ENDO/LİP", "Endokrin & Lipid Paneli: Glukoz · HbA1c · TSH · LDL",
        "DM Tanı Eşikleri · Tiroid Paterni · Hedef LDL Değerleri",
        "DM TANI: AKŞ ≥126 · HbA1c ≥%6.5 · OGTT 2.sa ≥200 · Semptom + Rastgele ≥200!",
        TopicVisual::LabPanel, 6,
        {
            "Diyabet & Prediyabet: Normal AKŞ <100, HbA1c <%5.7 · Prediyabet: AKŞ 100-125, HbA1c %5.7-6.4 · Diyabet: AKŞ ≥126, HbA1c ≥%6.5 (2 ayrı test veya semptom + ≥200)!",
            "Tiroid (TSH: 0.4-4.0 mIU/L · sT4: 0.8-1.8 ng/dL): TSH↑ + sT4↓ = Primer Hipotiroidi · TSH↑ + sT4 N = Subklinik (TSH >10 veya gebede tedavi!) · TSH↓ + sT4↑ = Hipertiroidi!",
            "Lipid Hedefleri (LDL): Düşük risk <116 · Orta <100 · Yüksek risk (DM/KBY) <70 · Çok Yüksek Risk (Geçirilmiş MI/İnme/Stent) = LDL <55 mg/dL! Trigliserid >500-1000 = Akut Pankreatit riski!",
            "Kortizol (Sabah 08:00: 6-23 mcg/dL): <3 mcg/dL = Adrenal Yetmezlik · >18 mcg/dL = Yetmezliği dışlar! Cushing taraması: 1 mg gece Deksametazon supresyon testi / 24s idrar serbest kortizol.",
            "Vitamin D [25(OH)D]: Normal 30-80 ng/mL (<20 eksiklik -> yükleme + idame). Vitamin B12: Normal >300 pg/mL (<200 eksiklik -> nöropati/makrositoz; sınırda Metilmalonik asit↑!).",
            "Ürik Asit (3.5-7.0 mg/dL): Akut gut atağı sırasında serum ürik asit %40 hastada NORMAL çıkabilir -> Normal ürik asit gutu DIŞLAMAZ (kesin tanı eklem sıvısı kristali!)."
        }
    },
    {
        153, SkillGroup::Labs, "TİT", "Tam İdrar Tetkiki (TİT) & Mikroskopik Silendirler",
        "Dansite · Nitrit/Lökosit · Eritrosit · 5 Klasik Silendir",
        "ERİTROSİT SİLENDİRİ = Glomerülonefrit · LÖKOSİT SİLENDİRİ = Piyelonefrit · ÇAMURLU = ATN!",
        TopicVisual::NephronMap, 6,
        {
            "Dansite (1.005-1.030): <1.005 aşırı dilüe (DI/polidipsi); >1.025 konsantre (dehidratasyon/SIADH); sabit 1.010 (izostenüri) = KBY! pH: 4.5-8.0 (Tip 1 RTA'da daima >5.5!).",
            "İYE İpuçları: Lökosit Esteraz (Piyüri >5-10 WBC/BBA) + Nitrit (+) = Gram(-) Enterobacteriaceae (E. coli!). İkisi de negatifse İYE olasılığı çok düşüktür. (>5 yassı epitel = kontaminasyon!).",
            "Hematüri vs. Miyoglobinüri: Dipstik Kan(+) + Mikroskopide >3 RBC = Gerçek Hematüri (taş/İYE/tümör/GN) · Dipstik Kan(+) + Mikroskopide RBC YOK = Miyoglobinüri (Rabdomiyoliz!) veya Hemoliz!",
            "Glukozüri & Ketonüri: Kan şekeri >180 mg/dL'de glukoz çıkar (SGLT2i kullananlarda normal şekerde de çıkar!). Keton(+) = DKA, açlık, alkolik ketoasidoz veya izopropil alkol!",
            "5 Klasik Silendir: 1) Hiyalen (Normal/Dehidratasyon) · 2) Eritrosit + Dismorfik RBC (Glomerülonefrit!) · 3) Lökosit (Piyelonefrit/AIN!) · 4) Çamurlu Kahverengi Granüler (ATN!) · 5) Mumsu/Geniş (KBY!).",
            "Proteinüri: Spot idrar Protein/Kreatinin >3.5 g/gün (+ ödem + hipoalbüminemi + hiperlipidemi) = NEFROTİK SENDROM; DM'de erken tarama spot Albümin/Kreatinin (>30 mg/g)!"
        }
    },
    {
        154, SkillGroup::Labs, "AKG/LAKT", "Kan Gazı, Laktat & Co-Oksimetre Referansları",
        "Arteriyel vs. Venöz (VKG) · Baz Açığı · COHb & MetHb",
        "VKG vs. AKG: Venöz pH ~0.03 Düşük, HCO3 Neredeyse Aynı -> DKA/Asit-Bazda VKG Yeter!",
        TopicVisual::AbgMeter, 6,
        {
            "Normal AKG: pH 7.35-7.45 · PaCO2 35-45 mmHg · PaO2 80-100 mmHg · HCO3 22-26 mEq/L · Baz Fazlası (BE) -2 ile +2 · SaO2 ≥%95.",
            "Venöz Kan Gazı (VKG) Ne Zaman Yeterli? DKA, ishal, zehirlenme ve taramada VKG pH (~0.03-0.04 düşük), HCO3 ve Laktat güvenilirdir! PaO2 ve ağır şok/KOAH PaCO2 için AKG gerekir.",
            "Laktat (<2.0 mmol/L): 2-4 hipoperfüzyon uyarısı, ≥4 ağır sepsis/şok/mezenter iskemi/siyanür alarmı! (Metformin toksisitesi, karaciğer yetmezliği ve nöbet sonrası da artar!).",
            "Karboksihemoglobin (COHb): Sigara içmeyen <%2, içen <%5-10 · >%15-25 = Ağır CO Zehirlenmesi (parmak SpO2 yalancı normaldir -> %100 O2 / HBOT!).",
            "Methemoglobinemi (MetHb <%1.5 — Lokal anestezik Benzokain/Prilokain, Dapson, Nitrit!): ÇİKOLATA KAHVERENGİ KAN + SpO2 ~%85'e sabit + O2 ile düzelmez -> Antidot: IV Metilen Mavisi (1-2 mg/kg)!",
            "PaO2 / FiO2 Oranı (ARDS): Normal >400 · Hafif ARDS (200-300) · Orta ARDS (100-200) · Ağır ARDS (<100 mmHg -> Düşük tidal volüm 6 mL/kg + PEEP + Prone!)."
        }
    },
    {
        155, SkillGroup::Labs, "SIVILAR", "Vücut Sıvıları: BOS · Plevra · Asit · Eklem Sıvısı",
        "4 Kritik Sıvının Tek Bakışta Tanısal Eşikleri",
        "BOS Bakt.: PMN↑+Glukoz↓↓ · Plevra: Light · Asit: SAAG≥1.1 · Eklem: WBC >50.000 = Septik!",
        TopicVisual::LabPanel, 6,
        {
            "BOS (Lomber Ponksiyon — Normal: <5 lenfosit, Glukoz >2/3 serum, Protein <45 mg/dL, Basınç 10-20 cmH2O):",
            "• Bakteriyel Menenjit (PMN >1000, Glukoz <40, Protein >150) · Viral (Lenfosit 10-500, Glukoz NORMAL) · TB/Mantar (Lenfosit, Glukoz↓, Protein↑↑) · GBS (Hücre yok, Protein↑↑!).",
            "Plevral Sıvı (Light — 1 Kriter = EKSÜDA): Plevra/Serum Protein >0.5 · Plevra/Serum LDH >0.6 · Plevra LDH >2/3 normal serum üstü! (pH <7.20 veya pürülan = Ampiyem -> Göğüs Tüpü!).",
            "Asit Sıvısı: SAAG = Serum Alb - Asit Alb (≥1.1 = Portal HT/Siroz/KKY · <1.1 = Malignite/TB/Pankreatit). PMN ≥250/mm^3 = Spontan Bakteriyel Peritonit (IV Seftriakson + Albümin!).",
            "Sinoviyal (Eklem) Sıvısı: Normal (<200 WBC) · Non-inflamatuar/OA (<2.000) · İnflamatuar/Gut/RA (2.000-50.000) · SEPTİK ARTRİT (>50.000 WBC, >%75 PMN, Gram+ -> Acil drenaj + IV AB!).",
            "Kristaller: Gut (Negatif çift kırılımlı İĞNE monosodyum ürat) vs. Psödogut (Pozitif çift kırılımlı EŞKENAR DÖRTGEN kalsiyum pirofosfat) — ikisi de septik artrit ile birlikte olabilir!"
        }
    },
    {
        156, SkillGroup::Labs, "SEROLOJİ", "Seroloji, Hepatit Paneli, Gebelik & Otoantikorlar",
        "HBV 5 Durum · HIV/HCV · beta-hCG · ANA / RF / ANCA",
        "HBV: HBsAg(+) = Enfekte · Anti-HBs(+) Tek = Aşılı · Anti-HBc IgM(+) = AKUT!",
        TopicVisual::LabPanel, 6,
        {
            "Hepatit B Paneli: 1) Akut (HBsAg+, Anti-HBc IgM+) · 2) Pencere Dönemi (Yalnız Anti-HBc IgM+!) · 3) Kronik (>6 ay HBsAg+, Anti-HBc IgG+) · 4) Aşılı (Yalnız Anti-HBs+) · 5) Geçirilmiş Bağışık (Anti-HBs+, Anti-HBc IgG+).",
            "Hepatit C & HIV: Anti-HCV(+) ise aktif enfeksiyonu doğrulamak için HCV-RNA bak! HIV 4. nesil (Ag/Ab) p24 ile 2-4 haftada yakalar -> pozitifse HIV-RNA doğrulama.",
            "Gebelik (beta-hCG): İdrarda >25 mIU/mL'de pozitif; sağlıklı erken gebelikte 48 saatte ~%50-100 artar! TVUSG ayrım zonu >1500-2000 mIU/mL'de kese yoksa -> Ektopik Gebelik!",
            "Otoantikor Kilitleri: ANA (SLE tarama — çok duyarlı!) · Anti-dsDNA & Anti-Sm (SLE'ye çok özgül!) · Anti-CCP (RA'ya en özgül!) · Anti-Ro/La (Sjögren & yenidoğan kalp bloğu!).",
            "ANCA & Çölyak: c-ANCA/PR3 (GPA/Wegener) · p-ANCA/MPO (MPA/Churg-Strauss) · Çölyak tarama: Anti-doku transglutaminaz IgA (Anti-tTG IgA) + Total IgA (eksikliği dışla!).",
            "Tümör Belirteçleri (Tarama DEĞİL, Takip içindir!): PSA (Prostat — prostatit/BPH/tuşe de artırır), CA-125 (Over), CEA (Kolon), AFP (HCC/Germ hücre), CA 19-9 (Pankreas)."
        }
    }
}};

inline const SkillTopic& get_skill_topic(size_t idx) noexcept {
    return kSkillTopics[idx < kSkillTopicCount ? idx : 0u];
}

} // namespace acil3ds
