#pragma once

#include "../audio/audio.hpp"
#include "../core/acil_engine.hpp"
#include "../core/acil_models.hpp"
#include "../core/acil_topics.hpp"
#include "../core/drug_formulary.hpp"
#include "../core/exam_atlas.hpp"
#include "../core/quiz_bank.hpp"
#include "../input/input.hpp"
#include "../storage/storage.hpp"
#include "font.hpp"
#include "primitives.hpp"
#include "theme.hpp"

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

namespace acil3ds {

enum class UiModal : uint8_t {
    None         = 0,
    Settings     = 1,
    GlobalSearch = 2,
    ControlsHelp = 3
};

enum class LabSubMode : uint8_t {
    Drugs = 0, // 100 İlaç + 16 Hazır Reçete (116)
    Abg   = 1, // Canlı Kan Gazı (AKG)
    Tools = 2  // 14 Skor · Yanık/Sıvı · Doz/Sulan. · Genel Hesap
};

enum class ToolKind : uint8_t {
    Scores  = 0, // 14 Clinical Scores
    Burn    = 1, // Rule of 9s + Parkland + Holliday-Segar + NICE
    Dose    = 2, // Weight-based Dose & mg/mL Dilution
    General = 3  // 5-in-1 General Medicine Calc (Corr Ca, Corr Na, eGFR, BMI, MAP)
};
inline constexpr int kToolKindCount = 4;

enum class PracticeSub : uint8_t {
    Tests   = 0,
    HandsOn = 1
};

enum class HandsOnMode : uint8_t {
    None        = 0,
    AbdomenPalp = 1, // 9 Kadran Akut Batın Palpasyonu (6 Vaka)
    LungAuscult = 2, // Akciğer Oskültasyonu + Canlı ndsp Ses (6 Vaka)
    PupilTox    = 3, // Pupil Feneri & Toksidrom Dedektifi (6 Vaka)
    ProcTargets = 4, // Acil Girişim & eFAST Noktaları (8 Hedef)
    LabRadCase  = 5  // NEW: Lab & Görüntüleme Vaka Avcısı (10 Vaka)
};
inline constexpr int kHandsOnCount = 5;

struct AbdomenSim {
    int  case_idx    = 0;
    int  sel_quad    = 4;
    bool pressed[9]{};
    bool murphy_done = false;
    bool cva_done    = false;
    bool choosing_dx = false;
    int  dx_cursor   = 0;
    bool answered    = false;
    bool correct     = false;
    int  score       = 0;
    int  total       = 0;
    std::string last_finding;
};

struct LungSim {
    int   case_idx     = 0;
    bool  back_view    = false;
    int   cur_x        = 86;
    int   cur_y        = 104;
    float proximity    = 0.30f;
    bool  choosing_dx  = false;
    int   dx_cursor    = 0;
    bool  answered     = false;
    bool  correct      = false;
    int   score        = 0;
    int   total        = 0;
    std::string feedback;
};

struct PupilToxSim {
    int  case_idx    = 0;
    int  light_eye   = 0;
    bool choosing_dx = false;
    int  dx_cursor   = 0;
    bool answered    = false;
    bool correct     = false;
    int  score       = 0;
    int  total       = 0;
    std::string feedback;
};

struct ProcTargetSim {
    int  step       = 0;
    int  cur_x      = 86;
    int  cur_y      = 112;
    int  correct    = 0;
    int  attempts   = 0;
    bool show_hints = true;
    bool finished   = false;
    bool last_wrong = false;
    bool placed[8]{};
    std::string feedback;
};

struct LabRadSim {
    int  case_idx = 0; // 0..9
    int  cursor   = 0; // 0..3
    bool answered = false;
    bool correct  = false;
    int  score    = 0;
    int  total    = 0;
};

struct UiContext {
    AppConfig   config{};
    UserStats   stats{};
    InputState  input{};
    std::string storage_root = storage::kDefaultRoot;

    bool        should_exit   = false;
    bool        ptmu_ready    = false;
    bool        dirty_save    = false;
    uint32_t    frame_tick    = 0;
    uint8_t     battery_level = 5;
    bool        charging      = false;
    int         clock_hour    = 12;
    int         clock_min     = 0;
    double      sim_time      = 0.0;
    int         lung_timer    = 0;

    MainTab     active_tab    = MainTab::Clinic;
    UiModal     modal         = UiModal::None;
    int         modal_cursor  = 0;
    int         modal_scroll  = 0;

    // Tab 1: Klinik (67 Cards in 6 Categories)
    ClinicGroup clinic_group     = ClinicGroup::Complaints;
    bool        clinic_bar_focus = false;
    int         clinic_cursor    = 0;
    int         clinic_scroll    = 0;
    bool        clinic_detail    = false;
    int         clinic_pt_scr    = 0;

    // Tab 2: Beceri (56 Cards in 4 Categories: Muayene · Girişim · Görüntü · Lab Değ.)
    SkillGroup  skill_group     = SkillGroup::Exam;
    bool        skill_bar_focus = false;
    int         skill_cursor    = 0;
    int         skill_scroll    = 0;
    bool        skill_detail    = false;
    int         skill_pt_scr    = 0;

