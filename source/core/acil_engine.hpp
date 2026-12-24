#pragma once

#include "acil_models.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>

namespace acil3ds {
namespace engine {

struct AbgPresetDef {
    const char* name;
    float       ph;
    int         pco2;
    int         hco3;
    int         na;
    int         cl;
    float       albumin;
};

inline constexpr int kAbgPresetCount = 8;

inline constexpr std::array<AbgPresetDef, kAbgPresetCount> kAbgPresets = {{
    {"Normal AKG",               7.40f, 40, 24, 140, 104, 4.0f},
    {"DKA (Yüksek AG Asidoz)",   7.14f, 22,  8, 136,  98, 4.0f},
    {"Salisilat (Mikst Bozuk.)", 7.46f, 20, 14, 140, 104, 4.0f},
    {"İshal (Normal AG Asidoz)", 7.26f, 28, 13, 138, 115, 4.0f},
    {"KOAH Alevl. (Kr. Resp.)",  7.31f, 66, 33, 140,  96, 4.0f},
    {"Opioid (Akut Resp. Asid.)",7.18f, 70, 25, 140, 103, 4.0f},
    {"Kusma (Metab. Alkaloz)",   7.52f, 48, 38, 136,  86, 4.0f},
    {"Metanol (Ağır HAGMA)",     7.06f, 18,  5, 142, 102, 4.0f}
}};

inline void apply_abg_preset(AbgState& st, int idx) noexcept {
    int p = ((idx % kAbgPresetCount) + kAbgPresetCount) % kAbgPresetCount;
    st.preset_idx = p;
    st.ph         = kAbgPresets[static_cast<size_t>(p)].ph;
    st.pco2       = kAbgPresets[static_cast<size_t>(p)].pco2;
    st.hco3       = kAbgPresets[static_cast<size_t>(p)].hco3;
    st.na         = kAbgPresets[static_cast<size_t>(p)].na;
    st.cl         = kAbgPresets[static_cast<size_t>(p)].cl;
    st.albumin    = kAbgPresets[static_cast<size_t>(p)].albumin;
}

inline AbgAnalysis analyze_abg(const AbgState& st) noexcept {
    AbgAnalysis out{};
    out.ag_raw  = static_cast<float>(st.na - (st.cl + st.hco3));
    out.ag_corr = out.ag_raw + 2.5f * (4.0f - st.albumin);

    // Winters Formula for Metabolic Acidosis: expected pCO2 = 1.5*HCO3 + 8 (+/- 2)
    float w_mid = 1.5f * static_cast<float>(st.hco3) + 8.0f;
    out.winters_lo = w_mid - 2.0f;
    out.winters_hi = w_mid + 2.0f;

    bool high_ag = (out.ag_corr > 12.5f);
    out.ag_tr = high_ag ? "YÜKSEK ANYON AÇIĞI (>12 — GOLDMARK!)"
                        : "Normal Anyon Açığı (≤12 — HARD-UP)";

    if (st.ph >= 7.35f && st.ph <= 7.45f) {
        if (high_ag) {
            out.primary_tr  = "Kompanze / Mikst HAGMA (pH Normal!)";
            out.comp_tr     = "pH normal ama AG >12 -> Gizli metabolik asidoz + alkaloz!";
            out.etiology_tr = "Salisilat, DKA+kusma veya sepsis + respiratuvar alkaloz ara!";
            out.urgency     = Urgency::Caution;
        } else if (st.pco2 > 45 || st.hco3 > 26 || st.pco2 < 35 || st.hco3 < 22) {
            out.primary_tr  = "Tam Kompanze / Mikst Bozukluk";
            out.comp_tr     = "pH normal sınırlarda fakat pCO2/HCO3 sapmış!";
            out.etiology_tr = "Kronik KOAH kompanzasyonu veya eşzamanlı iki zıt süreç.";
            out.urgency     = Urgency::Caution;
        } else {
            out.primary_tr  = "Normal Asit-Baz Dengesi";
            out.comp_tr     = "pH 7.35-7.45 · pCO2 35-45 · HCO3 22-26";
            out.etiology_tr = "Fizyolojik aralıkta arteriyel kan gazı.";
            out.urgency     = Urgency::Info;
        }
        return out;
    }

    if (st.ph < 7.35f) {
        // Acidemia
        out.urgency = (st.ph < 7.20f) ? Urgency::Critical : Urgency::Caution;
        if (st.hco3 < 22 && st.pco2 <= 45) {
            out.primary_tr = high_ag ? "Yüksek AG Metabolik Asidoz (HAGMA)"
                                     : "Normal AG Metabolik Asidoz (NAGMA)";
            if (static_cast<float>(st.pco2) < out.winters_lo)
                out.comp_tr = "Winters: Ek Respiratuvar Alkaloz var (Salisilat/Sepsis)!";
            else if (static_cast<float>(st.pco2) > out.winters_hi)
                out.comp_tr = "Winters: Yetersiz kompanzasyon -> Ek Resp. Asidoz (Yorulma)!";
            else
                out.comp_tr = "Winters: Uygun solunumsal kompanzasyon (pCO2 beklenen aralıkta).";

            out.etiology_tr = high_ag
                ? "GOLDMARK: Glikol, Oksoprolin, L-Laktat, D-Laktat, Metanol, Aspirin, Renal, Ketoasidoz!"
                : "İshal, RTA (Tip 1/2/4), aşırı %0.9 SF yüklemesi, üreterosigmoidostomi.";
        } else if (st.pco2 > 45 && st.hco3 >= 22) {
            bool chronic = (st.hco3 >= 29);
            out.primary_tr  = chronic ? "Kronik Respiratuvar Asidoz" : "Akut Respiratuvar Asidoz";
            out.comp_tr     = chronic ? "Renal HCO3 tutulumu yüksek (3-5 günde gelişir)."
                                      : "Akut hipoventilasyon (HCO3 her 10 pCO2 için ~1 artar).";
            out.etiology_tr = chronic ? "KOAH alevlenmesi, obezite hipoventilasyonu, göğüs duvarı."
                                      : "Opioid/sedatif depresyonu, ağır astım, nöromüsküler yetmezlik!";
        } else {
            out.primary_tr  = "Mikst Metabolik + Respiratuvar Asidoz!";
            out.comp_tr     = "Hem HCO3 düşük hem pCO2 yüksek — ACİL hava yolu/resüsitasyon!";
            out.etiology_tr = "Kardiyak arrest, derin şok + solunum yorgunluğu, ağır pulmoner ödem!";
            out.urgency     = Urgency::Critical;
        }
        return out;
    }

    // Alkalemia (pH > 7.45)
    out.urgency = (st.ph > 7.55f) ? Urgency::Critical : Urgency::Caution;
    if (st.hco3 > 26) {
        out.primary_tr  = "Metabolik Alkaloz";
        float exp_co2 = 0.7f * static_cast<float>(st.hco3 - 24) + 40.0f;
        out.comp_tr     = (std::abs(static_cast<float>(st.pco2) - exp_co2) <= 5.0f)
                        ? "Uygun solunumsal kompanzasyon (hipoventilasyon)."
                        : "Ek respiratuvar bozukluk eşlik ediyor!";
        out.etiology_tr = "Kusma / NG drenaj (Cl duyarlı -> SF + KCl), diüretik, hiperaldosteronizm.";
    } else if (st.pco2 < 35) {
        out.primary_tr  = high_ag ? "Resp. Alkaloz + Yüksek AG Asidoz (Mikst!)" : "Respiratuvar Alkaloz";
        out.comp_tr     = high_ag ? "pH alkali ama AG >12 -> Salisilat veya erken Sepsis!"
                                  : "Hiperventilasyon kaynaklı pCO2 düşüşü.";
        out.etiology_tr = high_ag ? "Salisilat zehirlenmesi (klasik!), erken sepsis, karaciğer yetmezliği."
                                  : "Pulmoner emboli, ağrı/anksiyete, hipoksi, ateş, gebelik, salisilat.";
    } else {
        out.primary_tr  = "Mikst Alkaloz";
        out.comp_tr     = "Hem pCO2 düşük hem HCO3 yüksek!";
        out.etiology_tr = "Siroz + diüretik veya mekanik ventilatörde aşırı solutma.";
    }
    return out;
}

// Rule of 9s + Parkland + Holliday-Segar + NICE CG174 Fluid Calculator
inline BurnFluidResult compute_burn_fluids(const BurnFluidState& st) noexcept {
    BurnFluidResult r{};
    static constexpr int kAdultPct[8] = {9, 18, 18, 9, 9, 18, 18, 1};
    static constexpr int kPedsPct[8]  = {18, 18, 18, 9, 9, 14, 14, 0};
    int pct = 0;
    for (int i = 0; i < 8; ++i) {
        if ((st.region_mask & (1u << i)) != 0u) pct += st.pediatric ? kPedsPct[i] : kAdultPct[i];
    }
    r.tbsa_pct          = std::min(100, pct);
    r.parkland_total_ml = 4 * st.weight_kg * r.tbsa_pct;
    r.first_8h_ml       = r.parkland_total_ml / 2;
    r.next_16h_ml       = r.parkland_total_ml - r.first_8h_ml;
    r.first_8h_rate     = r.first_8h_ml / 8;

    // Holliday-Segar (100/50/20 mL/kg/day)
    int w = std::max(1, st.weight_kg);
    if (w <= 10)      r.hs_daily_ml = w * 100;
    else if (w <= 20) r.hs_daily_ml = 1000 + (w - 10) * 50;
    else              r.hs_daily_ml = 1500 + (w - 20) * 20;
    r.hs_hourly_ml = (r.hs_daily_ml + 12) / 24;

    // NICE CG174 Adult routine maintenance: 25-30 mL/kg/day (27.5 mL/kg midpoint)
    r.nice_daily_ml = (w * 28);
    return r;
}

// Weight-Based Emergency Drug Doses (Acilde 64 İlaç & Doz Rehberi)
struct WeightDrugDef {
    const char* name;
    const char* route;
    const char* rule;
    float       mg_per_kg;
    float       max_mg;
    const char* unit;
    const char* note;
};

inline constexpr int kWeightDrugCount = 8;

inline constexpr std::array<WeightDrugDef, kWeightDrugCount> kWeightDrugs = {{
    {"Adrenalin (Anafilaksi)", "IM (Uyluk Dış Yan)", "0.01 mg/kg (maks 0.5 mg)",    0.01f,  0.5f,  "mg", "1:1000 (1 mg/mL) ampulden sulandırmadan IM! 5 dk'da tekrar."},
    {"Adrenalin (Arrest)",     "IV / IO Hızlı Puşe", "0.01 mg/kg (erişkin 1 mg)",   0.01f,  1.0f,  "mg", "Her 3-5 dk'da tekrar; çocukta 0.1 mL/kg (1:10.000)."},
    {"Aktif Kömür",            "Oral / NG (1 saat)", "1 g/kg (maks 50-100 g)",      1.00f, 50.0f,  "g",  "Alkol, kostik, hidrokarbon, lityum ve metallerde ETKİSİZ!"},
    {"Parasetamol (IV/PO)",    "IV 15dk / Oral",     "15 mg/kg (maks 1000 mg)",    15.00f,1000.0f, "mg", "4-6 saatte bir (günlük maks 4 g; KC yetmezliğinde <2 g)."},
    {"Diazepam (Status)",      "IV Yavaş / Rektal",  "0.15-0.2 mg/kg (maks 10 mg)", 0.15f, 10.0f,  "mg", "5 dk sonra nöbet sürerse 1 kez tekrar; solunumu izle!"},
    {"Nalokson (Opioid)",      "IV / IM / IN",       "0.01 mg/kg (başl. 0.4 mg)",   0.01f,  0.4f,  "mg", "Hedef tam uyanma değil SOLUNUMUN geri dönmesidir (0.04-0.4mg)."},
    {"Furosemid (Lasix)",      "IV Yavaş Puşe",      "1 mg/kg (başl. 40-80 mg)",    1.00f, 80.0f,  "mg", "Akut akciğer ödeminde venodilatasyon + diürez; K+ izle!"},
    {"Bifazik Defib. (Ped.)",  "Ped / Kaşık Şok",    "İlk 2 J/kg -> sonra 4 J/kg",  2.00f,200.0f,  "J",  "Çocukta 2 J/kg -> 4 J/kg (maks 10 J/kg veya erişkin 200 J)."}
}};


// 5-in-1 General Medicine Clinical Calculator (Corrected Ca, Corrected Na, eGFR, BMI, MAP)
inline GeneralCalcResult compute_general_calc(const GeneralCalcState& st) noexcept {
    GeneralCalcResult r{};
    int m = ((st.calc_mode % 5) + 5) % 5;
    if (m == 0) { // Corrected Calcium
        r.title   = "Düzeltilmiş Kalsiyum";
        r.formula = "Ca + 0.8 × (4.0 - Albümin)";
        r.value   = st.ca_mgdl + 0.8f * (4.0f - st.alb_gdl);
        r.unit    = "mg/dL";
        if (r.value < 8.5f)       { r.interp = "Hipokalsemi (<8.5) -> QT uzar, tetani/Chvostek!"; r.urgency = (r.value < 7.5f) ? Urgency::Critical : Urgency::Caution; }
        else if (r.value > 10.5f) { r.interp = "Hiperkalsemi (>10.5) -> Kısa QT, SF + Kalsitonin!"; r.urgency = (r.value > 12.5f) ? Urgency::Critical : Urgency::Caution; }
        else                      { r.interp = "Normal Düzeltilmiş Ca (8.5 - 10.5 mg/dL)"; r.urgency = Urgency::Info; }
    } else if (m == 1) { // Corrected Sodium (Hyperglycemia)
        r.title   = "Düzeltilmiş Sodyum (Katz)";
        r.formula = "Na + 1.6 × ((Glukoz - 100) / 100)";
        float delta = std::max(0.0f, static_cast<float>(st.glu_mgdl - 100)) / 100.0f;
        r.value   = static_cast<float>(st.na_meq) + 1.6f * delta;
        r.unit    = "mEq/L";
        if (r.value < 135.0f)      { r.interp = "Gerçek Hiponatremi (<135) -> DKA'da %0.9 SF!"; r.urgency = (r.value < 125.0f) ? Urgency::Critical : Urgency::Caution; }
        else if (r.value > 145.0f) { r.interp = "Hipernatremi (>145) -> DKA'da %0.45 SF geç!"; r.urgency = (r.value > 155.0f) ? Urgency::Critical : Urgency::Caution; }
        else                       { r.interp = "Normal Düzeltilmiş Na (135 - 145 mEq/L)"; r.urgency = Urgency::Info; }
    } else if (m == 2) { // Cockcroft-Gault CrCl / eGFR
        r.title   = "Kreatinin Klirensi (C-G)";
        r.formula = "[(140 - Yaş) × kg / (72 × Kr)] × (0.85 K)";
        float cr = std::max(0.3f, st.cr_mgdl);
        float cg = (static_cast<float>(140 - st.age_yr) * static_cast<float>(st.weight_kg)) / (72.0f * cr);
        if (st.female) cg *= 0.85f;
        r.value   = std::max(1.0f, cg);
        r.unit    = "mL/dk";
        if (r.value < 30.0f)      { r.interp = "Evre 4-5 KBY (<30) -> Metformin/NSAİİ/Kontrast KAÇIN!"; r.urgency = Urgency::Critical; }
        else if (r.value < 60.0f) { r.interp = "Evre 3 KBY (30-59) -> Renal ilaç doz ayarı yap!"; r.urgency = Urgency::Caution; }
        else                      { r.interp = "Normal / Hafif Azalmış Klirens (≥60 mL/dk)"; r.urgency = Urgency::Info; }
    } else if (m == 3) { // BMI / VKİ
        r.title   = "Vücut Kitle İndeksi (VKİ)";
        r.formula = "Kilo (kg) / [Boy (m)]^2";
        float hm  = std::max(0.5f, static_cast<float>(st.height_cm) / 100.0f);
        r.value   = static_cast<float>(st.weight_kg) / (hm * hm);
        r.unit    = "kg/m^2";
        if (r.value < 18.5f)      { r.interp = "Zayıf (<18.5) -> Malnütrisyon / hipertiroidi tara"; r.urgency = Urgency::Caution; }
        else if (r.value < 25.0f) { r.interp = "Normal VKİ (18.5 - 24.9)"; r.urgency = Urgency::Info; }
        else if (r.value < 30.0f) { r.interp = "Fazla Kilolu (25.0 - 29.9) -> Yaşam tarzı"; r.urgency = Urgency::Caution; }
        else                      { r.interp = "Obezite (≥30.0) -> DM, HT, OSAS ve KAH riski!"; r.urgency = Urgency::Critical; }
    } else { // MAP
        r.title   = "Ortalama Arter Basıncı (MAP)";
        r.formula = "DBP + (SBP - DBP) / 3";
        r.value   = static_cast<float>(st.dbp) + static_cast<float>(st.sbp - st.dbp) / 3.0f;
        r.unit    = "mmHg";
        if (r.value < 65.0f)       { r.interp = "HİPOPERFÜZYON (<65) -> Sıvı / Noradrenalin (Hedef ≥65)!"; r.urgency = Urgency::Critical; }
        else if (r.value > 110.0f) { r.interp = "Yüksek MAP (>110) -> Organ hasarı varsa HT Acil!"; r.urgency = Urgency::Caution; }
        else                       { r.interp = "Normal Organ Perfüzyonu (65 - 105 mmHg)"; r.urgency = Urgency::Info; }
    }
    return r;
}

} // namespace engine
} // namespace acil3ds

