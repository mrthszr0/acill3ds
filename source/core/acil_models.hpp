#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace acil3ds {

inline constexpr uint32_t kSchemaVersion = 2;

enum class Urgency : uint8_t {
    Info     = 0,
    Caution  = 1,
    Critical = 2
};

// 12 Clinical Display Themes
enum class ThemeMode : uint8_t {
    IcuMonitor    = 0,
    PaperPink     = 1,
    ThermalOrange = 2,
    NihonGreen    = 3,
    CathLabCyan   = 4,
    ClinicLight   = 5,
    WarmCream     = 6,
    NightShift    = 7,
    PhilipsNavy   = 8,
    SchillerBlue  = 9,
    SakuraClinic  = 10,
    PureOled      = 11
};
inline constexpr uint8_t kThemeCount = 12;

enum class GridMode : uint8_t {
    Full1mm5mm = 0,
    Major5mm   = 1,
    Plain      = 2
};
inline constexpr uint8_t kGridModeCount = 3;

// 4 Clean Main Tabs: Klinik · Beceri · İlaç · Pratik
enum class MainTab : uint8_t {
    Clinic   = 0, // 67 Cards (6 Categories)
    Skills   = 1, // 56 Cards (4 Categories: Muayene · Girişim · Görüntüleme · Lab)
    Drugs    = 2, // 100 Drugs + 16 Recipes · Live AKG · 4 Calculators (14 Scores!)
    Practice = 3  // 4 Random-10 Exams (128 Qs) + 5 Interactive 3DS Simulations
};
inline constexpr int kMainTabCount = 4;

// Tab 1: Klinik (6 Categories = 67 Cards)
enum class ClinicGroup : uint8_t {
    Complaints = 0, // 1. Acil Şikayetler (14)
    Trauma     = 1, // 2. Travma & TYD (10)
    Tox        = 2, // 3. Zehir & Çevre (13)
    Internal   = 3, // 4. Dahiliye & Poliklinik / UÇEP (12)
    Physiology = 4, // 5. Tüm Genel Fizyolojiler (10)
    Ucep       = 5  // 6. UÇEP 2020 & Mevzuat (8)
};
inline constexpr int kClinicGroupCount = 6;

inline const char* clinic_group_name_tr(ClinicGroup g) noexcept {
    static constexpr const char* kN[kClinicGroupCount] = {
        "Acil Şikayet (14)", "Travma & TYD (10)", "Zehir & Çevre (13)",
        "Dahiliye/Poli (12)", "Genel Fizyoloji (10)", "UÇEP & Mevzuat (8)"
    };
    return kN[static_cast<uint8_t>(g) % kClinicGroupCount];
}

// Tab 2: Beceri (4 Categories = 56 Cards)
enum class SkillGroup : uint8_t {
    Exam       = 0, // 1. Fizik Muayene - Bates Tam (22)
    Procedures = 1, // 2. Temel Girişimler - UÇEP (10)
    Imaging    = 2, // 3. Tüm Görüntüleme Yöntemleri (12)
    Labs       = 3  // 4. Tüm Lab Değerleri & Normal Sınırlar (12)
};
inline constexpr int kSkillGroupCount = 4;

inline const char* skill_group_name_tr(SkillGroup g) noexcept {
    static constexpr const char* kN[kSkillGroupCount] = {
        "Muayene", "Girişim", "Görüntü", "Lab Değ."
    };
    return kN[static_cast<uint8_t>(g) % kSkillGroupCount];
}

// Tab 3: İlaç & Reçete (11 Categories = 100 Drugs + 16 Ready Prescriptions = 116 Cards!)
enum class DrugCategory : uint8_t {
    Analgesic   = 0,  // Analjezik & NSAİİ
    Antibiotic  = 1,  // Antibiyotikler
    Respiratory = 2,  // Solunum & Alerji
    GiAntiemetic= 3,  // GİS & Antiemetik
    Cardiac     = 4,  // Kardiyak & HT
    EndoMetab   = 5,  // Endokrin, DM & Sıvı
    NeuroPsych  = 6,  // Nöro & Psikiyatri
    DermEntEye  = 7,  // Derma, KBB & Göz
    PedsVit     = 8,  // Pediatri & Vitamin
    Antidotes   = 9,  // Toksikoloji Antidot
    Recipes     = 10  // 16 Hazır Reçete
};
inline constexpr int kDrugCatCount = 11;

inline const char* drug_cat_name_tr(DrugCategory c) noexcept {
    static constexpr const char* kN[kDrugCatCount] = {
        "Analjezik", "Antibiyotik", "Solunum/Alerj", "GİS/Antiem.",
        "Kardiyak/HT", "Endo/DM/Sıvı", "Nöro/Psik.", "Derm/KBB/Göz",
        "Pedi/Vit.", "Antidotlar", "Reçeteler (16)"
    };
    return kN[static_cast<uint8_t>(c) % kDrugCatCount];
}

