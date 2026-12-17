#ifndef FLOODA_TYPES_HPP
#define FLOODA_TYPES_HPP

#include <string>
#include <vector>

namespace flooda {

enum class FloodPhase {
    Before,
    During,
    After
};

struct SafetyTip {
    int id;
    FloodPhase phase;
    std::string category;
    std::string title;
    std::string guidance;
    std::string practicalExample;
};

struct ChecklistItem {
    int id;
    std::string category;
    std::string task;
    std::string priority; // "HIGH", "MEDIUM"
    bool completed;
};

struct EmergencyContact {
    std::string service;
    std::string number;
    std::string scope;
    std::string whenToCall;
};

struct QuizQuestion {
    int id;
    std::string question;
    std::vector<std::string> options; // 4 options (A-D)
    int correctIndex;                 // 0-based
    std::string explanation;
};

struct FamilyPlan {
    std::string emergencyContact;
    std::string meetingPoint;
    std::string evacuationDest;
    std::string medicalNote;
};

struct AppState {
    std::vector<SafetyTip> safetyTips;
    std::vector<ChecklistItem> checklist;
    std::vector<EmergencyContact> contacts;
    std::vector<QuizQuestion> quizQuestions;
    FamilyPlan familyPlan;
    int lastQuizScore = -1;
    int bestQuizScore = -1;
    int quizTotal = 0;
    std::string dataFilePath = "data/checklist_progress.txt";
    std::string quizFilePath = "data/quiz_history.txt";
    std::string familyPlanFilePath = "data/family_plan.txt";
};

} // namespace flooda

#endif // FLOODA_TYPES_HPP
