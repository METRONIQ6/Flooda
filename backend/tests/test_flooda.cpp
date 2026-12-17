#include "Features.hpp"
#include "FloodaData.hpp"
#include "FloodaNative.hpp"
#include "FloodaTypes.hpp"
#include "Storage.hpp"
#include "TerminalUI.hpp"

#include <cassert>
#include <cmath>
#include <filesystem>
#include <iostream>

int main() {
    using namespace flooda;

    // 1. Verify datasets
    auto tips = data::createDefaultSafetyTips();
    auto checklist = data::createDefaultChecklist();
    auto contacts = data::createIndianEmergencyContacts();
    auto quiz = data::createFloodQuizQuestions();

    assert(tips.size() == 15);
    assert(checklist.size() == 15);
    assert(contacts.size() >= 10);
    assert(quiz.size() == 10);

    // 2. Verify Before, During, After phases are all represented
    int beforeCount = 0, duringCount = 0, afterCount = 0;
    for (const auto& t : tips) {
        if (t.phase == FloodPhase::Before) ++beforeCount;
        if (t.phase == FloodPhase::During) ++duringCount;
        if (t.phase == FloodPhase::After)  ++afterCount;
        assert(!t.title.empty());
        assert(!t.guidance.empty());
        assert(!t.practicalExample.empty());
    }
    assert(beforeCount >= 5 && duringCount >= 5 && afterCount >= 5);

    // 3. Verify search (case-insensitive across title/guidance/example)
    auto waterMatches = features::searchSafetyTips(tips, "WATER");
    assert(!waterMatches.empty());
    auto ndrfMatches = features::searchSafetyTips(tips, "ndrf");
    assert(!ndrfMatches.empty());
    auto noneMatches = features::searchSafetyTips(tips, "xyznonexistent123");
    assert(noneMatches.empty());

    // 4. Verify readiness calculation
    assert(std::fabs(features::calculateReadinessPercentage(checklist) - 0.0) < 1e-6);
    checklist[0].completed = true;
    checklist[1].completed = true;
    checklist[2].completed = true; // 3 / 15 = 20.0%
    assert(features::countCompleted(checklist) == 3);
    assert(std::fabs(features::calculateReadinessPercentage(checklist) - 20.0) < 1e-6);

    // 5. Verify save & load persistence using temporary test file
    AppState saveState;
    saveState.checklist = checklist;
    saveState.dataFilePath = "data/test_checklist_progress.txt";
    saveState.quizFilePath = "data/test_quiz_history.txt";
    saveState.lastQuizScore = 8;
    saveState.bestQuizScore = 9;
    saveState.quizTotal = 10;

    assert(storage::saveChecklistProgress(saveState));
    assert(storage::saveQuizHistory(saveState));

    AppState loadState;
    loadState.checklist = data::createDefaultChecklist();
    loadState.dataFilePath = saveState.dataFilePath;
    loadState.quizFilePath = saveState.quizFilePath;

    assert(storage::loadChecklistProgress(loadState));
    assert(storage::loadQuizHistory(loadState));
    assert(loadState.checklist[0].completed == true);
    assert(loadState.checklist[1].completed == true);
    assert(loadState.checklist[2].completed == true);
    assert(loadState.checklist[3].completed == false);
    assert(loadState.lastQuizScore == 8);
    assert(loadState.bestQuizScore == 9);
    assert(loadState.quizTotal == 10);

    // Clean up temporary test files
    std::error_code ec;
    std::filesystem::remove(saveState.dataFilePath, ec);
    std::filesystem::remove(saveState.quizFilePath, ec);

    // 6. Verify FamilyPlan save & load persistence
    AppState fpSave;
    fpSave.familyPlanFilePath = "data/test_family_plan.txt";
    fpSave.familyPlan = { "Ravi - 9876543210", "Govt School Gate", "Ward 12 Shelter", "Insulin kit" };
    assert(storage::saveFamilyPlan(fpSave));

    AppState fpLoad;
    fpLoad.familyPlanFilePath = fpSave.familyPlanFilePath;
    assert(storage::loadFamilyPlan(fpLoad));
    assert(fpLoad.familyPlan.emergencyContact == "Ravi - 9876543210");
    assert(fpLoad.familyPlan.meetingPoint == "Govt School Gate");
    assert(fpLoad.familyPlan.evacuationDest == "Ward 12 Shelter");
    assert(fpLoad.familyPlan.medicalNote == "Insulin kit");
    std::filesystem::remove(fpSave.familyPlanFilePath, ec);

    // 7. Verify Indian emergency contacts include 112 and 1078
    bool has112 = false, has1078 = false;
    for (const auto& c : contacts) {
        if (c.number == "112") has112 = true;
        if (c.number == "1078") has1078 = true;
    }
    assert(has112 && has1078);

    // 8. Verify C++17 Native FFI functions
    assert(flooda_assess_risk(0, 0, 0, 0, 0) == 0);
    assert(flooda_assess_risk(1, 1, 0, 0, 0) == 1);
    assert(flooda_assess_risk(1, 1, 1, 1, 0) == 2);
    assert(flooda_calc_water_liters(4, 3) == 36);
    assert(flooda_calc_food_tenths_kg(4, 3) == 72);
    assert(std::fabs(flooda_calc_readiness_pct(3, 15) - 20.0) < 1e-6);
    assert(std::string(flooda_decision_guidance(0)).find("MCB") != std::string::npos);

    std::cout << "[PASS] All Flooda unit & persistence tests passed!\n";
    return 0;
}