// 21 Topic-Matched Top-Screen Schematic Diagrams!
enum class TopicVisual : uint8_t {
    AbcdeFlow      = 0,  // xABCDE Primary Survey Live Flow
    ShockVital     = 1,  // Live Vital Monitor (TA/HR/SpO2/RR)
    BrainCt        = 2,  // Brain CT: Epidural (Lens) vs Subdural (Crescent) vs SAH
    ChestXrayPnx   = 3,  // PA CXR: Tension Pnx / Pleural Effusion / Pneumonia
    AbdomenXray    = 4,  // Upright Abdomen X-Ray: Free Air + Air-Fluid Levels
    Abdomen9Quad   = 5,  // 9-Quadrant Acute Abdomen Map
    LungAuscult    = 6,  // Anterior/Posterior Lung Auscultation Foci
    PupilToxidrome = 7,  // Dual Eyes Pupil Reflex + Toxidrome Vital Summary
    EfastPocus     = 8,  // eFAST 4+1 Ultrasound Windows
    BurnRule9      = 9,  // Rule of 9s Adult/Peds Body Surface Diagram
    NeuroExam      = 10, // Cranial Nerves / Motor UMN vs LMN / DTR Map
    MskOrtho       = 11, // Ortho Fracture / Nerve Palsy / Compartment Schematic
    ProcedureMap   = 12, // Airway / Needle Decompression / Chest Tube / IM Map
    AbgMeter       = 13, // Live Acid-Base pH & Anion Gap Scale
    DecontamFlow   = 14, // Toxicology General Approach & Charcoal Window
    CognitiveBias  = 15, // 3-Layer Can't-Miss Pyramid & Diagnostic Safety
    O2HbCurve      = 16, // NEW: O2-Hb Dissociation Curve (Bohr / Haldane Shifts)
    NephronMap     = 17, // NEW: Nephron Segments & Diuretic / Electrolyte Sites
    MriSeqs        = 18, // NEW: MRI Sequence Comparison (T1 · T2 · FLAIR · DWI)
    LabPanel       = 19, // NEW: Normal Lab Reference Ranges & Panic Thresholds
    VaccineScreen  = 20  // NEW: UCEP National Vaccination & Cancer Screening Timeline
};

enum class LungSoundKind : uint8_t {
    NormalVesicular = 0,
    FineCrackles    = 1,
    CoarseCrackles  = 2,
    ExpWheezing     = 3,
    InspStridor     = 4,
    DiminishedPnx   = 5
};
inline constexpr int kLungSoundCount = 6;

// Live ABG / Acid-Base Simulator State
struct AbgState {
    int   preset_idx = 0;
    float ph         = 7.40f;
    int   pco2       = 40;
    int   hco3       = 24;
    int   na         = 140;
    int   cl         = 104;
    float albumin    = 4.0f;
};

struct AbgAnalysis {
    const char* primary_tr;
    const char* comp_tr;
    const char* ag_tr;
    const char* etiology_tr;
    float       ag_raw;
    float       ag_corr;
    float       winters_lo;
    float       winters_hi;
    Urgency     urgency;
};

// Burn & Fluid Calculator State
struct BurnFluidState {
    int     weight_kg   = 70;
    uint8_t region_mask = 0x06u;
    bool    pediatric   = false;
};

struct BurnFluidResult {
    int tbsa_pct;
    int parkland_total_ml;
    int first_8h_ml;
    int next_16h_ml;
    int first_8h_rate;
    int hs_daily_ml;
    int hs_hourly_ml;
    int nice_daily_ml;
};

// Weight-Based Emergency Dose & Dilution Calculator State
struct DoseCalcState {
    int weight_kg = 70;
    int drug_idx  = 0;
    int amp_mg    = 100;
    int dil_ml    = 10;
};

// NEW: 5-in-1 General Medicine Clinical Calculator (Corr Ca, Corr Na, eGFR, BMI, MAP)
struct GeneralCalcState {
    int   calc_mode  = 0;     // 0=Düz.Ca, 1=Düz.Na, 2=eGFR (CG), 3=VKİ (BMI), 4=MAP
    // Corr Ca: Ca (mg/dL), Albumin (g/dL)
    float ca_mgdl    = 7.6f;
    float alb_gdl    = 2.5f;
    // Corr Na: Na (mEq/L), Glucose (mg/dL)
    int   na_meq     = 130;
    int   glu_mgdl   = 450;
    // Cockcroft-Gault eGFR: Age, Weight, Creatinine, Female
    int   age_yr     = 65;
    int   weight_kg  = 70;
    float cr_mgdl    = 1.4f;
    bool  female     = false;
    // BMI: Height (cm), Weight (kg)
    int   height_cm  = 172;
    // MAP: SBP, DBP
    int   sbp        = 110;
    int   dbp        = 70;
};

struct GeneralCalcResult {
    const char* title;
    const char* formula;
    const char* interp;
    float       value;
    const char* unit;
    Urgency     urgency;
};

struct AppConfig {
    uint32_t  schema_version = kSchemaVersion;
    ThemeMode theme          = ThemeMode::ClinicLight;
    GridMode  grid_mode      = GridMode::Major5mm;
    bool      sound_enabled  = true;
    bool      depth_3d       = false;
};

struct UserStats {
    uint32_t total_answered  = 0;
    uint32_t total_correct   = 0;
    uint32_t current_streak  = 0;
    uint32_t best_streak     = 0;
    uint32_t sim_completed   = 0;
    std::vector<uint16_t> fav_drugs;

    bool is_fav_drug(uint16_t id) const noexcept {
        for (uint16_t x : fav_drugs) if (x == id) return true;
        return false;
    }
    void toggle_fav_drug(uint16_t id) {
        for (size_t i = 0; i < fav_drugs.size(); ++i) {
            if (fav_drugs[i] == id) { fav_drugs.erase(fav_drugs.begin() + static_cast<std::ptrdiff_t>(i)); return; }
        }
        fav_drugs.push_back(id);
    }
    void record_answer(bool ok) {
        ++total_answered;
        if (ok) {
            ++total_correct;
            ++current_streak;
            if (current_streak > best_streak) best_streak = current_streak;
        } else {
            current_streak = 0;
        }
    }
};

} // namespace acil3ds
