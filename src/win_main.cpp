#include "Win32App.hpp"
#include "FloodaData.hpp"
#include "FloodaTypes.hpp"
#include "Storage.hpp"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    using namespace flooda;

    AppState state;
    state.safetyTips    = data::createDefaultSafetyTips();
    state.checklist     = data::createDefaultChecklist();
    state.contacts      = data::createIndianEmergencyContacts();
    state.quizQuestions = data::createFloodQuizQuestions();
    state.quizTotal     = static_cast<int>(state.quizQuestions.size());

    // Restore persisted user progress
    storage::loadChecklistProgress(state);
    storage::loadQuizHistory(state);

    gui::FloodaGuiApp app(state);
    if (!app.create(hInstance, nCmdShow)) {
        MessageBoxW(nullptr, L"Failed to initialize Flooda graphical window.",
                    L"Flooda Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    return app.runMessageLoop();
}