    // Tab 3: İlaç & Hesap
    LabSubMode       lab_sub      = LabSubMode::Drugs;
    int              lab_cursor   = 1;
    int              drug_cat     = -1; // -1=Tümü(116), -2=Favoriler, 0..10=Category
    int              drug_cursor  = 0;
    int              drug_scroll  = 0;
    bool             drug_detail  = false;
    AbgState         abg{};
    ToolKind         tool_kind    = ToolKind::Scores;
    int              score_kind   = 0; // 0..13 (14 Clinical Scores)
    uint8_t          score_mask[kAcilScoreCount]{};
    int              score_scroll = 0;
    BurnFluidState   burn{};
    DoseCalcState    dose{};
    GeneralCalcState gcalc{};

    // Tab 4: Pratik ([Testler | Uygulama])
    PracticeSub   practice_sub    = PracticeSub::Tests;
    HandsOnMode   hands_on        = HandsOnMode::None;
    QuizSession   quiz{};
    int           practice_focus  = 1; // 0=Top Bar, 1..4 (Tests) or 1..5 (HandsOn)
    int           practice_scroll = 0;
    int           quiz_cursor     = 0;

    AbdomenSim    abd_sim{};
    LungSim       lung_sim{};
    PupilToxSim   pupil_sim{};
    ProcTargetSim proc_sim{};
    LabRadSim     labrad_sim{};

    // Global Search
    std::string            search_query;
    std::vector<SearchHit> search_hits;

    std::string toast_msg;
    uint32_t    toast_frames = 0;

    void show_toast(const std::string& msg) {
        toast_msg    = msg;
        toast_frames = 110;
    }

    std::vector<size_t> clinic_in_group() const {
        std::vector<size_t> out;
        for (size_t i = 0; i < kClinicTopicCount; ++i) {
            if (kClinicTopics[i].group == clinic_group) out.push_back(i);
        }
        return out;
    }

    const ClinicTopic& current_clinic() const noexcept {
        auto items = clinic_in_group();
        if (items.empty()) return kClinicTopics[0];
        size_t idx = items[static_cast<size_t>(std::clamp(clinic_cursor, 0, static_cast<int>(items.size()) - 1))];
        return kClinicTopics[idx];
    }

    std::vector<size_t> skill_in_group() const {
        std::vector<size_t> out;
        for (size_t i = 0; i < kSkillTopicCount; ++i) {
            if (kSkillTopics[i].group == skill_group) out.push_back(i);
        }
        return out;
    }

    const SkillTopic& current_skill() const noexcept {
        auto items = skill_in_group();
        if (items.empty()) return kSkillTopics[0];
        size_t idx = items[static_cast<size_t>(std::clamp(skill_cursor, 0, static_cast<int>(items.size()) - 1))];
        return kSkillTopics[idx];
    }

    std::vector<size_t> filtered_drugs() const {
        if (drug_cat == -2) {
            std::vector<size_t> favs;
            for (size_t i = 0; i < kFormularySize; ++i) {
                if (stats.is_fav_drug(kFormulary[i].id)) favs.push_back(i);
            }
            return favs;
        }
        return drugs_in_category(drug_cat);
    }

    const DrugEntry* current_drug() const noexcept {
        auto list = filtered_drugs();
        if (list.empty()) return nullptr;
        size_t idx = list[static_cast<size_t>(std::clamp(drug_cursor, 0, static_cast<int>(list.size()) - 1))];
        return &kFormulary[idx];
    }
};

namespace app_ui {

inline const char* urgency_name_tr(Urgency u) noexcept {
    if (u == Urgency::Critical) return "ACİL";
    if (u == Urgency::Caution)  return "DİKKAT";
    return "BİLGİ";
}

inline Color urgency_color(Urgency u, const ThemeTokens& t) noexcept {
    if (u == Urgency::Critical) return t.danger;
    if (u == Urgency::Caution)  return t.warn;
    return t.ok;
}

inline void draw_focus_ring(int x, int y, int w, int h, Color c) {
    ui::hline(x - 1, y - 1, w + 2, c);
    ui::hline(x - 1, y + h, w + 2, c);
    ui::vline(x - 1, y - 1, h + 2, c);
    ui::vline(x + w, y - 1, h + 2, c);
}

void init(UiContext& ctx, const std::string& root_dir);
void shutdown(UiContext& ctx);
void on_suspend(UiContext& ctx);
void update(UiContext& ctx);
void render_top(const UiContext& ctx, int stereo_px = 0);
void render_bottom(const UiContext& ctx);

void persist_if_dirty(UiContext& ctx);
void launch_hands_on(UiContext& ctx, HandsOnMode mode);

void update_lab_tab(UiContext& ctx);
void render_lab_tab(const UiContext& ctx, const ThemeTokens& t);

void update_practice_tab(UiContext& ctx);
void render_practice_tab(const UiContext& ctx, const ThemeTokens& t);
void render_practice_top(const UiContext& ctx, const ThemeTokens& t);

void render_topic_visual(TopicVisual vis, double sim_time, const ThemeTokens& t);
void draw_body_outline(int ox, int oy, bool back_view, const ThemeTokens& t);

} // namespace app_ui
} // namespace acil3ds
