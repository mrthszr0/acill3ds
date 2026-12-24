#include "app_ui.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

namespace acil3ds {
namespace app_ui {

void draw_body_outline(int ox, int oy, bool back_view, const ThemeTokens& t) {
    Color skin = theme::is_light(t.mode) ? blend_color(t.surface, t.warn, 20) : blend_color(t.surface, t.border_strong, 48);
    Color ol   = t.border_strong;
    Color gd   = blend_color(skin, t.accent, 110);

    // Head/Neck
    ui::draw_card(ox + 56, oy + 0,  28, 16, ol, skin, t.bg);
    // Arms
    ui::draw_card(ox + 4,   oy + 14, 24, 58, ol, skin, t.bg);
    ui::draw_card(ox + 112, oy + 14, 24, 58, ol, skin, t.bg);
    // Torso
    ui::draw_card(ox + 26,  oy + 14, 88, 102, ol, skin, t.bg);
    // Upper thighs (useful for IM Anaphylaxis vastus lateralis!)
    ui::draw_card(ox + 30,  oy + 114, 36, 36, ol, skin, t.bg);
    ui::draw_card(ox + 74,  oy + 114, 36, 36, ol, skin, t.bg);

    if (!back_view) {
        ui::draw_line(ox + 28, oy + 22, ox + 66, oy + 26, 2, ol);
        ui::draw_line(ox + 112, oy + 22, ox + 74, oy + 26, 2, ol);
        ui::fill_rect(ox + 68, oy + 24, 4, 46, ol);
        ui::hline(ox + 30, oy + 74, 80, gd); // Diaphragm / costal line
        font::draw_line("SAĞ", static_cast<float>(ox + 16),  static_cast<float>(oy + 98), 0.42f, true, t.text_muted, font::Align::Center, 24.0f);
        font::draw_line("SOL", static_cast<float>(ox + 124), static_cast<float>(oy + 98), 0.42f, true, t.text_muted, font::Align::Center, 24.0f);
    } else {
        ui::fill_rect(ox + 68, oy + 18, 4, 92, ol); // Spine
        ui::draw_card(ox + 34, oy + 24, 26, 34, gd, skin, skin);
        ui::draw_card(ox + 80, oy + 24, 26, 34, gd, skin, skin);
        font::draw_line("SIRT (ARKA)", static_cast<float>(ox + 70), static_cast<float>(oy + 102), 0.42f, true, t.text_muted, font::Align::Center, 72.0f);
    }
}

namespace {

void render_top_bar(const UiContext& ctx, const ThemeTokens& t) {
    ui::fill_rect(0, 0, theme::kTopWidth, 24, t.surface);
    ui::hline(0, 23, theme::kTopWidth, t.border);

    // Cute tiny red medical cross icon on top-left
    ui::fill_rect(10, 7, 3, 9, t.danger);
    ui::fill_rect(7, 10, 9, 3, t.danger);
    font::draw_line("Acil3DS", 22.0f, 5.0f, 0.68f, true, t.text_primary, font::Align::Left, 72.0f);

    const char* mode_s = "Klinik El Kitabı · 67 Konu · UÇEP";
    if (ctx.active_tab == MainTab::Skills)        mode_s = "Muayene · Girişim · Görüntü · Lab";
    else if (ctx.active_tab == MainTab::Drugs)    mode_s = "100 İlaç · 16 Reçete · AKG · 14 Skor";
    else if (ctx.active_tab == MainTab::Practice) mode_s = "Pratik · 128 Soru · 5 Canlı Simülasyon";
    font::draw_line(mode_s, 206.0f, 6.0f, 0.50f, false, t.text_secondary, font::Align::Center, 226.0f);

    char clk[10];
    std::snprintf(clk, sizeof(clk), "%02d:%02d", ctx.clock_hour, ctx.clock_min);
    font::draw_line(clk, 392.0f, 5.0f, 0.64f, true, t.text_secondary, font::Align::Right, 42.0f);
    ui::draw_battery(334, 8, ctx.battery_level, ctx.charging, t);
}

void draw_footer_card(const char* badge, const char* title, const char* sub, Color bdr, const ThemeTokens& t) {
    ui::draw_card(8, 190, 384, 44, bdr, t.surface, t.bg);
    if (badge && badge[0]) {
        ui::draw_card(14, 195, 58, 16, bdr, blend_color(t.surface, bdr, 34), t.surface);
        font::draw_line(badge, 43.0f, 197.0f, 0.46f, true, bdr, font::Align::Center, 54.0f);
        font::draw_line(title, 78.0f, 195.0f, 0.58f, true, t.text_primary, font::Align::Left, 308.0f);
    } else {
        font::draw_line(title, 16.0f, 195.0f, 0.60f, true, bdr, font::Align::Left, 368.0f);
    }
    font::draw_line(sub, 16.0f, 214.0f, 0.48f, false, t.text_secondary, font::Align::Left, 368.0f);
}

void render_abg_top(const UiContext& ctx, const ThemeTokens& t) {
    const auto& s = ctx.abg;
    AbgAnalysis a = engine::analyze_abg(s);
    Color uc = urgency_color(a.urgency, t);

    // Top-left live pH Gauge & Numeric Values Card
    ui::draw_card(8, 28, 384, 158, uc, t.surface, t.bg);
    char phs[24], p2s[28], hcs[28], ags[36], wns[44];
    std::snprintf(phs, sizeof(phs), "pH %.2f", static_cast<double>(s.ph));
    std::snprintf(p2s, sizeof(p2s), "pCO2: %d mmHg", s.pco2);
    std::snprintf(hcs, sizeof(hcs), "HCO3: %d mEq/L", s.hco3);
    std::snprintf(ags, sizeof(ags), "AG: %.1f (Düz: %.1f)", static_cast<double>(a.ag_raw), static_cast<double>(a.ag_corr));
    std::snprintf(wns, sizeof(wns), "Winters Beklenen pCO2: %.0f - %.0f", static_cast<double>(a.winters_lo), static_cast<double>(a.winters_hi));

    font::draw_line(phs, 20.0f, 36.0f, 1.05f, true, uc, font::Align::Left, 130.0f);
    font::draw_line(p2s, 164.0f, 36.0f, 0.56f, true, t.text_primary, font::Align::Left, 108.0f);
    font::draw_line(hcs, 276.0f, 36.0f, 0.56f, true, t.text_primary, font::Align::Left, 108.0f);
    font::draw_line(ags, 164.0f, 54.0f, 0.52f, true, a.ag_corr > 12.5f ? t.danger : t.accent, font::Align::Left, 220.0f);

    // Visual pH Scale Bar (6.90 .. 7.70)
    int bx = 20, by = 78, bw = 360, bh = 14;
    int w_ac = (bw * 45) / 80;  // 6.90..7.35
    int w_ok = (bw * 10) / 80;  // 7.35..7.45
    ui::fill_rect(bx, by, w_ac, bh, t.danger);
    ui::fill_rect(bx + w_ac, by, w_ok, bh, t.ok);
    ui::fill_rect(bx + w_ac + w_ok, by, bw - w_ac - w_ok, bh, t.ecg_caliper);
    int mx = bx + static_cast<int>(std::lround(std::clamp((s.ph - 6.90f) / 0.80f, 0.0f, 1.0f) * bw));
    ui::fill_rect(mx - 2, by - 4, 5, bh + 8, t.text_primary);
    font::draw_line("6.90 Asidemi", 20.0f, 95.0f, 0.44f, false, t.danger, font::Align::Left, 90.0f);
    font::draw_line("7.35-7.45", static_cast<float>(bx + w_ac + w_ok / 2), 95.0f, 0.44f, true, t.ok, font::Align::Center, 72.0f);
    font::draw_line("Alkalemi 7.70", 380.0f, 95.0f, 0.44f, false, t.ecg_caliper, font::Align::Right, 96.0f);

    ui::hline(20, 112, 360, t.border);
    font::draw_line(a.primary_tr, 20.0f, 118.0f, 0.62f, true, uc, font::Align::Left, 360.0f);
    font::draw_line(a.comp_tr,    20.0f, 138.0f, 0.50f, false, t.text_primary, font::Align::Left, 360.0f);
    font::draw_line(a.ag_tr,      20.0f, 154.0f, 0.48f, true, a.ag_corr > 12.5f ? t.danger : t.text_muted, font::Align::Left, 360.0f);
    font::draw_line(wns,          20.0f, 169.0f, 0.46f, false, t.accent, font::Align::Left, 360.0f);

    draw_footer_card("AKG", engine::kAbgPresets[static_cast<size_t>(s.preset_idx) % engine::kAbgPresetCount].name,
                     a.etiology_tr, uc, t);
}

void render_scores_top(const UiContext& ctx, const ThemeTokens& t) {
    int sk = ctx.score_kind % static_cast<int>(kAcilScoreCount);
    const auto& def = kAcilScores[static_cast<size_t>(sk)];
    uint8_t mask = ctx.score_mask[sk];
    int total = 0;
    for (int i = 0; i < def.item_count; ++i) {
        if ((mask & (1u << i)) != 0u) total += def.items[i].pts;
    }

    const char* risk = "Düşük Risk";
    const char* rec  = "Klinik bulgularla uyumlu standart takip.";
    Color rc = t.ok;

    if (sk == 0) { // qSOFA
        if (total >= 2) { rc = t.danger; risk = "YÜKSEK SEPSİS RİSKİ (≥2)"; rec = "1. Saat Paketi: Laktat + 2 Kültür + IV AB + 30 mL/kg SF!"; }
        else            { rc = t.ok;     risk = "qSOFA <2";                rec = "Sepsisi dışlamaz — enfeksiyon ve organ fonksiyonu izle!"; }
    } else if (sk == 1) { // CURB-65
        if (total >= 3) { rc = t.danger; risk = "Ağır Pnömoni (≥3 — YBÜ!)"; rec = "Hastane/YBÜ yatışı + IV Seftriakson + Makrolid!"; }
        else if (total == 2) { rc = t.warn; risk = "Orta Risk (2 — Yatış)"; rec = "Kısa yatış veya yakın klinik gözlem + IV/PO antibiyotik."; }
        else            { rc = t.ok;     risk = "Düşük Risk (0-1)";         rec = "Oral alamama/hipoksi yoksa ayaktan tedavi (Amok-Klav/Makr.)."; }
    } else if (sk == 2) { // Alvarado
        if (total >= 7) { rc = t.danger; risk = "Yüksek Apandisit (≥7)";    rec = "Cerrahi konsültasyonu! (Genelde BT + Acil Apendektomi)."; }
        else if (total >= 5) { rc = t.warn; risk = "Orta Olasılık (5-6)";   rec = "Gözlem + Batın USG/BT ile doğrula!"; }
        else            { rc = t.ok;     risk = "Düşük Olasılık (≤4)";      rec = "Apandisit olasılığı düşük; kırmızı bayrak eğitimiyle izle."; }
    } else if (sk == 3) { // Centor
        if (total >= 3) { rc = t.warn;   risk = "Yüksek GAS Olasılığı (≥3)";rec = "Hızlı Strep testi veya ampirik Penisilin / Amoksisilin!"; }
        else            { rc = t.ok;     risk = "Muhtemel Viral (0-2)";     rec = "Antibiyotik GEREKMEZ -> Semptomatik (Parasetamol + gargara)!"; }
    } else if (sk == 4) { // Canada Head CT
        if (total >= 1) { rc = t.danger; risk = "KRİTER (+) -> ACİL BT!";   rec = "Kontrastsız Beyin BT endikedir (kanama/kırık dışla)!"; }
        else            { rc = t.ok;     risk = "Kriter Yok (0)";           rec = "Yüksek/orta risk yok -> Kırmızı bayrak eğitimiyle gözlem."; }
    } else if (sk == 5) { // PECARN
        if (total >= 2) { rc = t.danger; risk = "YÜKSEK RİSK -> BEYİN BT!"; rec = "GKS ≤14 veya kırık bulgusu: Doğrudan Pediatrik Beyin BT!"; }
        else if (total == 1) { rc = t.warn; risk = "Orta Risk -> Gözlem/BT";rec = "4-6 saat acil gözlem (kötüleşme olursa BT çek!)."; }
        else            { rc = t.ok;     risk = "Çok Düşük Risk (<%0.02)";  rec = "BT ÇEKME! Gereksiz radyasyondan koru, aile eğitimi ver."; }
    } else if (sk == 6) { // NEXUS
        if (total >= 1) { rc = t.danger; risk = "NEXUS (+) -> SERVİKAL BT!";rec = "Servikal boyunluğu KESİNLİKLE ÇIKARMA -> Servikal BT çek!"; }
        else            { rc = t.ok;     risk = "NEXUS NEGATİF (0)";        rec = "Klinik olarak servikal omurga temiz -> Görüntüleme gerekmez!"; }
    } else if (sk == 7) { // Ottawa Ankle
        if (total >= 1) { rc = t.warn;   risk = "OTTAWA (+) -> GRAFİ ÇEK!"; rec = "Ayak bileği / ayak 3 yönlü X-Ray ile kırığı dışla!"; }
        else            { rc = t.ok;     risk = "OTTAWA NEGATİF (0)";       rec = "Kırık olasılığı <%1 -> X-Ray gerekmez, PRICE + elastik bandaj!"; }
    } else if (sk == 8) { // Light
        if (total >= 1) { rc = t.danger; risk = "EKSÜDA (≥1 Kriter +)!";    rec = "Pnömoni, TB, Malignite, PE veya Pankreatit araştır!"; }
        else            { rc = t.ok;     risk = "TRANSÜDA (0 Kriter)";      rec = "KKY, Siroz veya Nefrotik Sendrom (diüretik/altta yatan)!"; }
    } else if (sk == 9) { // Glasgow-Blatchford
        if (total >= 6) { rc = t.danger; risk = "Yüksek Kanama Riski (≥6)"; rec = "Acil resüsitasyon, yatış ve erken endoskopi + IV PPI!"; }
        else if (total >= 1) { rc = t.warn; risk = "Düşük-Orta Risk (≥1)";  rec = "Yatış / gözlem ve endoskopi planlaması gerekir."; }
        else            { rc = t.ok;     risk = "Çok Düşük Risk (0)";       rec = "Müdahale gereksinimi <%1 — yakın poliklinik endoskopi."; }
    } else if (sk == 10) { // CHA2DS2-VASc
        if (total >= 2) { rc = t.danger; risk = "Yüksek İnme Riski (≥2)";   rec = "Oral Antikoagülasyon (DOAC / Varfarin) ENDİKE!"; }
        else if (total == 1) { rc = t.warn; risk = "Orta Risk (1)";         rec = "Erkekte OAC düşün; kadında tek puan cinsiyetse gerekmez."; }
        else            { rc = t.ok;     risk = "Düşük Risk (0)";           rec = "Antikoagülasyon gerekmez (yıllık inme riski <%1)."; }
    } else if (sk == 11) { // Wells PE
        if (total > 6)  { rc = t.danger; risk = "Yüksek PE Olasılığı";      rec = "Doğrudan BT Pulmoner Anjiyografi + ampirik Heparin!"; }
        else if (total >= 4) { rc = t.warn; risk = "Olası PE (≥4)";         rec = "BT Pulmoner Anjiyografi (veya yüksek duyarlıklı D-dimer)!"; }
        else            { rc = t.ok;     risk = "Düşük PE Olasılığı";       rec = "D-Dimer iste (negatifse PE güvenle dışlanır!)."; }
    } else if (sk == 12) { // Wells DVT
        if (total >= 2) { rc = t.danger; risk = "DVT Muhtemel (≥2)";        rec = "Doğrudan Venöz Kompresyon Doppler USG yap!"; }
        else            { rc = t.ok;     risk = "DVT Düşük (<2)";           rec = "D-Dimer bak; negatifse DVT dışlanır, pozitifse USG!"; }
    } else { // HEART
        if (total >= 7) { rc = t.danger; risk = "Yüksek MACE (7-10)";       rec = "Acil yatış + erken invazif strateji / kardiyoloji!"; }
        else if (total >= 4) { rc = t.warn; risk = "Orta Risk (4-6)";       rec = "Gözlem + seri Troponin/EKG + noninvazif test."; }
        else            { rc = t.ok;     risk = "Düşük Risk (0-3)";         rec = "6 hf MACE ~%1.7 — seri Troponin negatifse poliklinik."; }
    }

    ui::draw_card(12, 30, 376, 156, rc, t.surface, t.bg);
    font::draw_line(def.name,     24.0f, 38.0f, 0.70f, true, t.text_primary, font::Align::Left, 350.0f);
    font::draw_line(def.subtitle, 24.0f, 56.0f, 0.48f, false, t.text_secondary, font::Align::Left, 350.0f);
    ui::hline(24, 72, 352, t.border);

    ui::draw_card(24, 80, 114, 92, rc, t.bg, t.surface);
    font::draw_line("SKOR", 81.0f, 88.0f, 0.50f, true, t.text_muted, font::Align::Center, 102.0f);
    char sb[16];
    std::snprintf(sb, sizeof(sb), "%d", total);
    font::draw_line(sb, 81.0f, 112.0f, 1.55f, true, rc, font::Align::Center, 102.0f);

    ui::draw_card(148, 80, 228, 92, t.border, t.bg, t.surface);
    font::draw_line(risk, 158.0f, 88.0f, 0.56f, true, rc, font::Align::Left, 210.0f);
    font::draw_wrapped(rec, 158.0f, 108.0f, 210.0f, 104.0f, 170.0f, 0.50f, false, t.text_primary);

    draw_footer_card("14 SKOR", "Acil & Dahiliye Klinik Skorları", "Alt ekrandan kriterleri işaretle (A / Dokun) · ←/→: 14 Skor · X: Sıfırla", rc, t);
}

void render_burn_top(const UiContext& ctx, const ThemeTokens& t) {
    BurnFluidResult r = engine::compute_burn_fluids(ctx.burn);
    Color uc = (r.tbsa_pct >= 20) ? t.danger : ((r.tbsa_pct >= 10) ? t.warn : t.ok);

    ui::draw_card(8, 28, 384, 158, uc, t.surface, t.bg);
    // Left summary card: %TBSA + Parkland
    ui::draw_card(16, 36, 178, 142, uc, t.bg, t.surface);
    char l1[36], l2[36], l3[36], l4[36], l5[36];
    std::snprintf(l1, sizeof(l1), "%%%d TBSA (%s)", r.tbsa_pct, ctx.burn.pediatric ? "Çocuk" : "Erişkin");
    std::snprintf(l2, sizeof(l2), "Parkland 24s: %d mL", r.parkland_total_ml);
    std::snprintf(l3, sizeof(l3), "İlk 8 Saat: %d mL", r.first_8h_ml);
    std::snprintf(l4, sizeof(l4), "  Hız: %d mL/saat RL", r.first_8h_rate);
    std::snprintf(l5, sizeof(l5), "Sonraki 16s: %d mL", r.next_16h_ml);
    font::draw_line(l1, 24.0f, 44.0f, 0.68f, true, uc, font::Align::Left, 162.0f);
    ui::hline(24, 66, 162, t.border);
    font::draw_line(l2, 24.0f, 74.0f, 0.52f, true, t.text_primary, font::Align::Left, 162.0f);
    font::draw_line(l3, 24.0f, 94.0f, 0.52f, true, t.danger, font::Align::Left, 162.0f);
    font::draw_line(l4, 24.0f, 112.0f, 0.48f, true, t.accent, font::Align::Left, 162.0f);
    font::draw_line(l5, 24.0f, 132.0f, 0.50f, false, t.text_secondary, font::Align::Left, 162.0f);
    font::draw_line("Süre YANIK SAATİNDEN!", 24.0f, 154.0f, 0.44f, true, t.warn, font::Align::Left, 162.0f);

    // Right card: Maintenance Fluid (Holliday-Segar + NICE CG174)
    ui::draw_card(202, 36, 182, 142, t.accent, t.bg, t.surface);
    char m1[32], m2[36], m3[36], m4[36];
    std::snprintf(m1, sizeof(m1), "Kilo: %d kg · İdame", ctx.burn.weight_kg);
    std::snprintf(m2, sizeof(m2), "Holliday-Segar: %d mL/g", r.hs_daily_ml);
    std::snprintf(m3, sizeof(m3), "  Saatlik: %d mL/saat", r.hs_hourly_ml);
    std::snprintf(m4, sizeof(m4), "NICE CG174: %d mL/gün", r.nice_daily_ml);
    font::draw_line(m1, 210.0f, 44.0f, 0.56f, true, t.accent, font::Align::Left, 166.0f);
    ui::hline(210, 66, 166, t.border);
    font::draw_line(m2, 210.0f, 74.0f, 0.50f, true, t.text_primary, font::Align::Left, 166.0f);
    font::draw_line(m3, 210.0f, 92.0f, 0.50f, true, t.ok, font::Align::Left, 166.0f);
    ui::hline(210, 112, 166, t.border);
    font::draw_line(m4, 210.0f, 120.0f, 0.50f, true, t.ecg_caliper, font::Align::Left, 166.0f);
    font::draw_line("Hedef İdrar: 0.5-1 mL/kg/s", 210.0f, 148.0f, 0.44f, false, t.text_muted, font::Align::Left, 166.0f);

    draw_footer_card("PARKLAND", "Yanık (9'lar Kuralı) & Sıvı Hesaplayıcı",
                     "4 mL × kg × %TBSA (Ringer Laktat) · Yalnız 2. ve 3. derece yanıkları seç!", uc, t);
}

void render_dose_top(const UiContext& ctx, const ThemeTokens& t) {
    const auto& d = ctx.dose;
    const auto& wd = engine::kWeightDrugs[static_cast<size_t>(d.drug_idx) % engine::kWeightDrugCount];
    float raw = static_cast<float>(d.weight_kg) * wd.mg_per_kg;
    float capped = std::min(raw, wd.max_mg);
    float conc = (d.dil_ml > 0) ? (static_cast<float>(d.amp_mg) / static_cast<float>(d.dil_ml)) : 0.0f;

    ui::draw_card(8, 28, 384, 158, t.accent, t.surface, t.bg);
    // Left: Weight-Based Emergency Dose
    ui::draw_card(16, 36, 206, 142, t.danger, t.bg, t.surface);
    font::draw_line(wd.name, 24.0f, 42.0f, 0.56f, true, t.danger, font::Align::Left, 190.0f);
    char dl[40], kl[32];
    std::snprintf(kl, sizeof(kl), "Kilo: %d kg · %s", d.weight_kg, wd.route);
    font::draw_line(kl, 24.0f, 58.0f, 0.44f, false, t.text_secondary, font::Align::Left, 190.0f);
    ui::hline(24, 72, 190, t.border);
    if (capped < 2.0f) std::snprintf(dl, sizeof(dl), "%.2f %s", static_cast<double>(capped), wd.unit);
    else               std::snprintf(dl, sizeof(dl), "%.0f %s", static_cast<double>(capped), wd.unit);
    font::draw_line(dl, 24.0f, 80.0f, 1.15f, true, t.accent, font::Align::Left, 190.0f);
    font::draw_line(wd.rule, 24.0f, 114.0f, 0.46f, true, t.text_primary, font::Align::Left, 190.0f);
    font::draw_wrapped(wd.note, 24.0f, 130.0f, 190.0f, 128.0f, 174.0f, 0.44f, false, t.text_muted);

    // Right: Practical Dilution Helper (mg / mL)
    ui::draw_card(228, 36, 156, 142, t.ok, t.bg, t.surface);
    font::draw_line("SULANDIRMA HESABI", 306.0f, 44.0f, 0.48f, true, t.ok, font::Align::Center, 144.0f);
    ui::hline(236, 60, 140, t.border);
    char s1[32], s2[32], s3[32];
    std::snprintf(s1, sizeof(s1), "Ampul: %d mg", d.amp_mg);
    std::snprintf(s2, sizeof(s2), "Toplam: %d mL", d.dil_ml);
    std::snprintf(s3, sizeof(s3), "%.1f mg/mL", static_cast<double>(conc));
    font::draw_line(s1, 238.0f, 68.0f, 0.50f, false, t.text_primary, font::Align::Left, 138.0f);
    font::draw_line(s2, 238.0f, 84.0f, 0.50f, false, t.text_primary, font::Align::Left, 138.0f);
    font::draw_line(s3, 306.0f, 108.0f, 0.86f, true, t.ok, font::Align::Center, 144.0f);
    font::draw_line("%2 Aritmal = 20 mg/mL", 306.0f, 144.0f, 0.42f, true, t.text_muted, font::Align::Center, 144.0f);
    font::draw_line("%10 CaGluk = 100 mg/mL", 306.0f, 158.0f, 0.42f, false, t.text_muted, font::Align::Center, 144.0f);

    draw_footer_card("DOZ/SUL.", "Kilo Bazlı Acil Doz & Sulandırma",
                     "Her zaman çift kontrol yap! %X solüsyon = X × 10 mg/mL.", t.accent, t);
}


void render_general_calc_top(const UiContext& ctx, const ThemeTokens& t) {
    GeneralCalcResult r = engine::compute_general_calc(ctx.gcalc);
    Color uc = urgency_color(r.urgency, t);

    ui::draw_card(12, 30, 376, 156, uc, t.surface, t.bg);
    font::draw_line(r.title,   24.0f, 38.0f, 0.72f, true, t.text_primary, font::Align::Left, 350.0f);
    font::draw_line(r.formula, 24.0f, 58.0f, 0.50f, true, t.accent,       font::Align::Left, 350.0f);
    ui::hline(24, 74, 352, t.border);

    ui::draw_card(24, 84, 148, 86, uc, t.bg, t.surface);
    font::draw_line("HESAPLANAN", 98.0f, 92.0f, 0.46f, true, t.text_muted, font::Align::Center, 136.0f);
    char vb[28];
    if (ctx.gcalc.calc_mode == 0 || ctx.gcalc.calc_mode == 3) std::snprintf(vb, sizeof(vb), "%.1f", static_cast<double>(r.value));
    else std::snprintf(vb, sizeof(vb), "%.0f", static_cast<double>(r.value));
    font::draw_line(vb,     98.0f, 112.0f, 1.35f, true, uc, font::Align::Center, 136.0f);
    font::draw_line(r.unit, 98.0f, 148.0f, 0.50f, true, t.text_secondary, font::Align::Center, 136.0f);

    ui::draw_card(182, 84, 194, 86, t.border, t.bg, t.surface);
    font::draw_line("KLİNİK YORUM", 192.0f, 92.0f, 0.48f, true, uc, font::Align::Left, 174.0f);
    font::draw_wrapped(r.interp, 192.0f, 110.0f, 174.0f, 108.0f, 166.0f, 0.50f, false, t.text_primary);

    draw_footer_card("5 HESAP", "Genel Tıp Hesaplayıcıları",
                     "Düz. Ca · Düz. Na (Katz) · Cockcroft-Gault eGFR · VKİ (BMI) · MAP", uc, t);
}

void render_drug_top(const UiContext& ctx, const ThemeTokens& t) {
    const DrugEntry* d = ctx.current_drug();
    if (!d) {
        ui::draw_card(8, 28, 384, 206, t.border, t.surface, t.bg);
        font::draw_line("Favori ilaç listen boş. Yıldız ile ilaç ekle.", 200.0f, 120.0f, 0.60f, false, t.text_muted, font::Align::Center, 360.0f);
        return;
    }
    bool is_rp = (d->cat == DrugCategory::Recipes);
    Color ac = is_rp ? t.ok : t.accent;
    ui::draw_card(8, 28, 384, 158, ac, t.surface, t.bg);

    ui::draw_card(16, 36, 86, 16, ac, blend_color(t.surface, ac, 35), t.surface);
    font::draw_line(drug_cat_name_tr(d->cat), 59.0f, 38.0f, 0.46f, true, ac, font::Align::Center, 82.0f);
    font::draw_line(d->cls, 382.0f, 38.0f, 0.48f, true, t.text_muted, font::Align::Right, 260.0f);

    font::draw_line(d->name, 16.0f, 58.0f, 0.72f, true, t.text_primary, font::Align::Left, 368.0f);
    ui::hline(16, 78, 368, t.border);

    font::draw_line(is_rp ? "REÇETE SATIR 1" : "DOZ", 16.0f, 84.0f, 0.44f, true, t.accent, font::Align::Left, 120.0f);
    font::draw_line(d->dose, 16.0f, 96.0f, 0.56f, true, t.text_primary, font::Align::Left, 368.0f);

    font::draw_line(is_rp ? "REÇETE SATIR 2" : "UYGULAMA & SULANDIRMA", 16.0f, 116.0f, 0.44f, true, t.ok, font::Align::Left, 200.0f);
    font::draw_line(d->route, 16.0f, 128.0f, 0.54f, false, t.text_primary, font::Align::Left, 368.0f);

    font::draw_line("ENDİKASYON & NOT", 16.0f, 148.0f, 0.44f, true, t.ecg_caliper, font::Align::Left, 160.0f);
    font::draw_wrapped(d->indication, 16.0f, 160.0f, 368.0f, 158.0f, 184.0f, 0.48f, false, t.text_secondary);

    draw_footer_card("UYARI", "Kritik Kontrendikasyon & Güvenlik", d->warning, t.danger, t);
}

void render_settings_preview_top(const UiContext& ctx, const ThemeTokens& t) {
    render_topic_visual(TopicVisual::AbcdeFlow, ctx.sim_time, t);
    char s[128];
    std::snprintf(s, sizeof(s), "Tema: %s · Acil3DS v2.0 (67 Klinik · 56 Beceri · 116 İlaç/Rp · 14 Skor)",
                  theme::theme_name_tr(ctx.config.theme));
    draw_footer_card("AYAR", "Acil Tıp & Genel Hekimlik Konsolu", s, t.accent, t);
}

} // namespace

// =============================================================================
// 16 TOPIC-MATCHED TOP SCREEN DIAGRAMS (x=8..392, y=28..186)
// =============================================================================
void render_topic_visual(TopicVisual vis, double sim_time, const ThemeTokens& t) {
    ui::draw_card(8, 28, 384, 158, t.border, t.surface, t.bg);

    switch (vis) {
        case TopicVisual::AbcdeFlow: {
            font::draw_line("ATLS / Acil Primer Bakı Akışı (xABCDE)", 200.0f, 35.0f, 0.58f, true, t.accent, font::Align::Center, 368.0f);
            int stage = static_cast<int>(std::fmod(sim_time * 0.9, 6.0));
            struct Step { const char* k; const char* l; const char* s; Color c; };
            Step st[6] = {
                {"x", "Kanama",  "Bası/Turn.", t.danger},
                {"A", "Havayol", "Servikal!",  t.warn},
                {"B", "Solunum", "O2 / Pnx",   t.ecg_caliper},
                {"C", "Dolaşım", "2 IV / Şok", t.danger},
                {"D", "Nöro",    "GKS+Gluk!",  t.accent},
                {"E", "Soy/Isı", "Hipotermi!", t.ok}
            };
            for (int i = 0; i < 6; ++i) {
                int cx = 16 + i * 62;
                bool hot = (i == stage);
                ui::draw_card(cx, 58, 58, 84, hot ? st[i].c : t.border,
                              hot ? blend_color(t.surface, st[i].c, 45) : t.bg, t.surface);
                font::draw_line(st[i].k, static_cast<float>(cx + 29), 66.0f,  0.88f, true, st[i].c, font::Align::Center, 50.0f);
                font::draw_line(st[i].l, static_cast<float>(cx + 29), 100.0f, 0.46f, true, t.text_primary, font::Align::Center, 54.0f);
                font::draw_line(st[i].s, static_cast<float>(cx + 29), 118.0f, 0.42f, false, t.text_muted, font::Align::Center, 54.0f);
            }
            font::draw_line("Önce ölümcül dış kanamayı (x) durdur · Glukozu asla unutma!",
                            200.0f, 158.0f, 0.50f, true, t.text_secondary, font::Align::Center, 368.0f);
            break;
        }
        case TopicVisual::ShockVital: {
            // Live ICU Bedside Vital Monitor (Pleth wave + TA/HR/SpO2/SS/Temp)
            ui::draw_ecg_grid(16, 36, 224, 142, 6, t, GridMode::Major5mm);
            int base_y = 112;
            int py = base_y;
            for (int i = 0; i < 216; ++i) {
                double ts = sim_time - 2.2 + i * 0.011;
                double ph = std::fmod(std::max(0.0, ts * 1.65), 1.0);
                double v = (ph < 0.25) ? std::sin(ph / 0.25 * 3.14159) : (0.35 * std::exp(-(ph - 0.25) * 4.0) + 0.12 * std::exp(-std::pow((ph - 0.42) / 0.06, 2.0)));
                int ny = std::clamp(base_y - static_cast<int>(std::lround(v * 44.0)), 44, 170);
                if (i == 0) py = ny;
                ui::draw_trace_step(20 + i, py, ny, 40, 174, 2, t.ecg_trace);
                py = ny;
            }
            ui::fill_rect(20, 40, 118, 13, t.surface);
            font::draw_line("SpO2 Pletismogram", 24.0f, 41.0f, 0.46f, true, t.ecg_trace, font::Align::Left, 112.0f);

            ui::draw_card(246, 36, 138, 142, t.danger, t.bg, t.surface);
            font::draw_line("ACİL VİTAL MONİTÖR", 315.0f, 42.0f, 0.46f, true, t.text_muted, font::Align::Center, 128.0f);
            font::draw_line("TA:  84/52 mmHg", 254.0f, 60.0f,  0.56f, true, t.danger, font::Align::Left, 124.0f);
            font::draw_line("HR:  124 /dk",    254.0f, 80.0f,  0.56f, true, t.ok,     font::Align::Left, 124.0f);
            font::draw_line("SpO2: %90",       254.0f, 100.0f, 0.56f, true, t.ecg_caliper, font::Align::Left, 124.0f);
            font::draw_line("SS:  26 /dk",     254.0f, 120.0f, 0.56f, true, t.warn,   font::Align::Left, 124.0f);
            ui::hline(254, 142, 120, t.border);
            font::draw_line("Şok İndeksi: 1.48!", 254.0f, 150.0f, 0.50f, true, t.danger, font::Align::Left, 124.0f);
            break;
        }
        case TopicVisual::BrainCt: {
            // 3 Schematic Brain CT Slices: Epidural (Lens), Subdural (Crescent), SAH (Star)!
            font::draw_line("Acil Kontrastsız Beyin BT — 3 Klasik Kanama", 200.0f, 34.0f, 0.54f, true, t.text_primary, font::Align::Center, 368.0f);
            const char* titles[3] = {"Epidural (Lens)", "Subdural (Hilal)", "SAK (Yıldız)"};
            const char* subs[3]   = {"Sütür GEÇMEZ", "Sütür GEÇER!", "Bazal Sisterna"};
            for (int i = 0; i < 3; ++i) {
                int bx = 18 + i * 124, cx = bx + 58, cy = 104;
                ui::draw_card(bx, 52, 116, 126, t.border_strong, Color::hex(0x0B0F14), t.surface);
                // Skull ring & gray brain parenchyma
                ui::fill_circle(cx, cy, 38, Color::hex(0xDCE4EC));
                ui::fill_circle(cx, cy, 33, Color::hex(0x454D58));
                ui::vline(cx, cy - 32, 64, Color::hex(0x282E36)); // Midline falx
                if (i == 0) {
                    // Biconvex Lens (Epidural) on right temporal
                    ui::fill_circle(cx + 22, cy - 2, 13, Color::hex(0xFFFFFF));
                    ui::fill_circle(cx + 29, cy - 2, 10, Color::hex(0xDCE4EC));
                } else if (i == 1) {
                    // Concave Crescent (Subdural) spanning entire left hemisphere + shift!
                    ui::fill_circle(cx - 8, cy, 32, Color::hex(0xFFFFFF));
                    ui::fill_circle(cx + 2, cy, 29, Color::hex(0x454D58));
                    ui::vline(cx + 6, cy - 30, 60, t.danger); // Midline shift!
                } else {
                    // Star-shaped bright hyperdense Basal Cisterns (SAH)!
                    ui::fill_circle(cx, cy, 9, Color::hex(0xFFFFFF));
                    ui::draw_line(cx - 18, cy - 10, cx + 18, cy + 10, 3, Color::hex(0xFFFFFF));
                    ui::draw_line(cx - 18, cy + 10, cx + 18, cy - 10, 3, Color::hex(0xFFFFFF));
                    ui::vline(cx, cy - 16, 32, Color::hex(0xFFFFFF));
                }
                font::draw_line(titles[i], static_cast<float>(cx), 146.0f, 0.46f, true, Color::hex(0xF5C451), font::Align::Center, 108.0f);
                font::draw_line(subs[i],   static_cast<float>(cx), 160.0f, 0.42f, false, Color::hex(0xC2D0DE), font::Align::Center, 108.0f);
            }
            break;
        }
        case TopicVisual::ChestXrayPnx: {
            // Left: Schematic CXR showing Tension Pnx (left) vs Pleural Effusion (right)
            ui::draw_card(16, 36, 178, 142, t.border_strong, Color::hex(0x0B1016), t.surface);
            font::draw_line("PA Akciğer Grafisi (Pnx & Efüz.)", 105.0f, 41.0f, 0.46f, true, Color::hex(0xDCE8F4), font::Align::Center, 168.0f);
            // Right lung (normal + effusion meniscus at base)
            ui::draw_card(28, 56, 62, 106, Color::hex(0x4E6074), Color::hex(0x1B2938), Color::hex(0x0B1016));
            ui::fill_rect(29, 134, 60, 27, Color::hex(0xB4C4D4)); // Effusion meniscus!
            // Left lung (Pneumothorax: pitch black periphery + collapsed lung edge!)
            ui::draw_card(118, 56, 64, 106, Color::hex(0x4E6074), Color::hex(0x05070A), Color::hex(0x0B1016));
            ui::draw_card(120, 74, 28, 72, t.warn, Color::hex(0x283848), Color::hex(0x05070A)); // Collapsed lung edge!
            // Mediastinum shifted right!
            ui::fill_rect(92, 62, 22, 86, Color::hex(0x98AAB8));
            font::draw_line("Efüz.", 58.0f, 142.0f, 0.42f, true, Color::hex(0x101820), font::Align::Center, 50.0f);
            font::draw_line("Pnx!", 162.0f, 96.0f, 0.48f, true, t.danger, font::Align::Center, 36.0f);
            font::draw_line("← Şift", 104.0f, 164.0f, 0.42f, true, t.warn, font::Align::Center, 160.0f);

            ui::draw_card(202, 36, 182, 142, t.border, t.bg, t.surface);
            font::draw_line("Toraks & Light Kriterleri", 293.0f, 42.0f, 0.50f, true, t.accent, font::Align::Center, 172.0f);
            ui::hline(210, 58, 166, t.border);
            font::draw_line("• Pnx: Viseral hat + damar YOK", 208.0f, 64.0f,  0.44f, true, t.danger,       font::Align::Left, 170.0f);
            font::draw_line("• Efüzyon: Menisküs (>200 mL)",  208.0f, 80.0f,  0.44f, false,t.text_primary, font::Align::Left, 170.0f);
            font::draw_line("• Light (1+ = EKSÜDA!):",        208.0f, 98.0f,  0.46f, true, t.warn,         font::Align::Left, 170.0f);
            font::draw_line("  Prot >0.5 · LDH >0.6 / >2/3",  208.0f, 114.0f, 0.43f, false,t.text_secondary,font::Align::Left, 170.0f);
            ui::hline(210, 132, 166, t.border);
            font::draw_line("• Tans.Pnx = Grafi ÇEKME!",      208.0f, 140.0f, 0.46f, true, t.danger,       font::Align::Left, 170.0f);
            font::draw_line("  4-5. İKA İğne Dekompresyon!",  208.0f, 156.0f, 0.44f, false,t.text_secondary,font::Align::Left, 170.0f);
            break;
        }
        case TopicVisual::AbdomenXray: {
            ui::draw_card(16, 36, 170, 142, t.border_strong, Color::hex(0x0D1116), t.surface);
            font::draw_line("Ayakta Direkt Batın (ADBG)", 101.0f, 41.0f, 0.46f, true, Color::hex(0xDCE8F4), font::Align::Center, 160.0f);
            // Diaphragm domes + bright black crescent of Free Air under Right Diaphragm!
            ui::draw_line(28, 72, 100, 62, 2, Color::hex(0xB8C6D4));
            ui::draw_line(100, 62, 172, 72, 2, Color::hex(0xB8C6D4));
            ui::fill_rect(36, 70, 44, 8, t.danger); // Free air highlight!
            font::draw_line("Serbest Hava!", 58.0f, 80.0f, 0.42f, true, t.danger, font::Align::Center, 72.0f);
            // Air-fluid levels (staircase pattern of SBO!)
            for (int k = 0; k < 3; ++k) {
                int lx = 42 + k * 34, ly = 104 + k * 14;
                ui::draw_card(lx, ly, 46, 20, Color::hex(0x708296), Color::hex(0x182028), Color::hex(0x0D1116));
                ui::fill_rect(lx + 1, ly + 10, 44, 9, Color::hex(0x90A0B0));
            }
            font::draw_line("Hava-Sıvı Seviyesi (İBO)", 101.0f, 162.0f, 0.42f, true, t.warn, font::Align::Center, 160.0f);

            ui::draw_card(194, 36, 190, 142, t.border, t.bg, t.surface);
            font::draw_line("3-6-9 Kuralı & Perforasyon", 289.0f, 43.0f, 0.50f, true, t.accent, font::Align::Center, 178.0f);
            ui::hline(202, 58, 174, t.border);
            font::draw_line("• İnce Bağırsak > 3 cm (Santral)", 202.0f, 65.0f,  0.45f, true, t.text_primary, font::Align::Left, 176.0f);
            font::draw_line("• Kolon > 6 cm (Perif. Haustra)",  202.0f, 82.0f,  0.45f, false,t.text_primary, font::Align::Left, 176.0f);
            font::draw_line("• Çekum > 9 cm (Rüptür Riski!)",   202.0f, 99.0f,  0.45f, true, t.danger,       font::Align::Left, 176.0f);
            font::draw_line("• Kahve Çekirdeği = Sigm. Volv.",  202.0f, 118.0f, 0.45f, true, t.warn,         font::Align::Left, 176.0f);
            font::draw_line("• Serbest Hava = Acil Cerrahi!",   202.0f, 136.0f, 0.46f, true, t.danger,       font::Align::Left, 176.0f);
            font::draw_line("  Ayakta yoksa: Sol Lat. Dekübit!",202.0f, 153.0f, 0.43f, false,t.text_secondary,font::Align::Left, 176.0f);
            break;
        }
        case TopicVisual::Abdomen9Quad: {
            // 9-Quadrant Clinical Abdomen Map
            static constexpr const char* kQ[9] = {
                "RHK\nKoles.", "EPİG.\nPankr.", "LHK\nDalak",
                "R.LOM\nTaş",  "UMBİL\nAAA/İB", "L.LOM\nTaş",
                "R.İLİ\nApand", "SUPRA\nMesane", "L.İLİ\nDiver."
            };
            static constexpr const char* kQ1[9] = {"Sağ Üst", "Epigast.", "Sol Üst", "Sağ Yan", "Göbek", "Sol Yan", "Sağ Alt", "Suprap.", "Sol Alt"};
            static constexpr const char* kQ2[9] = {"Murphy",  "Pankr/MI", "Dalak",   "Renal",   "AAA/İBO","Renal",  "McBurn.", "Glob/Ek", "Divert."};
            (void)kQ;
            for (int r = 0; r < 3; ++r) {
                for (int c = 0; c < 3; ++c) {
                    int i = r * 3 + c;
                    int qx = 18 + c * 62, qy = 38 + r * 46;
                    bool hot = (i == 0 || i == 1 || i == 6);
                    Color bc = hot ? t.danger : t.border_strong;
                    ui::draw_card(qx, qy, 58, 42, bc, hot ? blend_color(t.surface, t.danger, 28) : t.bg, t.surface);
                    font::draw_line(kQ1[i], static_cast<float>(qx + 29), static_cast<float>(qy + 6),  0.46f, true, hot ? t.danger : t.text_primary, font::Align::Center, 54.0f);
                    font::draw_line(kQ2[i], static_cast<float>(qx + 29), static_cast<float>(qy + 22), 0.43f, false, t.text_secondary, font::Align::Center, 54.0f);
                }
            }
            ui::draw_card(210, 38, 174, 134, t.border, t.bg, t.surface);
            font::draw_line("Akut Batın Kilitleri", 297.0f, 45.0f, 0.52f, true, t.accent, font::Align::Center, 164.0f);
            ui::hline(218, 60, 158, t.border);
            font::draw_line("1. Önce Oskültasyon, son Palp.!", 218.0f, 66.0f,  0.44f, true, t.text_primary, font::Align::Left, 162.0f);
            font::draw_line("2. Kadında: beta-hCG (Ektopik)",  218.0f, 83.0f,  0.44f, true, t.danger,       font::Align::Left, 162.0f);
            font::draw_line("3. >50 yaş: AAA + İnf. MI (EKG)", 218.0f, 100.0f, 0.44f, true, t.warn,         font::Align::Left, 162.0f);
            font::draw_line("4. Murphy = Kolesistit",          218.0f, 117.0f, 0.44f, false,t.text_secondary,font::Align::Left, 162.0f);
            font::draw_line("5. McBurney/Rovsing = Apandisit", 218.0f, 134.0f, 0.44f, false,t.text_secondary,font::Align::Left, 162.0f);
            font::draw_line("6. Tahta Karın = Perforasyon!",   218.0f, 151.0f, 0.44f, true, t.danger,       font::Align::Left, 162.0f);
            break;
        }
        case TopicVisual::LungAuscult: {
            draw_body_outline(20, 32, false, t);
            // 6 symmetric auscultation points on anterior chest
            static constexpr int kLx[6] = {66, 114, 64, 116, 58, 122};
            static constexpr int kLy[6] = {64, 64,  84, 84,  102, 102};
            for (int i = 0; i < 6; ++i) ui::fill_circle(kLx[i], kLy[i], 4, t.ecg_caliper);

            ui::draw_card(178, 36, 206, 142, t.border, t.bg, t.surface);
            font::draw_line("Solunum Sesleri & Perküsyon", 281.0f, 43.0f, 0.50f, true, t.accent, font::Align::Center, 196.0f);
            ui::hline(186, 58, 190, t.border);
            font::draw_line("• İnce Ral: KKY / Akciğer Ödemi",  186.0f, 64.0f,  0.46f, true, t.ecg_caliper, font::Align::Left, 192.0f);
            font::draw_line("• Kaba Ral / Ronkus: Pnömoni",     186.0f, 80.0f,  0.46f, false,t.text_primary,font::Align::Left, 192.0f);
            font::draw_line("• Wheezing (Eksp): Astım / KOAH",  186.0f, 96.0f,  0.46f, true, t.warn,        font::Align::Left, 192.0f);
            font::draw_line("• Stridor (İnsp): Üst Hava Yolu!", 186.0f, 112.0f, 0.46f, true, t.danger,      font::Align::Left, 192.0f);
            font::draw_line("• Sessiz + Hipersonor = Pnx!",     186.0f, 128.0f, 0.46f, true, t.danger,      font::Align::Left, 192.0f);
            font::draw_line("• Sessiz + Matite = Efüzyon!",     186.0f, 144.0f, 0.46f, false,t.text_secondary,font::Align::Left, 192.0f);
            font::draw_line("Pratik -> Akciğer Oskültasyon!",   186.0f, 162.0f, 0.44f, true, t.ok,          font::Align::Left, 192.0f);
            break;
        }
        case TopicVisual::PupilToxidrome: {
            // 3 Dual-Eye Pupil Comparison: Miyozis (Opioid/OrgFosf), Normal, Midriyazis (Antikolin/Kokain)!
            font::draw_line("Pupil Muayenesi & Toksidrom Ayrımı", 200.0f, 34.0f, 0.56f, true, t.accent, font::Align::Center, 368.0f);
            const char* pl[3] = {"Miyozis (1-2mm)", "Anizokori (CN3!)", "Midriyazis (7mm)"};
            const char* ps[3] = {"Opioid · OrgFosf", "Herniyasyon/BT!", "Antikol. · Kokain"};
            int rL[3] = {4, 6, 15}, rR[3] = {4, 15, 15};
            for (int i = 0; i < 3; ++i) {
                int bx = 16 + i * 125;
                ui::draw_card(bx, 54, 118, 124, i == 1 ? t.danger : t.border_strong, t.bg, t.surface);
                // Two eyes
                for (int e = 0; e < 2; ++e) {
                    int ex = bx + 34 + e * 50, ey = 96;
                    ui::fill_circle(ex, ey, 20, Color::hex(0xFFFFFF));
                    ui::fill_circle(ex, ey, 16, Color::hex(0x4E7A9E));
                    ui::fill_circle(ex, ey, e == 0 ? rL[i] : rR[i], Color::hex(0x0A0E12));
                    ui::fill_circle(ex - 4, ey - 4, 2, Color::hex(0xFFFFFF));
                }
                font::draw_line(pl[i], static_cast<float>(bx + 59), 132.0f, 0.46f, true, i == 1 ? t.danger : t.text_primary, font::Align::Center, 112.0f);
                font::draw_line(ps[i], static_cast<float>(bx + 59), 148.0f, 0.44f, true, t.accent, font::Align::Center, 112.0f);
            }
            break;
        }
        case TopicVisual::EfastPocus: {
            draw_body_outline(20, 32, false, t);
            // 4 eFAST Ultrasound Windows + Lung Pnx Points!
            struct Win { const char* k; int x; int y; Color c; };
            Win ws[5] = {
                {"1", 62, 108, t.danger},      // Morison (RUQ)
                {"2", 116, 108, t.ecg_caliper},// Splenorenal (LUQ)
                {"3", 90, 134, t.warn},        // Pelvis (Suprapubic)
                {"4", 90, 92,  t.accent},      // Subxiphoid (Pericardial)
                {"P", 66, 66,  t.ok}           // Lung sliding
            };
            for (const auto& w : ws) {
                ui::fill_circle(w.x, w.y, 7, w.c);
                font::draw_line(w.k, static_cast<float>(w.x), static_cast<float>(w.y - 5), 0.46f, true, Color::hex(0xFFFFFF), font::Align::Center, 14.0f);
            }
            ui::draw_card(178, 36, 206, 142, t.border, t.bg, t.surface);
            font::draw_line("eFAST 4+1 Yatakbaşı Pencere", 281.0f, 43.0f, 0.50f, true, t.accent, font::Align::Center, 196.0f);
            ui::hline(186, 58, 190, t.border);
            font::draw_line("1. Morison (RUQ): İLK sıvı yeri!",   186.0f, 65.0f,  0.46f, true, t.danger,      font::Align::Left, 192.0f);
            font::draw_line("2. Splenorenal (LUQ) + Hemotoraks", 186.0f, 82.0f,  0.45f, false,t.text_primary,font::Align::Left, 192.0f);
            font::draw_line("3. Pelvik (Douglas / Mesane ark.)", 186.0f, 99.0f,  0.45f, false,t.text_primary,font::Align::Left, 192.0f);
            font::draw_line("4. Subksifoid (Tamponad sıvısı!)",  186.0f, 116.0f, 0.45f, true, t.accent,      font::Align::Left, 192.0f);
            font::draw_line("P. Akciğer: Kayma yok = Barkod Pnx!",186.0f, 133.0f, 0.45f, true, t.ok,         font::Align::Left, 192.0f);
            font::draw_line("Anstabil + eFAST(+) = Ameliyathane!",186.0f, 156.0f, 0.44f, true, t.danger,     font::Align::Left, 192.0f);
            break;
        }
        case TopicVisual::BurnRule9: {
            draw_body_outline(20, 32, false, t);
            font::draw_line("9%",  90.0f, 36.0f,  0.46f, true, t.danger, font::Align::Center, 26.0f);
            font::draw_line("18%", 90.0f, 76.0f,  0.54f, true, t.danger, font::Align::Center, 34.0f);
            font::draw_line("9%",  36.0f, 66.0f,  0.46f, true, t.warn,   font::Align::Center, 26.0f);
            font::draw_line("9%", 144.0f, 66.0f,  0.46f, true, t.warn,   font::Align::Center, 26.0f);
            font::draw_line("18%", 68.0f, 152.0f, 0.48f, true, t.danger, font::Align::Center, 32.0f);
            font::draw_line("18%",112.0f, 152.0f, 0.48f, true, t.danger, font::Align::Center, 32.0f);

            ui::draw_card(178, 36, 206, 142, t.danger, t.bg, t.surface);
            font::draw_line("9'lar Kuralı & Parkland", 281.0f, 43.0f, 0.52f, true, t.danger, font::Align::Center, 196.0f);
            ui::hline(186, 58, 190, t.border);
            font::draw_line("• Baş %9 · Ön %18 · Arka %18",     186.0f, 65.0f,  0.46f, true, t.text_primary, font::Align::Left, 192.0f);
            font::draw_line("• Kollar %9+%9 · Bacak %18+%18",   186.0f, 82.0f,  0.46f, false,t.text_primary, font::Align::Left, 192.0f);
            font::draw_line("• Perine %1 (Avuç içi = %1)",      186.0f, 99.0f,  0.45f, false,t.text_secondary,font::Align::Left, 192.0f);
            ui::hline(186, 116, 190, t.border);
            font::draw_line("Parkland: 4 mL × kg × %TBSA (RL)", 186.0f, 123.0f, 0.46f, true, t.accent,       font::Align::Left, 192.0f);
            font::draw_line("Yarısı ilk 8 sa, yarısı 16 sa!",   186.0f, 140.0f, 0.46f, true, t.warn,         font::Align::Left, 192.0f);
            font::draw_line("İlaç & Lab -> Yanık/Sıvı hesapla!",186.0f, 158.0f, 0.44f, true, t.ok,           font::Align::Left, 192.0f);
            break;
        }
        case TopicVisual::NeuroExam: {
            font::draw_line("Nörolojik Muayene: ÜMN vs. AMN & DTR Kilitleri", 200.0f, 35.0f, 0.52f, true, t.accent, font::Align::Center, 368.0f);
            ui::draw_card(16, 56, 180, 120, t.danger, t.bg, t.surface);
            font::draw_line("Üst Motor Nöron (ÜMN)", 106.0f, 62.0f, 0.50f, true, t.danger, font::Align::Center, 168.0f);
            font::draw_line("• Spastisite (Tonus ↑↑)", 24.0f, 82.0f, 0.46f, false, t.text_primary, font::Align::Left, 166.0f);
            font::draw_line("• DTR Artışı + Klonus",   24.0f, 99.0f, 0.46f, false, t.text_primary, font::Align::Left, 166.0f);
            font::draw_line("• Babinski POZİTİF (+)",  24.0f, 116.0f, 0.46f, true, t.danger,       font::Align::Left, 166.0f);
            font::draw_line("• Pronator Drift (+)",    24.0f, 133.0f, 0.46f, false, t.text_secondary, font::Align::Left, 166.0f);
            font::draw_line("Örn: İnme, MS, Kord Bası",24.0f, 152.0f, 0.44f, true, t.accent,       font::Align::Left, 166.0f);

            ui::draw_card(204, 56, 180, 120, t.ecg_caliper, t.bg, t.surface);
            font::draw_line("Alt Motor Nöron (AMN)", 294.0f, 62.0f, 0.50f, true, t.ecg_caliper, font::Align::Center, 168.0f);
            font::draw_line("• Flask Felç (Tonus ↓↓)", 212.0f, 82.0f, 0.46f, false, t.text_primary, font::Align::Left, 166.0f);
            font::draw_line("• DTR Azalır / Kayıp",    212.0f, 99.0f, 0.46f, false, t.text_primary, font::Align::Left, 166.0f);
            font::draw_line("• Erken Atrofi + Fasik.", 212.0f, 116.0f, 0.46f, true, t.ecg_caliper,  font::Align::Left, 166.0f);
            font::draw_line("• Babinski NEGATİF (-)",  212.0f, 133.0f, 0.46f, false, t.text_secondary, font::Align::Left, 166.0f);
            font::draw_line("C5-6 Bi · C7 Tri · L4 Pat · S1 Aşil", 212.0f, 152.0f, 0.42f, true, t.ok, font::Align::Left, 166.0f);
            break;
        }
        case TopicVisual::MskOrtho: {
            font::draw_line("Kas-İskelet, Sinir Felçleri & Ortopedik Aciller", 200.0f, 35.0f, 0.52f, true, t.accent, font::Align::Center, 368.0f);
            struct Card { const char* h; const char* a; const char* b; Color c; };
            Card cs[4] = {
                {"Radial Sinir",  "Humerus şaft kırığı", "DÜŞÜK EL (Ekst.↓)", t.danger},
                {"Median Sinir",  "Karpal Tünel (Phalen)","İlk 3.5 parmak uyuş.", t.warn},
                {"Ulnar Sinir",   "Kübital / Dirsek",    "4-5. parmak · Pençe", t.ecg_caliper},
                {"Kompartman",    "Pasif germe AĞRI!!",  "Alçıyı Kes -> Fasyot.", t.danger}
            };
            for (int i = 0; i < 4; ++i) {
                int cx = 16 + (i % 2) * 188, cy = 54 + (i / 2) * 62;
                ui::draw_card(cx, cy, 180, 56, cs[i].c, t.bg, t.surface);
                font::draw_line(cs[i].h, static_cast<float>(cx + 10), static_cast<float>(cy + 6),  0.52f, true, cs[i].c, font::Align::Left, 160.0f);
                font::draw_line(cs[i].a, static_cast<float>(cx + 10), static_cast<float>(cy + 23), 0.44f, false, t.text_secondary, font::Align::Left, 160.0f);
                font::draw_line(cs[i].b, static_cast<float>(cx + 10), static_cast<float>(cy + 38), 0.45f, true, t.text_primary, font::Align::Left, 160.0f);
            }
            break;
        }
        case TopicVisual::ProcedureMap: {
            draw_body_outline(20, 32, false, t);
            // Key Emergency Procedure Landmarks: Needle/Chest Tube, IO/Thigh IM, Airway!
            ui::fill_circle(90,  46, 5, t.warn);        // Cricothyrotomy / Airway
            ui::fill_circle(122, 82, 6, t.danger);      // 4-5 ICS Chest Tube / Needle
            ui::fill_circle(68,  66, 5, t.ecg_caliper); // 2nd ICS MCL Needle
            ui::fill_circle(118, 152, 6, t.ok);         // Vastus lateralis IM Adrenalin!
            ui::draw_card(178, 36, 206, 142, t.border, t.bg, t.surface);
            font::draw_line("Kritik Acil Girişim Noktaları", 281.0f, 43.0f, 0.50f, true, t.accent, font::Align::Center, 196.0f);
            ui::hline(186, 58, 190, t.border);
            font::draw_line("• Krikotiroid: Cerrahi Hava Yolu", 186.0f, 65.0f,  0.45f, true, t.warn,        font::Align::Left, 192.0f);
            font::draw_line("• 4-5. İKA Aksiller: Göğüs Tüpü",  186.0f, 82.0f,  0.45f, true, t.danger,      font::Align::Left, 192.0f);
            font::draw_line("• 2. İKA MKL: İğne Dekompresyon",  186.0f, 99.0f,  0.45f, true, t.ecg_caliper, font::Align::Left, 192.0f);
            font::draw_line("• Uyluk Dış Yan: IM Adrenalin!",   186.0f, 116.0f, 0.45f, true, t.ok,          font::Align::Left, 192.0f);
            font::draw_line("• Kosta ÜST Kenarı (Paket altta!)",186.0f, 136.0f, 0.44f, true, t.text_primary,font::Align::Left, 192.0f);
            font::draw_line("Pratik -> Acil Girişimler dene!",  186.0f, 156.0f, 0.44f, true, t.accent,      font::Align::Left, 192.0f);
            break;
        }
        case TopicVisual::AbgMeter: {
            font::draw_line("Asit-Baz & Yüksek Anyon Açığı (GOLDMARK)", 200.0f, 35.0f, 0.54f, true, t.accent, font::Align::Center, 368.0f);
            int bx = 24, by = 58, bh = 16;
            ui::fill_rect(bx, by, 160, bh, t.danger);
            ui::fill_rect(bx + 160, by, 36, bh, t.ok);
            ui::fill_rect(bx + 196, by, 156, bh, t.ecg_caliper);
            font::draw_line("pH < 7.35 (Asidemi)", 24.0f, 78.0f, 0.46f, true, t.danger, font::Align::Left, 130.0f);
            font::draw_line("7.35-7.45", 202.0f, 78.0f, 0.46f, true, t.ok, font::Align::Center, 72.0f);
            font::draw_line("pH > 7.45 (Alkalemi)", 376.0f, 78.0f, 0.46f, true, t.ecg_caliper, font::Align::Right, 136.0f);
            ui::draw_card(24, 98, 352, 78, t.border, t.bg, t.surface);
            font::draw_line("AG = Na - (Cl + HCO3)  [Normal ≤ 12]  + 2.5×(4 - Albümin)", 200.0f, 105.0f, 0.46f, true, t.text_primary, font::Align::Center, 340.0f);
            font::draw_line("Winters: Beklenen pCO2 = 1.5 × HCO3 + 8 (± 2 mmHg)",       200.0f, 123.0f, 0.46f, true, t.accent,       font::Align::Center, 340.0f);
            font::draw_line("GOLDMARK: Glikol·Oksopr·L/D-Laktat·Metanol·Aspirin·Renal·Keto", 200.0f, 141.0f, 0.43f, true, t.danger, font::Align::Center, 344.0f);
            font::draw_line("İlaç & Lab -> Kan Gazı sekmesinde canlı test et!",         200.0f, 159.0f, 0.44f, false, t.ok,          font::Align::Center, 340.0f);
            break;
        }
        case TopicVisual::DecontamFlow: {
            font::draw_line("Zehirlenme & KBRN Dekontaminasyon Akışı", 200.0f, 35.0f, 0.56f, true, t.warn, font::Align::Center, 368.0f);
            struct Box { const char* h; const char* b; Color c; };
            Box bs[4] = {
                {"1. KKE + ABC",   "Önce kendini koru + O2/Glukoz/EKG", t.danger},
                {"2. Temizle",     "Kıyafet çıkar (%90!) + Bol suyla yıka", t.warn},
                {"3. Aktif Kömür", "1 g/kg (<1 sa) · Kostik/Alkol YASAK!", t.accent},
                {"4. Antidot",     "NAC · Nalokson · Atropin/PAM · NaHCO3", t.ok}
            };
            for (int i = 0; i < 4; ++i) {
                int bx = 16 + (i % 2) * 188, by = 56 + (i / 2) * 60;
                ui::draw_card(bx, by, 180, 52, bs[i].c, t.bg, t.surface);
                font::draw_line(bs[i].h, static_cast<float>(bx + 10), static_cast<float>(by + 6),  0.54f, true, bs[i].c, font::Align::Left, 162.0f);
                font::draw_wrapped(bs[i].b, static_cast<float>(bx + 10), static_cast<float>(by + 23), 162.0f, static_cast<float>(by + 20), static_cast<float>(by + 50), 0.43f, false, t.text_primary);
            }
            break;
        }
        case TopicVisual::O2HbCurve: {
            // Sigmoidal O2-Hb Dissociation Curve (Normal, Right Shift Bohr, Left Shift)
            int ox = 46, oy = 160, gw = 190, gh = 114;
            ui::draw_ecg_grid(ox, oy - gh, gw, gh, 8, t, GridMode::Major5mm);
            ui::vline(ox, oy - gh, gh, t.text_primary);
            ui::hline(ox, oy, gw, t.text_primary);
            font::draw_line("SaO2", static_cast<float>(ox - 6), static_cast<float>(oy - gh + 2), 0.44f, true, t.text_primary, font::Align::Right, 34.0f);
            font::draw_line("PaO2 (mmHg) →", static_cast<float>(ox + gw / 2), static_cast<float>(oy + 5), 0.44f, true, t.text_secondary, font::Align::Center, 160.0f);

            auto draw_hb = [&](double p50, Color col) {
                int py = oy;
                for (int i = 0; i < gw - 4; i += 2) {
                    double po2 = static_cast<double>(i) / static_cast<double>(gw) * 100.0;
                    double n = 2.7;
                    double sat = (po2 <= 0.1) ? 0.0 : std::pow(po2, n) / (std::pow(po2, n) + std::pow(p50, n));
                    int ny = std::clamp(oy - static_cast<int>(std::lround(sat * (gh - 10))), oy - gh + 4, oy - 1);
                    if (i == 0) py = ny;
                    ui::draw_trace_step(ox + 2 + i, py, ny, oy - gh + 2, oy - 1, 2, col);
                    py = ny;
                }
            };
            draw_hb(19.0, t.ecg_caliper); // Left shift (HbF / Alkaloz / CO)
            draw_hb(27.0, t.ok);          // Normal (P50 = 27 mmHg)
            draw_hb(38.0, t.danger);      // Right shift (CADET / Bohr!)

            ui::draw_card(244, 38, 140, 136, t.border, t.bg, t.surface);
            font::draw_line("O2-Hb Eğrisi", 314.0f, 44.0f, 0.52f, true, t.accent, font::Align::Center, 130.0f);
            ui::hline(252, 59, 124, t.border);
            font::draw_line("— Sola (O2 Tutar):", 250.0f, 66.0f,  0.44f, true, t.ecg_caliper, font::Align::Left, 128.0f);
            font::draw_line("  HbF · Alkaloz · CO",250.0f, 80.0f, 0.42f, false,t.text_muted,  font::Align::Left, 128.0f);
            font::draw_line("— Normal (P50: 27)",  250.0f, 98.0f,  0.44f, true, t.ok,          font::Align::Left, 128.0f);
            font::draw_line("— Sağa (CADET!):",    250.0f, 116.0f, 0.44f, true, t.danger,      font::Align::Left, 128.0f);
            font::draw_line("  CO2↑·Asit·DPG·Isı", 250.0f, 130.0f, 0.42f, false,t.text_muted,  font::Align::Left, 128.0f);
            font::draw_line("Dokuya O2 Bırakır!",  250.0f, 148.0f, 0.44f, true, t.warn,        font::Align::Left, 128.0f);
            break;
        }
        case TopicVisual::NephronMap: {
            font::draw_line("Nefron Segmentleri & Diüretik Hedefleri", 200.0f, 34.0f, 0.54f, true, t.accent, font::Align::Center, 368.0f);
            struct Seg { const char* h; const char* a; const char* b; Color c; };
            Seg ss[4] = {
                {"1. Proksimal", "%65 Na · %100 Glu", "SGLT2i / Asetaz.", t.accent},
                {"2. Henle (Çık)","Na-K-2Cl Pompası",  "Loop (Furosemid)", t.danger},
                {"3. Distal Tüb.","Na-Cl · Ca++ Tutar","Tiyazid (HCTZ)",   t.warn},
                {"4. Toplayıcı",  "Aldost. + ADH(V2)", "Spironol. / Vapt.",t.ok}
            };
            for (int i = 0; i < 4; ++i) {
                int sx = 16 + i * 93;
                ui::draw_card(sx, 54, 89, 100, ss[i].c, t.bg, t.surface);
                font::draw_line(ss[i].h, static_cast<float>(sx + 44), 62.0f,  0.46f, true, ss[i].c, font::Align::Center, 82.0f);
                ui::hline(sx + 6, 78, 77, t.border);
                font::draw_line(ss[i].a, static_cast<float>(sx + 44), 86.0f,  0.42f, false, t.text_primary, font::Align::Center, 82.0f);
                font::draw_line(ss[i].b, static_cast<float>(sx + 44), 118.0f, 0.43f, true, t.text_secondary, font::Align::Center, 82.0f);
                if (i < 3) ui::draw_line(sx + 89, 102, sx + 93, 102, 2, t.border_strong);
            }
            font::draw_line("Afferent (PG -> NSAİİ Kapatır!) · Efferent (Ang-II -> ACEi Açar!)",
                            200.0f, 164.0f, 0.46f, true, t.text_secondary, font::Align::Center, 368.0f);
            break;
        }
        case TopicVisual::MriSeqs: {
            font::draw_line("Beyin MR 4 Temel Sekans: T1 · T2 · FLAIR · DWI", 200.0f, 34.0f, 0.54f, true, t.accent, font::Align::Center, 368.0f);
            struct Seq { const char* name; const char* sub; Color csf; Color les; Color brain; };
            Seq sq[4] = {
                {"T1",    "Yağ+ · BOS-", Color::hex(0x0E1216), Color::hex(0x283038), Color::hex(0x6E7884)},
                {"T2",    "Su/Ödem ++",  Color::hex(0xF0F6FF), Color::hex(0xFFFFFF), Color::hex(0x4E5864)},
                {"FLAIR", "BOS- · MS++", Color::hex(0x0E1216), Color::hex(0xFFFFFF), Color::hex(0x525C68)},
                {"DWI",   "İnme +++!",   Color::hex(0x14181E), Color::hex(0xFFEA70), Color::hex(0x3A424C)}
            };
            for (int i = 0; i < 4; ++i) {
                int bx = 14 + i * 94, cx = bx + 45, cy = 98;
                ui::draw_card(bx, 52, 90, 126, i == 3 ? t.warn : t.border_strong, Color::hex(0x0A0E12), t.surface);
                ui::fill_circle(cx, cy, 30, Color::hex(0xB8C2CC));
                ui::fill_circle(cx, cy, 27, sq[i].brain);
                // Ventricles (CSF color!)
                ui::fill_rect(cx - 8, cy - 10, 6, 18, sq[i].csf);
                ui::fill_rect(cx + 2, cy - 10, 6, 18, sq[i].csf);
                // Bright lesion / acute stroke / MS plaque on right side
                ui::fill_circle(cx + 15, cy - 2, (i == 3 ? 8 : 6), sq[i].les);
                font::draw_line(sq[i].name, static_cast<float>(cx), 140.0f, 0.52f, true, i == 3 ? t.warn : Color::hex(0xFFFFFF), font::Align::Center, 82.0f);
                font::draw_line(sq[i].sub,  static_cast<float>(cx), 156.0f, 0.42f, false, Color::hex(0xB8C8D8), font::Align::Center, 82.0f);
            }
            break;
        }
        case TopicVisual::LabPanel: {
            font::draw_line("Hekim Hızlı Lab Referans & Panik Eşikleri", 200.0f, 34.0f, 0.54f, true, t.accent, font::Align::Center, 368.0f);
            struct Row { const char* k; const char* n; const char* p; Color c; };
            Row rs[6] = {
                {"Hb / PLT", "12-17 / 150-450k", "Hb<7 · PLT<20k!", t.danger},
                {"Na / K+",  "135-145 / 3.5-5.0","Na<120 · K>6.0!", t.danger},
                {"Kr / Gluk","0.6-1.2 / 70-100", "Gluk<50 / >400!", t.warn},
                {"Ca / INR", "8.5-10.5 / 0.8-1.2","Ca<7/>13 · INR>5",t.warn},
                {"Laktat",   "< 2.0 mmol/L",     "≥ 4.0 Ağır Şok!", t.danger},
                {"CRP / BNP","< 5 / < 100 pg/mL","PCT>2 · Trop↑!",  t.accent}
            };
            for (int i = 0; i < 6; ++i) {
                int ry = 54 + i * 21;
                ui::draw_card(16, ry, 368, 19, t.border, (i % 2 == 0) ? t.bg : t.surface_alt, t.surface);
                font::draw_line(rs[i].k, 24.0f,  static_cast<float>(ry + 3), 0.46f, true, t.text_primary, font::Align::Left, 78.0f);
                font::draw_line(rs[i].n, 108.0f, static_cast<float>(ry + 3), 0.45f, false, t.ok,          font::Align::Left, 132.0f);
                font::draw_line(rs[i].p, 376.0f, static_cast<float>(ry + 3), 0.45f, true, rs[i].c,        font::Align::Right, 134.0f);
            }
            break;
        }
        case TopicVisual::VaccineScreen: {
            font::draw_line("UÇEP 2020 — Ulusal Aşı & KETEM Tarama Takvimi", 200.0f, 34.0f, 0.52f, true, t.accent, font::Align::Center, 368.0f);
            ui::draw_card(16, 54, 368, 56, t.ok, t.bg, t.surface);
            font::draw_line("ÇOCUKLUK AŞILARI (TR Takvimi)", 24.0f, 59.0f, 0.48f, true, t.ok, font::Align::Left, 350.0f);
            font::draw_line("Doğum: HepB · 2-4-6.Ay: BCG+5'li+KPA+OPA · 12.Ay: KKK+Suçiç.", 24.0f, 75.0f, 0.44f, false, t.text_primary, font::Align::Left, 354.0f);
            font::draw_line("18-24.Ay: HepA+Rapel · 48.Ay: 4'lü+KKK2 · 13y: Td · Gebe: Grip/Td", 24.0f, 91.0f, 0.44f, false, t.text_secondary, font::Align::Left, 354.0f);

            ui::draw_card(16, 116, 368, 62, t.accent, t.bg, t.surface);
            font::draw_line("ULUSAL TARAMALAR (KETEM & Yenidoğan)", 24.0f, 121.0f, 0.48f, true, t.accent, font::Align::Left, 350.0f);
            font::draw_line("• Yenidoğan: Topuk Kanı (PKU/Hipotiroidi/SMA) + İşitme + Kalça USG", 24.0f, 137.0f, 0.44f, false, t.text_primary, font::Align::Left, 354.0f);
            font::draw_line("• Meme (40-69y/2y) · Serviks (30-65y/5y HPV) · Kolon (50-70y/2y GGK)", 24.0f, 153.0f, 0.44f, true, t.danger, font::Align::Left, 354.0f);
            break;
        }
        case TopicVisual::CognitiveBias:
        default: {
            font::draw_line("3 Katmanlı Klinik Güvenlik Piramidi", 200.0f, 35.0f, 0.56f, true, t.accent, font::Align::Center, 368.0f);
            ui::draw_card(90,  56, 220, 34, t.danger, blend_color(t.surface, t.danger, 36), t.surface);
            font::draw_line("1. ASLA ATLAMA (Ölümcül 4-6 Tanı!)", 200.0f, 67.0f, 0.50f, true, t.danger, font::Align::Center, 210.0f);
            ui::draw_card(54,  96, 292, 34, t.accent, blend_color(t.surface, t.accent, 32), t.surface);
            font::draw_line("2. EN OLASI TANILAR (Öykü + Muayene + Bayes)", 200.0f, 107.0f, 0.50f, true, t.accent, font::Align::Center, 280.0f);
            ui::draw_card(20, 136, 360, 38, t.ok,     blend_color(t.surface, t.ok, 28), t.surface);
            font::draw_line("3. GÜVENLİ TABURCULUK + KIRMIZI BAYRAK + TAKİP", 200.0f, 148.0f, 0.50f, true, t.ok, font::Align::Center, 348.0f);
            break;
        }
    }
}

void render_top(const UiContext& ctx, int stereo_px) {
    ThemeTokens t = theme::make_tokens(ctx.config.theme);
    ui::set_stereo_offset(0);
    font::set_stereo_offset(0);
    ui::fill_rect(0, 0, theme::kTopWidth, theme::kTopHeight, t.bg);

    render_top_bar(ctx, t);

    ui::set_stereo_offset(stereo_px);
    font::set_stereo_offset(stereo_px);

    if (ctx.modal == UiModal::Settings || ctx.modal == UiModal::ControlsHelp) {
        render_settings_preview_top(ctx, t);
        ui::set_stereo_offset(0); font::set_stereo_offset(0);
        return;
    }

    if (ctx.active_tab == MainTab::Clinic) {
        const auto& tp = ctx.current_clinic();
        render_topic_visual(tp.visual, ctx.sim_time, t);
        draw_footer_card(tp.badge, tp.title, tp.cant_miss, urgency_color(tp.urgency, t), t);
    } else if (ctx.active_tab == MainTab::Skills) {
        const auto& tp = ctx.current_skill();
        render_topic_visual(tp.visual, ctx.sim_time, t);
        draw_footer_card(tp.badge, tp.title, tp.pearl, t.accent, t);
    } else if (ctx.active_tab == MainTab::Drugs) {
        if (ctx.lab_sub == LabSubMode::Drugs) render_drug_top(ctx, t);
        else if (ctx.lab_sub == LabSubMode::Abg) render_abg_top(ctx, t);
        else if (ctx.tool_kind == ToolKind::Scores) render_scores_top(ctx, t);
        else if (ctx.tool_kind == ToolKind::Burn) render_burn_top(ctx, t);
        else if (ctx.tool_kind == ToolKind::Dose) render_dose_top(ctx, t);
        else render_general_calc_top(ctx, t);
    } else if (ctx.active_tab == MainTab::Practice) {
        if (ctx.hands_on != HandsOnMode::None) {
            render_practice_top(ctx, t);
        } else if (ctx.quiz.active) {
            const auto& qi = ctx.quiz.current_item();
            render_topic_visual(qi.visual, ctx.sim_time, t);
            if (ctx.quiz.finished) {
                char fb[72];
                std::snprintf(fb, sizeof(fb), "Test Bitti! Skor: %u · Doğru: %u/10",
                              static_cast<unsigned>(ctx.quiz.score), static_cast<unsigned>(ctx.quiz.correct_count));
                draw_footer_card("SONUÇ", fb, "İstatistiklerin kaydedildi. A: Yeni Rastgele 10 · B: Menü", t.accent, t);
            } else if (!ctx.quiz.answered) {
                ui::draw_card(8, 190, 384, 44, t.accent, t.surface, t.bg);
                font::draw_wrapped(qi.stem, 16.0f, 194.0f, 368.0f, 192.0f, 232.0f, 0.52f, true, t.text_primary);
            } else {
                bool ok = (ctx.quiz.picked_slot == ctx.quiz.correct_slot);
                draw_footer_card(ok ? "DOĞRU" : "YANLIŞ",
                                 ok ? "✓ DOĞRU KLİNİK KARAR!" : "✕ DOĞRU GEREKÇE:",
                                 qi.rationale, ok ? t.ok : t.danger, t);
            }
        } else {
            render_topic_visual(ctx.practice_sub == PracticeSub::Tests ? TopicVisual::CognitiveBias : TopicVisual::Abdomen9Quad, ctx.sim_time, t);
            char st[80];
            uint32_t acc = (ctx.stats.total_answered > 0) ? (ctx.stats.total_correct * 100u) / ctx.stats.total_answered : 0u;
            std::snprintf(st, sizeof(st), "Doğruluk: %%%u (%u/%u) · En İyi Seri: %u · Simülasyon: %u",
                          static_cast<unsigned>(acc), static_cast<unsigned>(ctx.stats.total_correct),
                          static_cast<unsigned>(ctx.stats.total_answered), static_cast<unsigned>(ctx.stats.best_streak),
                          static_cast<unsigned>(ctx.stats.sim_completed));
            draw_footer_card("PRATİK", "128 Soru (Rastgele 10) + 5 İnteraktif Uygulama", st, t.accent, t);
        }
    }

    ui::set_stereo_offset(0);
    font::set_stereo_offset(0);
}

} // namespace app_ui
} // namespace acil3ds
