#include "core/acil_engine.hpp"
#include "core/acil_models.hpp"
#include "core/acil_topics.hpp"
#include "core/drug_formulary.hpp"
#include "core/exam_atlas.hpp"
#include "core/quiz_bank.hpp"
#include "storage/storage.hpp"
#include "ui/theme.hpp"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <string>
#include <unordered_set>
#include <vector>

using namespace acil3ds;

static int g_tests = 0;

#define RUN_TEST(fn) do { \
    fn(); \
    ++g_tests; \
    std::printf("[PASS] %s\n", #fn); \
} while (0)

static void test_full_handbook_239_cards_14_scores_128_quiz() {
    assert(kClinicTopicCount == 67 && kSkillTopicCount == 56 && kFormularySize == 116 && kAcilScoreCount == 14);
    assert(kRedFlagBankSize == 32 && kOralExamBankSize == 32 && kDrugExamBankSize == 32 && kAbgRadBankSize == 32);

    int cg[kClinicGroupCount] = {};
    std::unordered_set<uint16_t> cids;
    for (const auto& a : kClinicTopics) {
        assert(a.id > 0 && cids.insert(a.id).second);
        assert(a.title && a.title[0] && a.cant_miss && a.cant_miss[0]);
        assert(a.point_count >= 5 && a.point_count <= 6);
        ++cg[static_cast<int>(a.group)];
    }
    assert(cg[0] == 14 && cg[1] == 10 && cg[2] == 13 && cg[3] == 12 && cg[4] == 10 && cg[5] == 8);

    int sg[kSkillGroupCount] = {};
    std::unordered_set<uint16_t> sids;
    for (const auto& s : kSkillTopics) {
        assert(s.id > 0 && sids.insert(s.id).second);
        assert(s.title && s.title[0] && s.pearl && s.pearl[0]);
        assert(s.point_count >= 5 && s.point_count <= 6);
        ++sg[static_cast<int>(s.group)];
    }
    assert(sg[0] == 22 && sg[1] == 10 && sg[2] == 12 && sg[3] == 12);

    std::unordered_set<uint16_t> dids;
    for (const auto& d : kFormulary) {
        assert(d.id > 0 && dids.insert(d.id).second);
        assert(d.name && d.dose && d.route && d.warning);
    }
    for (const auto& sc : kAcilScores) {
        assert(sc.item_count >= 3 && sc.item_count <= 8);
    }
}

static void test_abg_parkland_and_5_general_calculators() {
    AbgState abg{};
    engine::apply_abg_preset(abg, 1); // DKA
    auto a1 = engine::analyze_abg(abg);
    assert(a1.ag_corr > 25.0f && a1.urgency == Urgency::Critical);
    assert(std::abs(a1.winters_lo - 18.0f) < 0.1f && std::abs(a1.winters_hi - 22.0f) < 0.1f);

    BurnFluidState bf{}; bf.weight_kg = 70; bf.region_mask = 0x06u;
    auto br = engine::compute_burn_fluids(bf);
    assert(br.tbsa_pct == 36 && br.parkland_total_ml == 10080 && br.hs_daily_ml == 2500);

    GeneralCalcState gs{};
    gs.calc_mode = 0; gs.ca_mgdl = 7.6f; gs.alb_gdl = 2.5f;
    assert(std::abs(engine::compute_general_calc(gs).value - 8.8f) < 0.05f);
    gs.calc_mode = 1; gs.na_meq = 130; gs.glu_mgdl = 600;
    assert(std::abs(engine::compute_general_calc(gs).value - 138.0f) < 0.05f);
    gs.calc_mode = 2; gs.age_yr = 68; gs.weight_kg = 72; gs.cr_mgdl = 1.0f; gs.female = false;
    assert(std::abs(engine::compute_general_calc(gs).value - 72.0f) < 0.1f);
    gs.calc_mode = 3; gs.weight_kg = 75; gs.height_cm = 175;
    assert(std::abs(engine::compute_general_calc(gs).value - 24.49f) < 0.1f);
    gs.calc_mode = 4; gs.sbp = 120; gs.dbp = 60;
    assert(std::abs(engine::compute_general_calc(gs).value - 80.0f) < 0.1f);
}

static void test_random_10_quiz_239_search_and_storage() {
    UserStats st{};
    QuizSession qz{};
    qz.start(QuizMode::OralExam, 9001u);
    std::vector<int> r1;
    std::unordered_set<int> u1;
    for (int i = 0; i < 10; ++i) {
        r1.push_back(qz.cur_bank_idx);
        assert(u1.insert(qz.cur_bank_idx).second);
        assert(qz.submit(qz.correct_slot, st));
        qz.advance();
    }
    assert(qz.finished);

    qz.start(QuizMode::OralExam, 9001u);
    std::vector<int> r2;
    for (int i = 0; i < 10; ++i) {
        r2.push_back(qz.cur_bank_idx);
        qz.submit(qz.correct_slot, st);
        qz.advance();
    }
    assert(r1 != r2);

    assert(!search::query_all("anafilaksi").empty());
    assert(!search::query_all("bohr").empty());
    assert(!search::query_all("flair").empty());
    assert(!search::query_all("metformin").empty());
    assert(!search::query_all("ketem").empty());
    assert(!search::query_all("saag").empty());

    std::string root = "/tmp/acil3ds_v2_unit_sd";
    AppConfig cfg{}; cfg.theme = ThemeMode::PhilipsNavy;
    st.toggle_fav_drug(81);
    assert(storage::save_all(cfg, st, root));
    AppConfig lcfg{}; UserStats lst{};
    assert(storage::load_all(lcfg, lst, root));
    assert(lcfg.theme == ThemeMode::PhilipsNavy && lst.is_fav_drug(81));
}

int main() {
    RUN_TEST(test_full_handbook_239_cards_14_scores_128_quiz);
    RUN_TEST(test_abg_parkland_and_5_general_calculators);
    RUN_TEST(test_random_10_quiz_239_search_and_storage);
    std::printf("All %d Acil3DS v2.0 Final unit tests passed.\n", g_tests);
    return 0;
}
