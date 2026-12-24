#include "app_ui.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <ctime>
#include <string>
#include <vector>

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
#define KEY_ZL     (1u << 14)
#define KEY_ZR     (1u << 15)
#endif

namespace acil3ds {
namespace app_ui {

namespace {

constexpr int kRowH    = 38;
constexpr int kRowStep = 40;
constexpr int kListY   = 54;
constexpr int kVisRows = 3;

void poll_telemetry(UiContext& ctx) {
    std::time_t now = std::time(nullptr);
    std::tm* lt = std::localtime(&now);
    if (lt) {
        ctx.clock_hour = lt->tm_hour;
        ctx.clock_min  = lt->tm_min;
    }
#ifdef __3DS__
    if (ctx.ptmu_ready) {
        u8 lvl = 5, chg = 0;
        if (R_SUCCEEDED(PTMU_GetBatteryLevel(&lvl))) ctx.battery_level = lvl;
        if (R_SUCCEEDED(PTMU_GetBatteryChargeState(&chg))) ctx.charging = (chg != 0);
    }
#endif
}

void open_search(UiContext& ctx, bool prompt_now) {
    ctx.modal        = UiModal::GlobalSearch;
    ctx.modal_cursor = 0;
    ctx.modal_scroll = 0;
    if (prompt_now) {
        std::string q;
        if (input::swkbd_prompt("Klinik, muayene, lab veya ilaç ara...", ctx.search_query, q, 48)) {
            ctx.search_query = q;
        }
    }
    ctx.search_hits = search::query_all(ctx.search_query);
}

void jump_to_search_hit(UiContext& ctx, const SearchHit& hit) {
    ctx.modal = UiModal::None;
    if (hit.kind == SearchKind::Clinic) {
        ctx.active_tab       = MainTab::Clinic;
        ctx.clinic_group     = kClinicTopics[hit.index].group;
        ctx.clinic_bar_focus = false;
        auto items = ctx.clinic_in_group();
        ctx.clinic_cursor = 0;
        for (size_t i = 0; i < items.size(); ++i) {
            if (items[i] == hit.index) { ctx.clinic_cursor = static_cast<int>(i); break; }
        }
        ctx.clinic_scroll = std::max(0, ctx.clinic_cursor - 1);
        ctx.clinic_detail = true;
        ctx.clinic_pt_scr = 0;
    } else if (hit.kind == SearchKind::Skill) {
        ctx.active_tab      = MainTab::Skills;
        ctx.skill_group     = kSkillTopics[hit.index].group;
        ctx.skill_bar_focus = false;
        auto items = ctx.skill_in_group();
        ctx.skill_cursor = 0;
        for (size_t i = 0; i < items.size(); ++i) {
            if (items[i] == hit.index) { ctx.skill_cursor = static_cast<int>(i); break; }
        }
        ctx.skill_scroll = std::max(0, ctx.skill_cursor - 1);
        ctx.skill_detail = true;
        ctx.skill_pt_scr = 0;
    } else if (hit.kind == SearchKind::Drug) {
        ctx.active_tab  = MainTab::Drugs;
        ctx.lab_sub     = LabSubMode::Drugs;
        ctx.lab_cursor  = 2;
        ctx.drug_cat    = -1;
        ctx.drug_cursor = static_cast<int>(hit.index);
        ctx.drug_scroll = std::max(0, ctx.drug_cursor - 1);
        ctx.drug_detail = true;
    }
}

void update_settings_modal(UiContext& ctx) {
    constexpr int kCount = 6;
    const InputState& in = ctx.input;
    if (in.down & (KEY_B | KEY_START)) { persist_if_dirty(ctx); ctx.modal = UiModal::None; return; }
    if ((in.repeat & KEY_DDOWN) && ctx.modal_cursor + 1 < kCount) { ++ctx.modal_cursor; audio::play_tick(ctx.config.sound_enabled); }
    if ((in.repeat & KEY_DUP)   && ctx.modal_cursor > 0)          { --ctx.modal_cursor; audio::play_tick(ctx.config.sound_enabled); }

    int dir = (in.down & (KEY_A | KEY_DRIGHT)) ? 1 : ((in.down & KEY_DLEFT) ? -1 : 0);
    if (in.touch_up) {
        if (Rect{8, 4, 52, 20}.contains(in.last_tx, in.last_ty)) { persist_if_dirty(ctx); ctx.modal = UiModal::None; return; }
        for (int i = 0; i < kCount; ++i) {
            if (Rect{14, 34 + i * 31, 292, 27}.contains(in.last_tx, in.last_ty)) { ctx.modal_cursor = i; dir = 1; break; }
        }
    }
    if (dir != 0) {
        audio::play_tick(ctx.config.sound_enabled);
        if (ctx.modal_cursor == 0) {
            ctx.config.theme = static_cast<ThemeMode>((static_cast<int>(ctx.config.theme) + (dir > 0 ? 1 : (kThemeCount - 1))) % kThemeCount);
            ctx.dirty_save = true;
        } else if (ctx.modal_cursor == 1) {
            ctx.config.sound_enabled = !ctx.config.sound_enabled;
            ctx.dirty_save = true;
        } else if (ctx.modal_cursor == 2) {
            ctx.config.depth_3d = !ctx.config.depth_3d;
            ctx.dirty_save = true;
        } else if (ctx.modal_cursor == 3) {
            ctx.modal = UiModal::ControlsHelp;
            return;
        } else if (ctx.modal_cursor == 4) {
            ctx.stats = UserStats{};
            ctx.dirty_save = true;
            ctx.show_toast("Pratik istatistikleri sıfırlandı.");
        } else if (ctx.modal_cursor == 5) {
            persist_if_dirty(ctx);
            ctx.should_exit = true;
        }
        persist_if_dirty(ctx);
    }
}

void update_search_modal(UiContext& ctx) {
    const InputState& in = ctx.input;
    if (in.down & (KEY_B | KEY_SELECT)) { ctx.modal = UiModal::None; return; }
    if (in.down & KEY_X) {
        audio::play_tick(ctx.config.sound_enabled);
        std::string q;
        if (input::swkbd_prompt("Klinik, muayene, lab veya ilaç ara...", ctx.search_query, q, 48)) {
            ctx.search_query = q;
            ctx.search_hits  = search::query_all(ctx.search_query);
            ctx.modal_cursor = 0; ctx.modal_scroll = 0;
        }
        return;
    }

    int cnt = static_cast<int>(ctx.search_hits.size());
    if (ctx.modal_cursor >= cnt) ctx.modal_cursor = std::max(0, cnt - 1);
    if ((in.repeat & KEY_DDOWN) && ctx.modal_cursor + 1 < cnt) { ++ctx.modal_cursor; audio::play_tick(ctx.config.sound_enabled); }
    if ((in.repeat & KEY_DUP)   && ctx.modal_cursor > 0)       { --ctx.modal_cursor; audio::play_tick(ctx.config.sound_enabled); }
    if (ctx.modal_cursor < ctx.modal_scroll) ctx.modal_scroll = ctx.modal_cursor;
    if (ctx.modal_cursor >= ctx.modal_scroll + 4) ctx.modal_scroll = ctx.modal_cursor - 3;

    if ((in.down & KEY_A) && cnt > 0) {
        audio::play_confirm(ctx.config.sound_enabled);
        jump_to_search_hit(ctx, ctx.search_hits[static_cast<size_t>(ctx.modal_cursor)]);
        return;
    }
    if (in.touch_up) {
        if (Rect{8, 4, 52, 20}.contains(in.last_tx, in.last_ty)) { ctx.modal = UiModal::None; return; }
        if (Rect{64, 4, 248, 20}.contains(in.last_tx, in.last_ty)) {
            audio::play_tick(ctx.config.sound_enabled);
            std::string q;
            if (input::swkbd_prompt("Klinik, muayene, lab veya ilaç ara...", ctx.search_query, q, 48)) {
                ctx.search_query = q;
                ctx.search_hits  = search::query_all(ctx.search_query);
                ctx.modal_cursor = 0; ctx.modal_scroll = 0;
            }
            return;
        }
        for (int v = 0; v < 4; ++v) {
            int idx = ctx.modal_scroll + v;
            if (idx >= cnt) break;
            if (Rect{10, 32 + v * 44, 300, 38}.contains(in.last_tx, in.last_ty)) {
                if (ctx.modal_cursor == idx) {
                    audio::play_confirm(ctx.config.sound_enabled);
                    jump_to_search_hit(ctx, ctx.search_hits[static_cast<size_t>(idx)]);
                } else {
                    ctx.modal_cursor = idx; audio::play_tick(ctx.config.sound_enabled);
                }
                break;
            }
        }
    }
}

void render_header(const UiContext& ctx, const ThemeTokens& t) {
    ui::fill_rect(0, 0, theme::kBottomWidth, theme::kHeaderHeight, t.surface);
    ui::hline(0, theme::kHeaderHeight - 1, theme::kBottomWidth, t.border);

    const char* title = "Klinik El Kitabı (67)";
    if (ctx.active_tab == MainTab::Skills)        title = "Beceri, Görüntü & Lab";
    else if (ctx.active_tab == MainTab::Drugs)    title = "İlaç, AKG & Hesap";
    else if (ctx.active_tab == MainTab::Practice) title = "Pratik & Uygulama";
    font::draw_line(title, 8.0f, 6.0f, 0.60f, true, t.text_primary, font::Align::Left, 182.0f);

    ui::draw_card(194, 3, 34, 20, ctx.config.sound_enabled ? t.accent : t.border,
                  ctx.config.sound_enabled ? t.accent_subtle : t.bg, t.surface);
    font::draw_line("Ses", 211.0f, 6.0f, 0.50f, ctx.config.sound_enabled,
                    ctx.config.sound_enabled ? t.accent : t.text_muted, font::Align::Center, 30.0f);

    ui::draw_card(232, 3, 38, 20, t.border, t.bg, t.surface);
    font::draw_line("Ara", 251.0f, 6.0f, 0.50f, true, t.text_secondary, font::Align::Center, 34.0f);

    ui::draw_card(274, 3, 40, 20, t.border, t.bg, t.surface);
    font::draw_line("Ayar", 294.0f, 6.0f, 0.50f, true, t.text_secondary, font::Align::Center, 36.0f);
}

void render_tab_bar(const UiContext& ctx, const ThemeTokens& t) {
    const int y = theme::kBottomHeight - theme::kTabBarHeight;
    ui::fill_rect(0, y, theme::kBottomWidth, theme::kTabBarHeight, t.surface);
    ui::hline(0, y, theme::kBottomWidth, t.border);

    static constexpr const char* kTabs[kMainTabCount] = {"Klinik", "Beceri", "İlaç", "Pratik"};
    const int tw = theme::kBottomWidth / kMainTabCount;
    for (int i = 0; i < kMainTabCount; ++i) {
        bool act = (static_cast<int>(ctx.active_tab) == i);
        int x = i * tw;
        if (act) ui::fill_rect(x + 8, y, tw - 16, 3, t.accent);
        font::draw_line(kTabs[i], static_cast<float>(x + tw / 2), static_cast<float>(y + 8),
                        0.60f, act, act ? t.accent : t.text_secondary, font::Align::Center, static_cast<float>(tw - 4));
    }
}

void render_clinic_tab(const UiContext& ctx, const ThemeTokens& t) {
    Color ink = theme::ink_on_accent(t.mode);
    if (ctx.clinic_detail) {
        const auto& tp = ctx.current_clinic();
        ui::draw_card(8, 30, 56, 20, t.border, t.surface, t.bg);
        font::draw_line("← Liste", 36.0f, 34.0f, 0.52f, true, t.text_primary, font::Align::Center, 52.0f);
        font::draw_line(tp.title, 152.0f, 34.0f, 0.50f, true, urgency_color(tp.urgency, t), font::Align::Center, 168.0f);

        const char* act_l = "Uygulama";
        if (tp.visual == TopicVisual::AbgMeter) act_l = "AKG Lab";
        else if (tp.visual == TopicVisual::BurnRule9) act_l = "Yanık Hes.";
        else if (tp.visual == TopicVisual::LabPanel)  act_l = "Genel Hes.";
        ui::draw_card(240, 30, 72, 20, t.accent, t.accent, t.bg);
        font::draw_line(act_l, 276.0f, 34.0f, 0.46f, true, ink, font::Align::Center, 68.0f);

        ui::draw_card(8, 54, 304, 148, t.border, t.surface, t.bg);
        float y = 60.0f - static_cast<float>(ctx.clinic_pt_scr * 28);
        for (int i = 0; i < static_cast<int>(tp.point_count); ++i) {
            if (y >= 56.0f && y <= 188.0f) ui::fill_rect(14, static_cast<int>(y + 4), 4, 4, urgency_color(tp.urgency, t));
            float h = font::draw_wrapped(tp.points[i], 23.0f, y, 282.0f, 56.0f, 198.0f, 0.52f, false, t.text_primary);
            y += h + 4.0f;
        }
        font::draw_line("↑/↓: Metni kaydır · A: İlgili Araç/Pratik · B: Liste", 160.0f, 200.0f, 0.43f, false, t.text_muted, font::Align::Center, 304.0f);
        return;
    }

    // 6-Category Clean Switcher Bar (← Kategori [n/6] →) — never cramped!
    int gidx = static_cast<int>(ctx.clinic_group);
    ui::draw_card(8,   30, 34, 20, t.border, t.surface, t.bg);
    font::draw_line("←", 25.0f, 33.0f, 0.62f, true, t.accent, font::Align::Center, 28.0f);
    ui::draw_card(46,  30, 228, 20, t.accent, ctx.clinic_bar_focus ? t.accent : t.accent_subtle, t.bg);
    if (ctx.clinic_bar_focus) draw_focus_ring(46, 30, 228, 20, t.warn);
    char gbuf[48];
    std::snprintf(gbuf, sizeof(gbuf), "%d/6: %s", gidx + 1, clinic_group_name_tr(ctx.clinic_group));
    font::draw_line(gbuf, 160.0f, 34.0f, 0.52f, true, ctx.clinic_bar_focus ? ink : t.accent, font::Align::Center, 220.0f);
    ui::draw_card(278, 30, 34, 20, t.border, t.surface, t.bg);
    font::draw_line("→", 295.0f, 33.0f, 0.62f, true, t.accent, font::Align::Center, 28.0f);

    auto items = ctx.clinic_in_group();
    int cnt = static_cast<int>(items.size());
    for (int v = 0; v < kVisRows; ++v) {
        int idx = ctx.clinic_scroll + v;
        if (idx >= cnt) break;
        const auto& tp = kClinicTopics[items[static_cast<size_t>(idx)]];
        int y = kListY + v * kRowStep;
        bool sel = (!ctx.clinic_bar_focus && idx == ctx.clinic_cursor);
        Color uc = urgency_color(tp.urgency, t);

        ui::draw_card(8, y, 304, kRowH, sel ? uc : t.border, sel ? t.surface_alt : t.surface, t.bg);
        if (sel) draw_focus_ring(8, y, 304, kRowH, t.warn);
        ui::fill_rect(9, y + 4, 3, kRowH - 8, uc);
        ui::draw_card(16, y + 9, 54, 19, uc, blend_color(t.surface, uc, 28), sel ? t.surface_alt : t.surface);
        font::draw_line(tp.badge, 43.0f, static_cast<float>(y + 12), 0.44f, true, uc, font::Align::Center, 50.0f);
        font::draw_line(tp.title, 76.0f, static_cast<float>(y + 5),  0.58f, sel, t.text_primary, font::Align::Left, 214.0f);
        font::draw_line(tp.subtitle, 76.0f, static_cast<float>(y + 21), 0.46f, false, t.text_muted, font::Align::Left, 214.0f);
        font::draw_line("→", 304.0f, static_cast<float>(y + 11), 0.62f, true, uc, font::Align::Right, 16.0f);
    }
    if (cnt > kVisRows) {
        int th = kVisRows * kRowStep - 2;
        int bh = std::max(14, (th * kVisRows) / cnt);
        int by = kListY + ((th - bh) * ctx.clinic_scroll) / std::max(1, cnt - kVisRows);
        ui::fill_rect(315, by, 2, bh, t.border_strong);
    }
    font::draw_line("←/→: 6 Bölüm (Acil·Travma·Zehir·Dahiliye·Fizyoloji·UÇEP)", 160.0f, 195.0f, 0.44f, false, t.text_muted, font::Align::Center, 308.0f);
}

void render_skills_tab(const UiContext& ctx, const ThemeTokens& t) {
    Color ink = theme::ink_on_accent(t.mode);
    if (ctx.skill_detail) {
        const auto& tp = ctx.current_skill();
        ui::draw_card(8, 30, 56, 20, t.border, t.surface, t.bg);
        font::draw_line("← Liste", 36.0f, 34.0f, 0.52f, true, t.text_primary, font::Align::Center, 52.0f);
        font::draw_line(tp.title, 152.0f, 34.0f, 0.50f, true, t.accent, font::Align::Center, 168.0f);

        const char* act_l = (tp.group == SkillGroup::Imaging || tp.group == SkillGroup::Labs) ? "Vaka Avı" : "Uygulama";
        ui::draw_card(240, 30, 72, 20, t.accent, t.accent, t.bg);
        font::draw_line(act_l, 276.0f, 34.0f, 0.48f, true, ink, font::Align::Center, 68.0f);

        ui::draw_card(8, 54, 304, 148, t.border, t.surface, t.bg);
        float y = 60.0f - static_cast<float>(ctx.skill_pt_scr * 28);
        for (int i = 0; i < static_cast<int>(tp.point_count); ++i) {
            if (y >= 56.0f && y <= 188.0f) ui::fill_rect(14, static_cast<int>(y + 4), 4, 4, t.accent);
            float h = font::draw_wrapped(tp.points[i], 23.0f, y, 282.0f, 56.0f, 198.0f, 0.52f, false, t.text_primary);
            y += h + 4.0f;
        }
        font::draw_line("↑/↓: Metni kaydır · A: İlgili Pratik · B: Liste", 160.0f, 200.0f, 0.43f, false, t.text_muted, font::Align::Center, 304.0f);
        return;
    }

    for (int g = 0; g < kSkillGroupCount; ++g) {
        bool act = (static_cast<int>(ctx.skill_group) == g);
        int gx = 8 + g * 77;
        ui::draw_card(gx, 30, 73, 20, act ? t.accent : t.border, act ? t.accent : t.surface, t.bg);
        if (act && ctx.skill_bar_focus) draw_focus_ring(gx, 30, 73, 20, t.warn);
        font::draw_line(skill_group_name_tr(static_cast<SkillGroup>(g)), static_cast<float>(gx + 36), 34.0f, 0.50f, act, act ? ink : t.text_secondary, font::Align::Center, 68.0f);
    }

    auto items = ctx.skill_in_group();
    int cnt = static_cast<int>(items.size());
    for (int v = 0; v < kVisRows; ++v) {
        int idx = ctx.skill_scroll + v;
        if (idx >= cnt) break;
        const auto& tp = kSkillTopics[items[static_cast<size_t>(idx)]];
        int y = kListY + v * kRowStep;
        bool sel = (!ctx.skill_bar_focus && idx == ctx.skill_cursor);

        ui::draw_card(8, y, 304, kRowH, sel ? t.accent : t.border, sel ? t.surface_alt : t.surface, t.bg);
        if (sel) draw_focus_ring(8, y, 304, kRowH, t.warn);
        ui::draw_card(14, y + 9, 56, 19, t.accent, t.accent_subtle, sel ? t.surface_alt : t.surface);
        font::draw_line(tp.badge, 42.0f, static_cast<float>(y + 12), 0.43f, true, t.accent, font::Align::Center, 52.0f);
        font::draw_line(tp.title, 76.0f, static_cast<float>(y + 5),  0.58f, sel, t.text_primary, font::Align::Left, 214.0f);
        font::draw_line(tp.subtitle, 76.0f, static_cast<float>(y + 21), 0.46f, false, t.text_muted, font::Align::Left, 214.0f);
        font::draw_line("→", 304.0f, static_cast<float>(y + 11), 0.62f, true, t.accent, font::Align::Right, 16.0f);
    }
    if (cnt > kVisRows) {
        int th = kVisRows * kRowStep - 2;
        int bh = std::max(14, (th * kVisRows) / cnt);
        int by = kListY + ((th - bh) * ctx.skill_scroll) / std::max(1, cnt - kVisRows);
        ui::fill_rect(315, by, 2, bh, t.border_strong);
    }
    font::draw_line("22 Muayene · 10 Girişim · 12 Görüntüleme · 12 Lab Paneli", 160.0f, 195.0f, 0.45f, false, t.text_muted, font::Align::Center, 308.0f);
}

void render_search_modal(const UiContext& ctx, const ThemeTokens& t) {
    ui::fill_rect(0, 0, theme::kBottomWidth, theme::kBottomHeight, t.bg);
    ui::fill_rect(0, 0, theme::kBottomWidth, 28, t.surface);
    ui::hline(0, 27, theme::kBottomWidth, t.border);

    ui::draw_card(8, 4, 52, 20, t.border, t.bg, t.surface);
    font::draw_line("← Geri", 34.0f, 7.0f, 0.56f, true, t.text_primary, font::Align::Center, 46.0f);

    ui::draw_card(64, 4, 248, 20, t.accent, t.bg, t.surface);
    const char* q = ctx.search_query.empty() ? "239 Kartta Ara (Klinik · Beceri · İlaç)..." : ctx.search_query.c_str();
    font::draw_line(q, 72.0f, 7.0f, 0.50f, !ctx.search_query.empty(), ctx.search_query.empty() ? t.text_muted : t.text_primary, font::Align::Left, 232.0f);

    int cnt = static_cast<int>(ctx.search_hits.size());
    if (cnt == 0) {
        font::draw_line(ctx.search_query.empty() ? "67 Klinik, 56 Beceri/Lab ve 116 İlaç/Reçetede anında ara!" : "Sonuç bulunamadı.",
                        160.0f, 114.0f, 0.52f, false, t.text_muted, font::Align::Center, 290.0f);
        return;
    }
    for (int v = 0; v < 4; ++v) {
        int idx = ctx.modal_scroll + v;
        if (idx >= cnt) break;
        const auto& h = ctx.search_hits[static_cast<size_t>(idx)];
        int y = 32 + v * 44;
        bool sel = (idx == ctx.modal_cursor);
        Color kc = (h.kind == SearchKind::Clinic) ? t.danger : ((h.kind == SearchKind::Drug) ? t.ok : t.accent);
        const char* kt = (h.kind == SearchKind::Clinic) ? "KLN" : ((h.kind == SearchKind::Drug) ? "İLÇ" : "BCR");
        ui::draw_card(10, y, 300, 38, sel ? kc : t.border, sel ? t.surface_alt : t.surface, t.bg);
        if (sel) draw_focus_ring(10, y, 300, 38, t.warn);
        ui::draw_card(16, y + 9, 30, 19, kc, t.bg, sel ? t.surface_alt : t.surface);
        font::draw_line(kt, 31.0f, static_cast<float>(y + 12), 0.44f, true, kc, font::Align::Center, 26.0f);
        font::draw_line(h.title, 52.0f, static_cast<float>(y + 5),  0.58f, sel, t.text_primary, font::Align::Left, 248.0f);
        font::draw_line(h.sub,   52.0f, static_cast<float>(y + 21), 0.46f, false, t.text_muted, font::Align::Left, 248.0f);
    }
    font::draw_line("A / Çift dokun: Aç   X: Yeni arama   B: Kapat", 160.0f, 222.0f, 0.48f, false, t.text_muted, font::Align::Center, 306.0f);
}

void render_settings_modal(const UiContext& ctx, const ThemeTokens& t) {
    constexpr int kCount = 6;
    ui::fill_rect(0, 0, theme::kBottomWidth, theme::kBottomHeight, t.bg);
    ui::fill_rect(0, 0, theme::kBottomWidth, 28, t.surface);
    ui::hline(0, 27, theme::kBottomWidth, t.border);

    ui::draw_card(8, 4, 52, 20, t.border, t.bg, t.surface);
    font::draw_line("← Geri", 34.0f, 7.0f, 0.56f, true, t.text_primary, font::Align::Center, 46.0f);
    font::draw_line("Ayarlar · Acil3DS v2.0", 184.0f, 7.0f, 0.62f, true, t.text_primary, font::Align::Center, 220.0f);

    const char* labels[kCount] = {
        "Klinik Tema (12)", "Sesler & Oskültasyon", "3D Derinlik (Üst)",
        "Tuş Kısayolları Rehberi", "İstatistikleri Sıfırla", "Kaydet ve Çık"
    };
    const char* vals[kCount] = {
        theme::theme_name_tr(ctx.config.theme),
        ctx.config.sound_enabled ? "Açık" : "Kapalı",
        ctx.config.depth_3d ? "Açık" : "Kapalı",
        "Göster →", "Sıfırla", "Çıkış"
    };
    for (int i = 0; i < kCount; ++i) {
        bool sel = (ctx.modal_cursor == i);
        bool dng = (i >= 4);
        int y = 34 + i * 31;
        ui::draw_card(14, y, 292, 27, sel ? (dng ? t.danger : t.accent) : t.border, sel ? t.surface_alt : t.surface, t.bg);
        if (sel) draw_focus_ring(14, y, 292, 27, t.warn);
        font::draw_line(labels[i], 24.0f, static_cast<float>(y + 6), 0.56f, sel, dng ? t.danger : t.text_primary, font::Align::Left, 174.0f);
        font::draw_line(vals[i], 296.0f, static_cast<float>(y + 6), 0.56f, true, dng ? t.danger : t.accent, font::Align::Right, 116.0f);
    }
    font::draw_line("←/→ veya A: Değiştir · Kayıtlar sdmc:/3ds/Acil3DS", 160.0f, 224.0f, 0.46f, false, t.text_muted, font::Align::Center, 306.0f);
}

void render_controls_help_modal(const ThemeTokens& t) {
    ui::fill_rect(0, 0, theme::kBottomWidth, theme::kBottomHeight, t.bg);
    ui::fill_rect(0, 0, theme::kBottomWidth, 28, t.surface);
    ui::hline(0, 27, theme::kBottomWidth, t.border);
    ui::draw_card(8, 4, 52, 20, t.border, t.bg, t.surface);
    font::draw_line("← Geri", 34.0f, 7.0f, 0.56f, true, t.text_primary, font::Align::Center, 46.0f);
    font::draw_line("Tuş Kısayolları (Old/New 3DS)", 186.0f, 7.0f, 0.58f, true, t.accent, font::Align::Center, 224.0f);

    ui::draw_card(10, 34, 300, 176, t.border, t.surface, t.bg);
    static constexpr const char* kKeys[7] = {
        "L / R (veya ZL/ZR): 4 Ana Sekme Arası Geçiş",
        "D-Pad ↑/↓: Liste / Üst Sekme Barı / Metin Kaydır",
        "D-Pad ←/→: 6 Klinik · 4 Beceri · 11 İlaç Kategorisi",
        "A / B: Aç / İşaretle / Palpe Et · B: Geri Dön",
        "Circle Pad: Stetoskop & Girişim İmleci Hareketi",
        "X: Favori / Sıfırla / Ön-Sırt Değiştir / Tanı",
        "SELECT: 239 Kartta Global Arama · START: Ayarlar"
    };
    for (int i = 0; i < 7; ++i) {
        font::draw_line(kKeys[i], 18.0f, static_cast<float>(44 + i * 22), 0.49f, i == 0 || i == 6,
                        (i == 0 || i == 6) ? t.accent : t.text_primary, font::Align::Left, 284.0f);
    }
    font::draw_line("B veya dokunarak dön", 160.0f, 220.0f, 0.48f, false, t.text_muted, font::Align::Center, 280.0f);
}

} // namespace

void persist_if_dirty(UiContext& ctx) {
    if (ctx.dirty_save) {
        storage::save_all(ctx.config, ctx.stats, ctx.storage_root);
        ctx.dirty_save = false;
    }
}

void init(UiContext& ctx, const std::string& root_dir) {
    ctx.storage_root = root_dir;
    input::init(ctx.input);
    poll_telemetry(ctx);
    storage::load_all(ctx.config, ctx.stats, ctx.storage_root);
}

void shutdown(UiContext& ctx) { persist_if_dirty(ctx); }
void on_suspend(UiContext& ctx) { persist_if_dirty(ctx); }

void update(UiContext& ctx) {
    ++ctx.frame_tick;
    ctx.sim_time += (1.0 / 60.0);
    if (ctx.toast_frames > 0) --ctx.toast_frames;
    if ((ctx.frame_tick % 120u) == 0u) poll_telemetry(ctx);

    if (ctx.active_tab == MainTab::Practice && ctx.hands_on == HandsOnMode::LungAuscult &&
        !ctx.lung_sim.choosing_dx && !ctx.lung_sim.answered && ctx.modal == UiModal::None) {
        if (ctx.lung_timer <= 0) {
            static constexpr int kSoundIdx[6] = {1, 3, 2, 4, 5, 0};
            int k = kSoundIdx[ctx.lung_sim.case_idx % 6];
            if (ctx.lung_sim.case_idx % 6 == 4 && ctx.lung_sim.cur_x <= 88) k = 0;
            audio::play_lung_cycle(ctx.config.sound_enabled, k, ctx.lung_sim.proximity);
            ctx.lung_timer = 100;
        } else {
            --ctx.lung_timer;
        }
    } else {
        ctx.lung_timer = 15;
    }

    input::poll(ctx.input);
    const InputState& in = ctx.input;

    if (ctx.modal == UiModal::ControlsHelp) {
        if ((in.down & (KEY_B | KEY_A | KEY_START)) || in.touch_up) {
            ctx.modal = UiModal::Settings; audio::play_tick(ctx.config.sound_enabled);
        }
        return;
    }
    if (ctx.modal == UiModal::Settings)     { update_settings_modal(ctx); return; }
    if (ctx.modal == UiModal::GlobalSearch) { update_search_modal(ctx);   return; }

    if (in.down & KEY_START) {
        ctx.modal = UiModal::Settings; ctx.modal_cursor = 0;
        audio::play_tick(ctx.config.sound_enabled);
        return;
    }
    if (in.down & KEY_SELECT) {
        audio::play_tick(ctx.config.sound_enabled);
        open_search(ctx, true);
        return;
    }

    if (in.down & (KEY_L | KEY_ZL)) {
        ctx.active_tab = static_cast<MainTab>((static_cast<int>(ctx.active_tab) + kMainTabCount - 1) % kMainTabCount);
        audio::play_tick(ctx.config.sound_enabled);
        return;
    }
    if (in.down & (KEY_R | KEY_ZR)) {
        ctx.active_tab = static_cast<MainTab>((static_cast<int>(ctx.active_tab) + 1) % kMainTabCount);
        audio::play_tick(ctx.config.sound_enabled);
        return;
    }

    if (in.touch_up) {
        if (Rect{194, 3, 34, 20}.contains(in.last_tx, in.last_ty)) {
            ctx.config.sound_enabled = !ctx.config.sound_enabled;
            ctx.dirty_save = true; persist_if_dirty(ctx);
            ctx.show_toast(ctx.config.sound_enabled ? "Sesler açık." : "Sesler kapalı.");
            audio::play_tick(ctx.config.sound_enabled);
            return;
        }
        if (Rect{232, 3, 38, 20}.contains(in.last_tx, in.last_ty)) {
            audio::play_tick(ctx.config.sound_enabled); open_search(ctx, true); return;
        }
        if (Rect{274, 3, 40, 20}.contains(in.last_tx, in.last_ty)) {
            ctx.modal = UiModal::Settings; ctx.modal_cursor = 0;
            audio::play_tick(ctx.config.sound_enabled); return;
        }
        if (in.last_ty >= theme::kBottomHeight - theme::kTabBarHeight) {
            int tab = in.last_tx / (theme::kBottomWidth / kMainTabCount);
            if (tab >= 0 && tab < kMainTabCount) {
                ctx.active_tab = static_cast<MainTab>(tab);
                audio::play_tick(ctx.config.sound_enabled);
                return;
            }
        }
    }

    // ---- TAB 1: KLİNİK (67 Cards in 6 Categories) ----
    if (ctx.active_tab == MainTab::Clinic) {
        if (ctx.clinic_detail) {
            const auto& tp = ctx.current_clinic();
            if (in.down & KEY_B) { ctx.clinic_detail = false; ctx.clinic_pt_scr = 0; audio::play_tick(ctx.config.sound_enabled); return; }
            int max_scr = std::max(0, static_cast<int>(tp.point_count) - 3);
            if ((in.repeat & KEY_DDOWN) && ctx.clinic_pt_scr < max_scr) { ++ctx.clinic_pt_scr; audio::play_tick(ctx.config.sound_enabled); }
            if ((in.repeat & KEY_DUP)   && ctx.clinic_pt_scr > 0)       { --ctx.clinic_pt_scr; audio::play_tick(ctx.config.sound_enabled); }
            auto jump_linked = [&]() {
                if (tp.visual == TopicVisual::AbgMeter)           { ctx.active_tab = MainTab::Drugs; ctx.lab_sub = LabSubMode::Abg; ctx.lab_cursor = 1; }
                else if (tp.visual == TopicVisual::BurnRule9)     { ctx.active_tab = MainTab::Drugs; ctx.lab_sub = LabSubMode::Tools; ctx.tool_kind = ToolKind::Burn; ctx.lab_cursor = 2; }
                else if (tp.visual == TopicVisual::LabPanel)      { ctx.active_tab = MainTab::Drugs; ctx.lab_sub = LabSubMode::Tools; ctx.tool_kind = ToolKind::General; ctx.lab_cursor = 2; }
                else if (tp.visual == TopicVisual::Abdomen9Quad)  launch_hands_on(ctx, HandsOnMode::AbdomenPalp);
                else if (tp.visual == TopicVisual::LungAuscult)   launch_hands_on(ctx, HandsOnMode::LungAuscult);
                else if (tp.visual == TopicVisual::PupilToxidrome)launch_hands_on(ctx, HandsOnMode::PupilTox);
                else                                              launch_hands_on(ctx, HandsOnMode::ProcTargets);
                audio::play_confirm(ctx.config.sound_enabled);
            };
            if (in.down & KEY_A) { jump_linked(); return; }
            if (in.touch_up) {
                if (Rect{8, 30, 56, 20}.contains(in.last_tx, in.last_ty))   { ctx.clinic_detail = false; ctx.clinic_pt_scr = 0; audio::play_tick(ctx.config.sound_enabled); return; }
                if (Rect{240, 30, 72, 20}.contains(in.last_tx, in.last_ty)) { jump_linked(); return; }
            }
            return;
        }
        auto items = ctx.clinic_in_group();
        int cnt = static_cast<int>(items.size());
        auto shift_g = [&](int dir) {
            ctx.clinic_group = static_cast<ClinicGroup>((static_cast<int>(ctx.clinic_group) + dir + kClinicGroupCount) % kClinicGroupCount);
            ctx.clinic_cursor = 0; ctx.clinic_scroll = 0;
            audio::play_tick(ctx.config.sound_enabled);
        };
        if (in.down & KEY_DLEFT)  { shift_g(-1); return; }
        if (in.down & KEY_DRIGHT) { shift_g(1);  return; }
        if (in.repeat & KEY_DDOWN) {
            if (ctx.clinic_bar_focus) { ctx.clinic_bar_focus = false; audio::play_tick(ctx.config.sound_enabled); }
            else if (ctx.clinic_cursor + 1 < cnt) { ++ctx.clinic_cursor; audio::play_tick(ctx.config.sound_enabled); }
        }
        if (in.repeat & KEY_DUP) {
            if (!ctx.clinic_bar_focus && ctx.clinic_cursor > 0) { --ctx.clinic_cursor; audio::play_tick(ctx.config.sound_enabled); }
            else if (!ctx.clinic_bar_focus && ctx.clinic_cursor == 0) { ctx.clinic_bar_focus = true; audio::play_tick(ctx.config.sound_enabled); }
        }
        if (ctx.clinic_cursor < ctx.clinic_scroll) ctx.clinic_scroll = ctx.clinic_cursor;
        if (ctx.clinic_cursor >= ctx.clinic_scroll + kVisRows) ctx.clinic_scroll = ctx.clinic_cursor - (kVisRows - 1);
        if ((in.down & KEY_A) && !ctx.clinic_bar_focus && cnt > 0) { ctx.clinic_detail = true; ctx.clinic_pt_scr = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.touch_up) {
            if (Rect{8,   30, 34, 20}.contains(in.last_tx, in.last_ty))  { ctx.clinic_bar_focus = false; shift_g(-1); return; }
            if (Rect{278, 30, 34, 20}.contains(in.last_tx, in.last_ty))  { ctx.clinic_bar_focus = false; shift_g(1);  return; }
            if (Rect{46,  30, 228, 20}.contains(in.last_tx, in.last_ty)) { ctx.clinic_bar_focus = false; shift_g(1);  return; }
            for (int v = 0; v < kVisRows; ++v) {
                int idx = ctx.clinic_scroll + v;
                if (idx >= cnt) break;
                if (Rect{8, kListY + v * kRowStep, 304, kRowH}.contains(in.last_tx, in.last_ty)) {
                    ctx.clinic_bar_focus = false;
                    if (ctx.clinic_cursor == idx) { ctx.clinic_detail = true; ctx.clinic_pt_scr = 0; }
                    else ctx.clinic_cursor = idx;
                    audio::play_tick(ctx.config.sound_enabled); return;
                }
            }
        }
        return;
    }

    // ---- TAB 2: BECERİ (56 Cards in 4 Categories) ----
    if (ctx.active_tab == MainTab::Skills) {
        if (ctx.skill_detail) {
            const auto& tp = ctx.current_skill();
            if (in.down & KEY_B) { ctx.skill_detail = false; ctx.skill_pt_scr = 0; audio::play_tick(ctx.config.sound_enabled); return; }
            int max_scr = std::max(0, static_cast<int>(tp.point_count) - 3);
            if ((in.repeat & KEY_DDOWN) && ctx.skill_pt_scr < max_scr) { ++ctx.skill_pt_scr; audio::play_tick(ctx.config.sound_enabled); }
            if ((in.repeat & KEY_DUP)   && ctx.skill_pt_scr > 0)       { --ctx.skill_pt_scr; audio::play_tick(ctx.config.sound_enabled); }
            auto jump_sim = [&]() {
                if (tp.group == SkillGroup::Imaging || tp.group == SkillGroup::Labs) launch_hands_on(ctx, HandsOnMode::LabRadCase);
                else if (tp.visual == TopicVisual::Abdomen9Quad)                     launch_hands_on(ctx, HandsOnMode::AbdomenPalp);
                else if (tp.visual == TopicVisual::LungAuscult)                      launch_hands_on(ctx, HandsOnMode::LungAuscult);
                else if (tp.visual == TopicVisual::PupilToxidrome)                   launch_hands_on(ctx, HandsOnMode::PupilTox);
                else                                                                 launch_hands_on(ctx, HandsOnMode::ProcTargets);
                audio::play_confirm(ctx.config.sound_enabled);
            };
            if (in.down & KEY_A) { jump_sim(); return; }
            if (in.touch_up) {
                if (Rect{8, 30, 56, 20}.contains(in.last_tx, in.last_ty))   { ctx.skill_detail = false; ctx.skill_pt_scr = 0; audio::play_tick(ctx.config.sound_enabled); return; }
                if (Rect{240, 30, 72, 20}.contains(in.last_tx, in.last_ty)) { jump_sim(); return; }
            }
            return;
        }
        auto items = ctx.skill_in_group();
        int cnt = static_cast<int>(items.size());
        if (in.down & KEY_DLEFT)  { ctx.skill_group = static_cast<SkillGroup>((static_cast<int>(ctx.skill_group) + 3) % 4); ctx.skill_cursor = 0; ctx.skill_scroll = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.down & KEY_DRIGHT) { ctx.skill_group = static_cast<SkillGroup>((static_cast<int>(ctx.skill_group) + 1) % 4); ctx.skill_cursor = 0; ctx.skill_scroll = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.repeat & KEY_DDOWN) {
            if (ctx.skill_bar_focus) { ctx.skill_bar_focus = false; audio::play_tick(ctx.config.sound_enabled); }
            else if (ctx.skill_cursor + 1 < cnt) { ++ctx.skill_cursor; audio::play_tick(ctx.config.sound_enabled); }
        }
        if (in.repeat & KEY_DUP) {
            if (!ctx.skill_bar_focus && ctx.skill_cursor > 0) { --ctx.skill_cursor; audio::play_tick(ctx.config.sound_enabled); }
            else if (!ctx.skill_bar_focus && ctx.skill_cursor == 0) { ctx.skill_bar_focus = true; audio::play_tick(ctx.config.sound_enabled); }
        }
        if (ctx.skill_cursor < ctx.skill_scroll) ctx.skill_scroll = ctx.skill_cursor;
        if (ctx.skill_cursor >= ctx.skill_scroll + kVisRows) ctx.skill_scroll = ctx.skill_cursor - (kVisRows - 1);
        if ((in.down & KEY_A) && !ctx.skill_bar_focus && cnt > 0) { ctx.skill_detail = true; ctx.skill_pt_scr = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.touch_up) {
            for (int g = 0; g < 4; ++g) {
                if (Rect{8 + g * 77, 30, 73, 20}.contains(in.last_tx, in.last_ty)) {
                    ctx.skill_group = static_cast<SkillGroup>(g); ctx.skill_cursor = 0; ctx.skill_scroll = 0; ctx.skill_bar_focus = false;
                    audio::play_tick(ctx.config.sound_enabled); return;
                }
            }
            for (int v = 0; v < kVisRows; ++v) {
                int idx = ctx.skill_scroll + v;
                if (idx >= cnt) break;
                if (Rect{8, kListY + v * kRowStep, 304, kRowH}.contains(in.last_tx, in.last_ty)) {
                    ctx.skill_bar_focus = false;
                    if (ctx.skill_cursor == idx) { ctx.skill_detail = true; ctx.skill_pt_scr = 0; }
                    else ctx.skill_cursor = idx;
                    audio::play_tick(ctx.config.sound_enabled); return;
                }
            }
        }
        return;
    }

    if (ctx.active_tab == MainTab::Drugs) { update_lab_tab(ctx); return; }
    update_practice_tab(ctx);
}

void render_bottom(const UiContext& ctx) {
    ThemeTokens t = theme::make_tokens(ctx.config.theme);

    if (ctx.modal == UiModal::ControlsHelp) { render_controls_help_modal(t); return; }
    if (ctx.modal == UiModal::Settings)     { render_settings_modal(ctx, t); return; }
    if (ctx.modal == UiModal::GlobalSearch) { render_search_modal(ctx, t);   return; }

    ui::fill_rect(0, 0, theme::kBottomWidth, theme::kBottomHeight, t.bg);
    render_header(ctx, t);

    switch (ctx.active_tab) {
        case MainTab::Clinic:   render_clinic_tab(ctx, t);   break;
        case MainTab::Skills:   render_skills_tab(ctx, t);   break;
        case MainTab::Drugs:    render_lab_tab(ctx, t);      break;
        case MainTab::Practice: render_practice_tab(ctx, t); break;
    }

    render_tab_bar(ctx, t);

    if (ctx.toast_frames > 0 && !ctx.toast_msg.empty()) {
        float tw = font::measure_width(ctx.toast_msg.c_str(), 0.54f, true) + 18.0f;
        if (tw > 296.0f) tw = 296.0f;
        int w = static_cast<int>(tw);
        int x = (theme::kBottomWidth - w) / 2;
        ui::draw_card(x, 182, w, 22, t.accent, t.surface, t.bg);
        font::draw_line(ctx.toast_msg.c_str(), 160.0f, 187.0f, 0.54f, true, t.text_primary, font::Align::Center, static_cast<float>(w - 10));
    }
}

} // namespace app_ui
} // namespace acil3ds
