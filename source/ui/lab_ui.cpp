#include "app_ui.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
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

const char* drug_cat_bar_lbl(int cat) noexcept {
    if (cat == -1) return "Tümü (116)";
    if (cat == -2) return "Favoriler";
    return drug_cat_name_tr(static_cast<DrugCategory>(cat));
}

void sync_drug_cursor(UiContext& ctx) {
    auto list = ctx.filtered_drugs();
    int cnt = static_cast<int>(list.size());
    if (cnt == 0) { ctx.drug_cursor = 0; ctx.drug_scroll = 0; return; }
    ctx.drug_cursor = std::clamp(ctx.drug_cursor, 0, cnt - 1);
    if (ctx.drug_scroll > ctx.drug_cursor) ctx.drug_scroll = ctx.drug_cursor;
    if (ctx.drug_cursor >= ctx.drug_scroll + 3) ctx.drug_scroll = ctx.drug_cursor - 2;
    if (ctx.drug_scroll < 0) ctx.drug_scroll = 0;
}

} // namespace

void update_lab_tab(UiContext& ctx) {
    const InputState& in = ctx.input;

    // Top 3 pills touch: [İlaçlar] [Kan Gazı] [Araçlar]
    if (in.touch_up) {
        if (Rect{8,   30, 98, 20}.contains(in.last_tx, in.last_ty)) { ctx.lab_sub = LabSubMode::Drugs; ctx.lab_cursor = 2; ctx.drug_detail = false; audio::play_tick(ctx.config.sound_enabled); return; }
        if (Rect{111, 30, 98, 20}.contains(in.last_tx, in.last_ty)) { ctx.lab_sub = LabSubMode::Abg;   ctx.lab_cursor = 1; audio::play_tick(ctx.config.sound_enabled); return; }
        if (Rect{214, 30, 98, 20}.contains(in.last_tx, in.last_ty)) { ctx.lab_sub = LabSubMode::Tools; ctx.lab_cursor = 2; audio::play_tick(ctx.config.sound_enabled); return; }
    }

    // ---- 1. DRUG FORMULARY (64 Drugs + 10 Recipes) ----
    if (ctx.lab_sub == LabSubMode::Drugs) {
        if (ctx.drug_detail) {
            if (in.down & KEY_B) { ctx.drug_detail = false; audio::play_tick(ctx.config.sound_enabled); return; }
            if (in.down & KEY_X) {
                if (const DrugEntry* d = ctx.current_drug()) {
                    ctx.stats.toggle_fav_drug(d->id);
                    ctx.dirty_save = true; persist_if_dirty(ctx);
                    audio::play_confirm(ctx.config.sound_enabled);
                }
                return;
            }
            if (in.touch_up) {
                if (Rect{8, 54, 62, 20}.contains(in.last_tx, in.last_ty))   { ctx.drug_detail = false; audio::play_tick(ctx.config.sound_enabled); return; }
                if (Rect{244, 54, 68, 20}.contains(in.last_tx, in.last_ty)) {
                    if (const DrugEntry* d = ctx.current_drug()) {
                        ctx.stats.toggle_fav_drug(d->id);
                        ctx.dirty_save = true; persist_if_dirty(ctx);
                        audio::play_confirm(ctx.config.sound_enabled);
                    }
                    return;
                }
            }
            return;
        }

        // Row 0 = Top Sub-Tab Bar, Row 1 = Drug Category Bar, Row 2 = Drug List!
        auto cycle_cat = [&](int dir) {
            int idx = (ctx.drug_cat == -1) ? 0 : ((ctx.drug_cat == -2) ? 1 : (ctx.drug_cat + 2));
            int tot = kDrugCatCount + 2;
            idx = (idx + dir + tot) % tot;
            ctx.drug_cat = (idx == 0) ? -1 : ((idx == 1) ? -2 : (idx - 2));
            ctx.drug_cursor = 0; ctx.drug_scroll = 0;
            sync_drug_cursor(ctx);
            audio::play_tick(ctx.config.sound_enabled);
        };

        auto list = ctx.filtered_drugs();
        int cnt = static_cast<int>(list.size());

        if (ctx.lab_cursor == 0) {
            if (in.down & KEY_DLEFT)  { ctx.lab_sub = LabSubMode::Tools; audio::play_tick(ctx.config.sound_enabled); return; }
            if (in.down & KEY_DRIGHT) { ctx.lab_sub = LabSubMode::Abg;   audio::play_tick(ctx.config.sound_enabled); return; }
            if (in.repeat & KEY_DDOWN){ ctx.lab_cursor = 1; audio::play_tick(ctx.config.sound_enabled); return; }
        } else if (ctx.lab_cursor == 1) {
            if (in.down & KEY_DLEFT)  { cycle_cat(-1); return; }
            if (in.down & KEY_DRIGHT) { cycle_cat(1);  return; }
            if (in.repeat & KEY_DUP)  { ctx.lab_cursor = 0; audio::play_tick(ctx.config.sound_enabled); return; }
            if (in.repeat & KEY_DDOWN){ ctx.lab_cursor = 2; audio::play_tick(ctx.config.sound_enabled); return; }
        } else {
            if (in.down & KEY_DLEFT)  { cycle_cat(-1); return; }
            if (in.down & KEY_DRIGHT) { cycle_cat(1);  return; }
            if (in.repeat & KEY_DUP) {
                if (ctx.drug_cursor > 0) { --ctx.drug_cursor; sync_drug_cursor(ctx); audio::play_tick(ctx.config.sound_enabled); }
                else { ctx.lab_cursor = 1; audio::play_tick(ctx.config.sound_enabled); }
                return;
            }
            if ((in.repeat & KEY_DDOWN) && ctx.drug_cursor + 1 < cnt) {
                ++ctx.drug_cursor; sync_drug_cursor(ctx); audio::play_tick(ctx.config.sound_enabled); return;
            }
            if ((in.down & KEY_A) && cnt > 0) { ctx.drug_detail = true; audio::play_tick(ctx.config.sound_enabled); return; }
            if ((in.down & KEY_X) && cnt > 0) {
                ctx.stats.toggle_fav_drug(kFormulary[list[static_cast<size_t>(ctx.drug_cursor)]].id);
                ctx.dirty_save = true; persist_if_dirty(ctx);
                audio::play_confirm(ctx.config.sound_enabled);
                return;
            }
        }

        if (in.touch_up) {
            if (Rect{8, 54, 214, 18}.contains(in.last_tx, in.last_ty)) { ctx.lab_cursor = 1; cycle_cat(in.last_tx < 90 ? -1 : 1); return; }
            if (Rect{226, 54, 86, 18}.contains(in.last_tx, in.last_ty)) {
                ctx.drug_cat = (ctx.drug_cat == static_cast<int>(DrugCategory::Recipes)) ? -1 : static_cast<int>(DrugCategory::Recipes);
                ctx.drug_cursor = 0; ctx.drug_scroll = 0; sync_drug_cursor(ctx);
                audio::play_tick(ctx.config.sound_enabled); return;
            }
            for (int v = 0; v < 3; ++v) {
                int idx = ctx.drug_scroll + v;
                if (idx >= cnt) break;
                if (Rect{8, 76 + v * 39, 304, 36}.contains(in.last_tx, in.last_ty)) {
                    size_t fi = list[static_cast<size_t>(idx)];
                    ctx.lab_cursor = 2;
                    if (in.last_tx < 34) {
                        ctx.drug_cursor = idx; sync_drug_cursor(ctx);
                        ctx.stats.toggle_fav_drug(kFormulary[fi].id);
                        ctx.dirty_save = true; persist_if_dirty(ctx);
                        audio::play_confirm(ctx.config.sound_enabled);
                    } else if (ctx.drug_cursor == idx) {
                        ctx.drug_detail = true; audio::play_tick(ctx.config.sound_enabled);
                    } else {
                        ctx.drug_cursor = idx; sync_drug_cursor(ctx); audio::play_tick(ctx.config.sound_enabled);
                    }
                    return;
                }
            }
        }
        return;
    }

    // ---- 2. LIVE ARTERIAL BLOOD GAS (ABG) LAB ----
    if (ctx.lab_sub == LabSubMode::Abg) {
        constexpr int kRows = 7; // 0=Top Sub-Tab Bar, 1=Preset, 2=pH, 3=pCO2, 4=HCO3, 5=Na, 6=Cl
        if (in.down & KEY_X) {
            engine::apply_abg_preset(ctx.abg, 0);
            ctx.show_toast("Normal kan gazına sıfırlandı.");
            audio::play_tick(ctx.config.sound_enabled);
            return;
        }
        if (in.repeat & KEY_DDOWN) { ctx.lab_cursor = (ctx.lab_cursor + 1) % kRows; audio::play_tick(ctx.config.sound_enabled); }
        if (in.repeat & KEY_DUP)   { ctx.lab_cursor = (ctx.lab_cursor + kRows - 1) % kRows; audio::play_tick(ctx.config.sound_enabled); }

        int dir = (in.repeat & KEY_DRIGHT) ? 1 : ((in.repeat & KEY_DLEFT) ? -1 : ((in.down & KEY_A) ? 1 : 0));
        if (in.touch_up) {
            for (int i = 0; i < 6; ++i) {
                int y = 54 + i * 24;
                if (Rect{124, y + 2, 26, 18}.contains(in.last_tx, in.last_ty)) { ctx.lab_cursor = i + 1; dir = -1; break; }
                if (Rect{282, y + 2, 26, 18}.contains(in.last_tx, in.last_ty)) { ctx.lab_cursor = i + 1; dir =  1; break; }
                if (Rect{8,   y,     304, 22}.contains(in.last_tx, in.last_ty)) { ctx.lab_cursor = i + 1; audio::play_tick(ctx.config.sound_enabled); break; }
            }
        }
        if (dir != 0) {
            audio::play_tick(ctx.config.sound_enabled);
            auto& s = ctx.abg;
            if (ctx.lab_cursor == 0)      ctx.lab_sub = static_cast<LabSubMode>((static_cast<int>(ctx.lab_sub) + dir + 3) % 3);
            else if (ctx.lab_cursor == 1) engine::apply_abg_preset(s, s.preset_idx + dir);
            else if (ctx.lab_cursor == 2) s.ph   = std::clamp(s.ph + dir * 0.02f, 6.90f, 7.70f);
            else if (ctx.lab_cursor == 3) s.pco2 = std::clamp(s.pco2 + dir * 2, 12, 95);
            else if (ctx.lab_cursor == 4) s.hco3 = std::clamp(s.hco3 + dir * 1, 4, 46);
            else if (ctx.lab_cursor == 5) s.na   = std::clamp(s.na + dir * 2, 115, 165);
            else if (ctx.lab_cursor == 6) {
                if (in.down & KEY_A) s.albumin = (s.albumin > 3.0f) ? 2.0f : 4.0f;
                else s.cl = std::clamp(s.cl + dir * 2, 80, 125);
            }
        }
        return;
    }

    // ---- 3. TOOLS: 10 SCORES · BURN & FLUIDS · WEIGHT DOSE & DILUTION ----
    if (in.touch_up) {
        for (int k = 0; k < kToolKindCount; ++k) {
            if (Rect{8 + k * 77, 54, 74, 18}.contains(in.last_tx, in.last_ty)) {
                ctx.tool_kind = static_cast<ToolKind>(k);
                ctx.lab_cursor = 2;
                ctx.score_scroll = 0;
                audio::play_tick(ctx.config.sound_enabled);
                return;
            }
        }
    }

    if (ctx.lab_cursor == 0) {
        if (in.down & KEY_DLEFT)  { ctx.lab_sub = LabSubMode::Abg;   audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.down & KEY_DRIGHT) { ctx.lab_sub = LabSubMode::Drugs; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.repeat & KEY_DDOWN){ ctx.lab_cursor = 1; audio::play_tick(ctx.config.sound_enabled); return; }
        return;
    }
    if (ctx.lab_cursor == 1) {
        if (in.down & KEY_DLEFT)  { ctx.tool_kind = static_cast<ToolKind>((static_cast<int>(ctx.tool_kind) + kToolKindCount - 1) % kToolKindCount); ctx.score_scroll = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.down & KEY_DRIGHT) { ctx.tool_kind = static_cast<ToolKind>((static_cast<int>(ctx.tool_kind) + 1) % kToolKindCount); ctx.score_scroll = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.repeat & KEY_DUP)  { ctx.lab_cursor = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.repeat & KEY_DDOWN){ ctx.lab_cursor = 2; audio::play_tick(ctx.config.sound_enabled); return; }
        return;
    }

    // 3A. 10 ACİL SCORES
    if (ctx.tool_kind == ToolKind::Scores) {
        constexpr int kSC = static_cast<int>(kAcilScoreCount);
        int sk = ctx.score_kind % kSC;
        const auto& def = kAcilScores[static_cast<size_t>(sk)];
        int max_row = 2 + def.item_count;

        if (in.down & KEY_X) { ctx.score_mask[sk] = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.repeat & KEY_DUP) {
            if (ctx.lab_cursor > 1) --ctx.lab_cursor;
            if (ctx.lab_cursor >= 3 && (ctx.lab_cursor - 3) < ctx.score_scroll) ctx.score_scroll = ctx.lab_cursor - 3;
            audio::play_tick(ctx.config.sound_enabled); return;
        }
        if (in.repeat & KEY_DDOWN) {
            if (ctx.lab_cursor < max_row) ++ctx.lab_cursor;
            if (ctx.lab_cursor >= 3 && (ctx.lab_cursor - 3) >= ctx.score_scroll + 4) ctx.score_scroll = (ctx.lab_cursor - 3) - 3;
            audio::play_tick(ctx.config.sound_enabled); return;
        }
        if (ctx.lab_cursor == 2) {
            if (in.down & KEY_DLEFT)  { ctx.score_kind = (ctx.score_kind + kSC - 1) % kSC; ctx.score_scroll = 0; audio::play_tick(ctx.config.sound_enabled); return; }
            if (in.down & (KEY_DRIGHT | KEY_A)) { ctx.score_kind = (ctx.score_kind + 1) % kSC; ctx.score_scroll = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        } else if (ctx.lab_cursor >= 3 && (in.down & (KEY_A | KEY_DLEFT | KEY_DRIGHT))) {
            int bit = ctx.lab_cursor - 3;
            if (bit < def.item_count) { ctx.score_mask[sk] ^= static_cast<uint8_t>(1u << bit); audio::play_confirm(ctx.config.sound_enabled); }
            return;
        }
        if (in.touch_up) {
            if (Rect{8, 76, 304, 20}.contains(in.last_tx, in.last_ty)) {
                ctx.lab_cursor = 2;
                ctx.score_kind = (ctx.score_kind + (in.last_tx < 160 ? (kSC - 1) : 1)) % kSC;
                ctx.score_scroll = 0; audio::play_tick(ctx.config.sound_enabled); return;
            }
            for (int v = 0; v < 4; ++v) {
                int idx = ctx.score_scroll + v;
                if (idx >= def.item_count) break;
                if (Rect{8, 100 + v * 24, 304, 22}.contains(in.last_tx, in.last_ty)) {
                    ctx.lab_cursor = 3 + idx;
                    ctx.score_mask[sk] ^= static_cast<uint8_t>(1u << idx);
                    audio::play_confirm(ctx.config.sound_enabled); return;
                }
            }
        }
        return;
    }

    // 3B. BURN & FLUID CALCULATOR (Row 2 = Weight/Age, Rows 3..4 = 8 Body Region Toggles!)
    if (ctx.tool_kind == ToolKind::Burn) {
        if (in.down & KEY_X) { ctx.burn.region_mask = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.repeat & KEY_DUP)   { ctx.lab_cursor = std::max(1, ctx.lab_cursor - 1); audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.repeat & KEY_DDOWN) { ctx.lab_cursor = std::min(10, ctx.lab_cursor + 1); audio::play_tick(ctx.config.sound_enabled); return; }

        if (ctx.lab_cursor == 2) {
            if (in.repeat & KEY_DLEFT)  { ctx.burn.weight_kg = std::max(5, ctx.burn.weight_kg - 5); audio::play_tick(ctx.config.sound_enabled); }
            if (in.repeat & KEY_DRIGHT) { ctx.burn.weight_kg = std::min(130, ctx.burn.weight_kg + 5); audio::play_tick(ctx.config.sound_enabled); }
            if (in.down & KEY_A)        { ctx.burn.pediatric = !ctx.burn.pediatric; audio::play_tick(ctx.config.sound_enabled); }
        } else if (ctx.lab_cursor >= 3 && (in.down & (KEY_A | KEY_DLEFT | KEY_DRIGHT))) {
            int bit = ctx.lab_cursor - 3;
            if (bit < 8) { ctx.burn.region_mask ^= static_cast<uint8_t>(1u << bit); audio::play_confirm(ctx.config.sound_enabled); }
        }

        if (in.touch_up) {
            if (Rect{8,   76, 36, 22}.contains(in.last_tx, in.last_ty)) { ctx.burn.weight_kg = std::max(5, ctx.burn.weight_kg - 5); audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{144, 76, 36, 22}.contains(in.last_tx, in.last_ty)) { ctx.burn.weight_kg = std::min(130, ctx.burn.weight_kg + 5); audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{186, 76, 126, 22}.contains(in.last_tx, in.last_ty)){ ctx.burn.pediatric = !ctx.burn.pediatric; audio::play_tick(ctx.config.sound_enabled); return; }
            for (int i = 0; i < 8; ++i) {
                int bx = 8 + (i % 4) * 77, by = 104 + (i / 4) * 42;
                if (Rect{bx, by, 74, 36}.contains(in.last_tx, in.last_ty)) {
                    ctx.lab_cursor = 3 + i;
                    ctx.burn.region_mask ^= static_cast<uint8_t>(1u << i);
                    audio::play_confirm(ctx.config.sound_enabled); return;
                }
            }
        }
        return;
    }

    // 3C. WEIGHT DOSE & DILUTION CALCULATOR (Rows 2..5)
    if (ctx.tool_kind == ToolKind::Dose) {
        if (in.repeat & KEY_DUP)   { ctx.lab_cursor = std::max(1, ctx.lab_cursor - 1); audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.repeat & KEY_DDOWN) { ctx.lab_cursor = std::min(5, ctx.lab_cursor + 1); audio::play_tick(ctx.config.sound_enabled); return; }
        int dir = (in.repeat & KEY_DRIGHT) ? 1 : ((in.repeat & KEY_DLEFT) ? -1 : ((in.down & KEY_A) ? 1 : 0));
        if (in.touch_up) {
            for (int i = 0; i < 4; ++i) {
                int y = 80 + i * 28;
                if (Rect{124, y + 2, 28, 22}.contains(in.last_tx, in.last_ty)) { ctx.lab_cursor = 2 + i; dir = -1; break; }
                if (Rect{280, y + 2, 28, 22}.contains(in.last_tx, in.last_ty)) { ctx.lab_cursor = 2 + i; dir =  1; break; }
            }
        }
        if (dir != 0) {
            audio::play_tick(ctx.config.sound_enabled);
            auto& d = ctx.dose;
            if (ctx.lab_cursor == 2)      d.drug_idx  = (d.drug_idx + dir + engine::kWeightDrugCount) % engine::kWeightDrugCount;
            else if (ctx.lab_cursor == 3) d.weight_kg = std::clamp(d.weight_kg + dir * 5, 5, 120);
            else if (ctx.lab_cursor == 4) d.amp_mg    = std::clamp(d.amp_mg + dir * 25, 25, 1000);
            else if (ctx.lab_cursor == 5) d.dil_ml    = std::clamp(d.dil_ml + dir * 5, 5, 250);
        }
        return;
    }

    // 3D. 5-IN-1 GENERAL MEDICINE CALCULATOR (Row 2=Calc Type, Rows 3..5=Inputs!)
    auto& g = ctx.gcalc;
    int max_g_row = (g.calc_mode == 2) ? 5 : 4;
    if (in.repeat & KEY_DUP)   { ctx.lab_cursor = std::max(1, ctx.lab_cursor - 1); audio::play_tick(ctx.config.sound_enabled); return; }
    if (in.repeat & KEY_DDOWN) { ctx.lab_cursor = std::min(max_g_row, ctx.lab_cursor + 1); audio::play_tick(ctx.config.sound_enabled); return; }
    int dir = (in.repeat & KEY_DRIGHT) ? 1 : ((in.repeat & KEY_DLEFT) ? -1 : ((in.down & KEY_A) ? 1 : 0));
    if (in.touch_up) {
        for (int i = 0; i < 4; ++i) {
            int y = 80 + i * 28;
            if (Rect{124, y + 2, 28, 22}.contains(in.last_tx, in.last_ty)) { ctx.lab_cursor = 2 + i; dir = -1; break; }
            if (Rect{280, y + 2, 28, 22}.contains(in.last_tx, in.last_ty)) { ctx.lab_cursor = 2 + i; dir =  1; break; }
        }
    }
    if (dir != 0) {
        audio::play_tick(ctx.config.sound_enabled);
        if (ctx.lab_cursor == 2) {
            g.calc_mode = (g.calc_mode + dir + 5) % 5;
        } else if (g.calc_mode == 0) { // Corr Ca
            if (ctx.lab_cursor == 3) g.ca_mgdl = std::clamp(g.ca_mgdl + dir * 0.2f, 5.0f, 15.0f);
            else                     g.alb_gdl = std::clamp(g.alb_gdl + dir * 0.2f, 1.5f, 5.0f);
        } else if (g.calc_mode == 1) { // Corr Na
            if (ctx.lab_cursor == 3) g.na_meq   = std::clamp(g.na_meq + dir * 2, 110, 165);
            else                     g.glu_mgdl = std::clamp(g.glu_mgdl + dir * 50, 100, 1000);
        } else if (g.calc_mode == 2) { // C-G eGFR
            if (ctx.lab_cursor == 3) g.age_yr    = std::clamp(g.age_yr + dir * 5, 18, 95);
            else if (ctx.lab_cursor == 4) g.cr_mgdl = std::clamp(g.cr_mgdl + dir * 0.2f, 0.4f, 8.0f);
            else {
                if (in.down & KEY_A) g.female = !g.female;
                else g.weight_kg = std::clamp(g.weight_kg + dir * 5, 40, 130);
            }
        } else if (g.calc_mode == 3) { // BMI
            if (ctx.lab_cursor == 3) g.weight_kg = std::clamp(g.weight_kg + dir * 2, 35, 160);
            else                     g.height_cm = std::clamp(g.height_cm + dir * 2, 130, 210);
        } else { // MAP
            if (ctx.lab_cursor == 3) g.sbp = std::clamp(g.sbp + dir * 5, 60, 230);
            else                     g.dbp = std::clamp(g.dbp + dir * 5, 30, 140);
        }
    }
}

void render_lab_tab(const UiContext& ctx, const ThemeTokens& t) {
    bool m0 = (ctx.lab_sub == LabSubMode::Drugs);
    bool m1 = (ctx.lab_sub == LabSubMode::Abg);
    bool m2 = (ctx.lab_sub == LabSubMode::Tools);
    bool hdr_sel = (ctx.lab_cursor == 0);
    Color ink = theme::ink_on_accent(t.mode);

    ui::draw_card(8,   30, 98, 20, m0 ? t.accent : t.border, m0 ? t.accent : t.surface, t.bg);
    ui::draw_card(111, 30, 98, 20, m1 ? t.accent : t.border, m1 ? t.accent : t.surface, t.bg);
    ui::draw_card(214, 30, 98, 20, m2 ? t.accent : t.border, m2 ? t.accent : t.surface, t.bg);
    if (hdr_sel) draw_focus_ring(m0 ? 8 : (m1 ? 111 : 214), 30, 98, 20, t.warn);
    font::draw_line(m0 && hdr_sel ? "← İlaçlar →"  : "İlaçlar",  57.0f,  34.0f, 0.54f, m0, m0 ? ink : t.text_secondary, font::Align::Center, 94.0f);
    font::draw_line(m1 && hdr_sel ? "← Kan Gazı →" : "Kan Gazı", 160.0f, 34.0f, 0.54f, m1, m1 ? ink : t.text_secondary, font::Align::Center, 94.0f);
    font::draw_line(m2 && hdr_sel ? "← Araçlar →"  : "Araçlar",  263.0f, 34.0f, 0.54f, m2, m2 ? ink : t.text_secondary, font::Align::Center, 94.0f);

    if (m0) {
        if (ctx.drug_detail) {
            if (const DrugEntry* d = ctx.current_drug()) {
                ui::draw_card(8, 54, 62, 20, t.border, t.surface, t.bg);
                font::draw_line("← Liste", 39.0f, 58.0f, 0.50f, true, t.text_primary, font::Align::Center, 58.0f);
                bool fav = ctx.stats.is_fav_drug(d->id);
                ui::draw_card(244, 54, 68, 20, fav ? t.warn : t.border, fav ? t.surface_alt : t.surface, t.bg);
                font::draw_line(fav ? "Favori ✓" : "Favori (X)", 278.0f, 58.0f, 0.48f, fav, fav ? t.warn : t.text_secondary, font::Align::Center, 64.0f);

                ui::draw_card(8, 78, 304, 126, t.border, t.surface, t.bg);
                font::draw_line(d->name, 16.0f, 83.0f, 0.58f, true, t.accent, font::Align::Left, 288.0f);
                ui::hline(16, 99, 288, t.border);
                font::draw_wrapped(d->dose,       16.0f, 103.0f, 288.0f, 101.0f, 128.0f, 0.50f, true, t.text_primary);
                font::draw_wrapped(d->route,      16.0f, 130.0f, 288.0f, 128.0f, 154.0f, 0.48f, false, t.ok);
                font::draw_wrapped(d->warning,    16.0f, 156.0f, 288.0f, 154.0f, 200.0f, 0.48f, true, t.danger);
            }
            return;
        }

        bool cat_foc = (ctx.lab_cursor == 1);
        ui::draw_card(8, 54, 214, 18, t.accent, cat_foc ? t.accent : t.accent_subtle, t.bg);
        if (cat_foc) draw_focus_ring(8, 54, 214, 18, t.warn);
        char clbl[40];
        std::snprintf(clbl, sizeof(clbl), "← %s →", drug_cat_bar_lbl(ctx.drug_cat));
        font::draw_line(clbl, 115.0f, 57.0f, 0.48f, true, cat_foc ? ink : t.accent, font::Align::Center, 206.0f);

        bool rp_on = (ctx.drug_cat == static_cast<int>(DrugCategory::Recipes));
        ui::draw_card(226, 54, 86, 18, rp_on ? t.ok : t.border, rp_on ? t.ok : t.surface, t.bg);
        font::draw_line("Reçeteler (16)", 269.0f, 57.0f, 0.46f, rp_on, rp_on ? ink : t.text_secondary, font::Align::Center, 82.0f);

        auto list = ctx.filtered_drugs();
        int cnt = static_cast<int>(list.size());
        if (cnt == 0) {
            font::draw_line("Favori ilaç yok. X veya yıldızla ekle.", 160.0f, 124.0f, 0.56f, false, t.text_muted, font::Align::Center, 290.0f);
            return;
        }
        for (int v = 0; v < 3; ++v) {
            int idx = ctx.drug_scroll + v;
            if (idx >= cnt) break;
            const auto& d = kFormulary[list[static_cast<size_t>(idx)]];
            int y = 76 + v * 39;
            bool sel = (ctx.lab_cursor == 2 && idx == ctx.drug_cursor);
            bool fav = ctx.stats.is_fav_drug(d.id);
            ui::draw_card(8, y, 304, 36, sel ? t.accent : t.border, sel ? t.surface_alt : t.surface, t.bg);
            if (sel) draw_focus_ring(8, y, 304, 36, t.warn);
            ui::draw_star(16, y + 13, fav, fav ? t.warn : t.border_strong, sel ? t.surface_alt : t.surface);
            font::draw_line(d.name, 30.0f, static_cast<float>(y + 4),  0.58f, sel, t.text_primary, font::Align::Left, 266.0f);
            font::draw_line(d.dose, 30.0f, static_cast<float>(y + 19), 0.46f, false, t.text_muted, font::Align::Left, 266.0f);
        }
        if (cnt > 3) {
            int th = 3 * 39 - 4;
            int bh = std::max(14, (th * 3) / cnt);
            int by = 76 + ((th - bh) * ctx.drug_scroll) / std::max(1, cnt - 3);
            ui::fill_rect(315, by, 2, bh, t.border_strong);
        }
        font::draw_line("A: Detay · X: Favori · ←/→: 11 Kategori (100 İlaç + 16 Rp)", 160.0f, 196.0f, 0.44f, false, t.text_muted, font::Align::Center, 308.0f);
        return;
    }

    auto draw_stepper = [&](int row, int y0, int step_h, const char* lbl, const char* val, Color vc, int focus_val) {
        int y = y0 + row * step_h;
        bool sel = (ctx.lab_cursor == focus_val);
        ui::draw_card(8, y, 304, step_h - 2, sel ? t.accent : t.border, sel ? t.surface_alt : t.surface, t.bg);
        if (sel) draw_focus_ring(8, y, 304, step_h - 2, t.warn);
        font::draw_line(lbl, 16.0f, static_cast<float>(y + 4), 0.54f, sel, t.text_primary, font::Align::Left, 104.0f);
        ui::draw_card(124, y + 2, 26, step_h - 6, t.border, t.bg, sel ? t.surface_alt : t.surface);
        font::draw_line("-", 137.0f, static_cast<float>(y + 3), 0.66f, true, t.text_primary, font::Align::Center, 20.0f);
        font::draw_line(val, 216.0f, static_cast<float>(y + 4), 0.52f, true, vc, font::Align::Center, 126.0f);
        ui::draw_card(282, y + 2, 26, step_h - 6, t.accent, t.accent, sel ? t.surface_alt : t.surface);
        font::draw_line("+", 295.0f, static_cast<float>(y + 3), 0.66f, true, ink, font::Align::Center, 20.0f);
    };

    if (m1) {
        const auto& s = ctx.abg;
        char b1[20], b2[20], b3[20], b4[20], b5[28];
        std::snprintf(b1, sizeof(b1), "%.2f", static_cast<double>(s.ph));
        std::snprintf(b2, sizeof(b2), "%d mmHg", s.pco2);
        std::snprintf(b3, sizeof(b3), "%d mEq/L", s.hco3);
        std::snprintf(b4, sizeof(b4), "%d mEq/L", s.na);
        std::snprintf(b5, sizeof(b5), "%d (Alb:%.0f)", s.cl, static_cast<double>(s.albumin));
        draw_stepper(0, 54, 24, "Hazır Vaka",  engine::kAbgPresets[s.preset_idx % engine::kAbgPresetCount].name, t.warn, 1);
        draw_stepper(1, 54, 24, "pH",          b1, (s.ph < 7.35f || s.ph > 7.45f) ? t.danger : t.ok, 2);
        draw_stepper(2, 54, 24, "pCO2",        b2, t.ecg_caliper, 3);
        draw_stepper(3, 54, 24, "HCO3",        b3, t.accent, 4);
        draw_stepper(4, 54, 24, "Sodyum (Na)", b4, t.text_primary, 5);
        draw_stepper(5, 54, 24, "Klor / Alb.", b5, t.text_primary, 6);
        font::draw_line("←/→: Değer · A (Cl satır): Albümin 4/2 · X: Normal AKG", 160.0f, 198.0f, 0.45f, false, t.text_muted, font::Align::Center, 308.0f);
        return;
    }

    // 4 Tools Sub-Pills (Row 1 Focus!)
    static constexpr const char* kTK[kToolKindCount] = {"14 Skor", "Yanık", "Doz/Sul", "Genel"};
    for (int k = 0; k < kToolKindCount; ++k) {
        bool act = (static_cast<int>(ctx.tool_kind) == k);
        int tx = 8 + k * 77;
        ui::draw_card(tx, 54, 74, 18, act ? t.accent : t.border, act ? t.accent_subtle : t.surface, t.bg);
        if (act && ctx.lab_cursor == 1) draw_focus_ring(tx, 54, 74, 18, t.warn);
        font::draw_line(kTK[k], static_cast<float>(tx + 37), 57.0f, 0.48f, act, act ? t.accent : t.text_secondary, font::Align::Center, 70.0f);
    }

    if (ctx.tool_kind == ToolKind::Scores) {
        int sk = ctx.score_kind % static_cast<int>(kAcilScoreCount);
        const auto& def = kAcilScores[static_cast<size_t>(sk)];
        uint8_t mask = ctx.score_mask[sk];

        ui::draw_card(8, 76, 304, 20, t.accent, t.accent_subtle, t.bg);
        if (ctx.lab_cursor == 2) draw_focus_ring(8, 76, 304, 20, t.warn);
        char sh[52];
        std::snprintf(sh, sizeof(sh), "← %d/14: %s →", sk + 1, def.name);
        font::draw_line(sh, 160.0f, 80.0f, 0.52f, true, t.accent, font::Align::Center, 294.0f);

        for (int v = 0; v < 4; ++v) {
            int idx = ctx.score_scroll + v;
            if (idx >= def.item_count) break;
            int y = 100 + v * 24;
            bool chk = ((mask & (1u << idx)) != 0u);
            bool sel = (ctx.lab_cursor == 3 + idx);
            ui::draw_card(8, y, 304, 22, sel ? t.accent : (chk ? t.ok : t.border),
                          sel ? t.surface_alt : (chk ? blend_color(t.surface, t.ok, 28) : t.surface), t.bg);
            if (sel) draw_focus_ring(8, y, 304, 22, t.warn);
            ui::draw_card(14, y + 4, 14, 14, chk ? t.ok : t.border_strong, chk ? t.ok : t.bg, t.surface);
            if (chk) font::draw_line("✓", 21.0f, static_cast<float>(y + 4), 0.50f, true, ink, font::Align::Center, 12.0f);
            font::draw_line(def.items[idx].label, 34.0f, static_cast<float>(y + 4), 0.50f, sel || chk, t.text_primary, font::Align::Left, 240.0f);
            char pt[12];
            std::snprintf(pt, sizeof(pt), "+%u", static_cast<unsigned>(def.items[idx].pts));
            font::draw_line(pt, 304.0f, static_cast<float>(y + 4), 0.50f, true, chk ? t.ok : t.text_muted, font::Align::Right, 28.0f);
        }
        font::draw_line("A / Dokun: İşaretle · ←/→: 14 Skor · X: Sıfırla", 160.0f, 198.0f, 0.45f, false, t.text_muted, font::Align::Center, 308.0f);
        return;
    }

    if (ctx.tool_kind == ToolKind::Burn) {
        ui::draw_card(8,   76, 36, 22, t.border, t.surface, t.bg);
        font::draw_line("-5", 26.0f, 80.0f, 0.54f, true, t.text_primary, font::Align::Center, 30.0f);
        char kw[24];
        std::snprintf(kw, sizeof(kw), "%d kg", ctx.burn.weight_kg);
        ui::draw_card(48,  76, 92, 22, ctx.lab_cursor == 2 ? t.accent : t.border, t.surface, t.bg);
        if (ctx.lab_cursor == 2) draw_focus_ring(48, 76, 92, 22, t.warn);
        font::draw_line(kw, 94.0f, 80.0f, 0.56f, true, t.accent, font::Align::Center, 86.0f);
        ui::draw_card(144, 76, 36, 22, t.accent, t.accent, t.bg);
        font::draw_line("+5", 162.0f, 80.0f, 0.54f, true, ink, font::Align::Center, 30.0f);
        ui::draw_card(186, 76, 126, 22, ctx.burn.pediatric ? t.warn : t.border, ctx.burn.pediatric ? t.surface_alt : t.surface, t.bg);
        font::draw_line(ctx.burn.pediatric ? "Mod: Çocuk (A)" : "Mod: Erişkin (A)", 249.0f, 80.0f, 0.50f, true, ctx.burn.pediatric ? t.warn : t.text_primary, font::Align::Center, 120.0f);

        static constexpr const char* kReg[8] = {"Baş", "Göv.Ön", "Göv.Ark", "Sağ Kol", "Sol Kol", "Sağ Bac", "Sol Bac", "Perine"};
        static constexpr const char* kAP[8]  = {"%9", "%18", "%18", "%9", "%9", "%18", "%18", "%1"};
        static constexpr const char* kPP[8]  = {"%18", "%18", "%18", "%9", "%9", "%14", "%14", "%0"};
        for (int i = 0; i < 8; ++i) {
            int bx = 8 + (i % 4) * 77, by = 104 + (i / 4) * 42;
            bool on  = ((ctx.burn.region_mask & (1u << i)) != 0u);
            bool sel = (ctx.lab_cursor == 3 + i);
            ui::draw_card(bx, by, 74, 36, on ? t.danger : t.border, on ? blend_color(t.surface, t.danger, 50) : t.surface, t.bg);
            if (sel) draw_focus_ring(bx, by, 74, 36, t.warn);
            font::draw_line(kReg[i], static_cast<float>(bx + 37), static_cast<float>(by + 5),  0.48f, true, on ? t.danger : t.text_primary, font::Align::Center, 70.0f);
            font::draw_line(ctx.burn.pediatric ? kPP[i] : kAP[i], static_cast<float>(bx + 37), static_cast<float>(by + 20), 0.46f, on, on ? t.danger : t.text_muted, font::Align::Center, 70.0f);
        }
        font::draw_line("Yanık bölgelerini işaretle · X: Temizle", 160.0f, 194.0f, 0.46f, false, t.text_muted, font::Align::Center, 300.0f);
        return;
    }

    if (ctx.tool_kind == ToolKind::Dose) {
        const auto& d = ctx.dose;
        char wv[20], av[20], dv[20];
        std::snprintf(wv, sizeof(wv), "%d kg", d.weight_kg);
        std::snprintf(av, sizeof(av), "%d mg", d.amp_mg);
        std::snprintf(dv, sizeof(dv), "%d mL", d.dil_ml);
        draw_stepper(0, 80, 28, "Acil İlaç",    engine::kWeightDrugs[d.drug_idx % engine::kWeightDrugCount].name, t.danger, 2);
        draw_stepper(1, 80, 28, "Hasta Kilosu", wv, t.accent, 3);
        draw_stepper(2, 80, 28, "Ampul (mg)",   av, t.ok, 4);
        draw_stepper(3, 80, 28, "Sıvı (mL)",    dv, t.ok, 5);
        font::draw_line("←/→: Ayarla · Üst ekranda anlık doz ve mg/mL gör!", 160.0f, 196.0f, 0.46f, false, t.text_muted, font::Align::Center, 306.0f);
        return;
    }

    // 3D. 5-IN-1 GENERAL MEDICINE CALCULATOR
    const auto& g = ctx.gcalc;
    static constexpr const char* kGM[5] = {"Düzeltilmiş Ca", "Düzeltilmiş Na", "eGFR (C-G)", "VKİ (BMI)", "Ortalama TA (MAP)"};
    draw_stepper(0, 80, 28, "Hesaplayıcı", kGM[g.calc_mode % 5], t.accent, 2);
    char v1[28], v2[28], v3[28];
    if (g.calc_mode == 0) {
        std::snprintf(v1, sizeof(v1), "%.1f mg/dL", static_cast<double>(g.ca_mgdl));
        std::snprintf(v2, sizeof(v2), "%.1f g/dL",  static_cast<double>(g.alb_gdl));
        draw_stepper(1, 80, 28, "Ölçülen Ca", v1, t.warn, 3);
        draw_stepper(2, 80, 28, "Albümin",    v2, t.ok,   4);
    } else if (g.calc_mode == 1) {
        std::snprintf(v1, sizeof(v1), "%d mEq/L", g.na_meq);
        std::snprintf(v2, sizeof(v2), "%d mg/dL", g.glu_mgdl);
        draw_stepper(1, 80, 28, "Ölçülen Na", v1, t.warn, 3);
        draw_stepper(2, 80, 28, "Kan Şekeri", v2, t.danger, 4);
    } else if (g.calc_mode == 2) {
        std::snprintf(v1, sizeof(v1), "%d yaş", g.age_yr);
        std::snprintf(v2, sizeof(v2), "%.1f mg/dL", static_cast<double>(g.cr_mgdl));
        std::snprintf(v3, sizeof(v3), "%d kg (%s)", g.weight_kg, g.female ? "K" : "E");
        draw_stepper(1, 80, 28, "Yaş",       v1, t.text_primary, 3);
        draw_stepper(2, 80, 28, "Kreatinin", v2, t.danger, 4);
        draw_stepper(3, 80, 28, "Kilo/Cins", v3, t.ok, 5);
    } else if (g.calc_mode == 3) {
        std::snprintf(v1, sizeof(v1), "%d kg", g.weight_kg);
        std::snprintf(v2, sizeof(v2), "%d cm", g.height_cm);
        draw_stepper(1, 80, 28, "Kilo", v1, t.accent, 3);
        draw_stepper(2, 80, 28, "Boy",  v2, t.ok, 4);
    } else {
        std::snprintf(v1, sizeof(v1), "%d mmHg", g.sbp);
        std::snprintf(v2, sizeof(v2), "%d mmHg", g.dbp);
        draw_stepper(1, 80, 28, "Sistolik",  v1, t.danger, 3);
        draw_stepper(2, 80, 28, "Diyastolik",v2, t.ecg_caliper, 4);
    }
    font::draw_line("←/→: Değiştir · eGFR'de A: Cinsiyet (E/K)", 160.0f, 196.0f, 0.46f, false, t.text_muted, font::Align::Center, 306.0f);
}

} // namespace app_ui
} // namespace acil3ds
