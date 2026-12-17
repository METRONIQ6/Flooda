#include "Features.hpp"
#include "FloodaData.hpp"
#include "FloodaTypes.hpp"
#include "Storage.hpp"
#include "TerminalUI.hpp"

#include <iostream>

int main() {
    using namespace flooda;

    ui::initConsole();

    AppState state;
    state.safetyTips    = data::createDefaultSafetyTips();
    state.checklist     = data::createDefaultChecklist();
    state.contacts      = data::createIndianEmergencyContacts();
    state.quizQuestions = data::createFloodQuizQuestions();
    state.quizTotal     = static_cast<int>(state.quizQuestions.size());

    // Automatically load saved checklist and quiz progress on startup
    storage::loadChecklistProgress(state);
    storage::loadQuizHistory(state);

    while (true) {
        features::showDashboard(state);
        int choice = ui::readIntInRange("  Select an option (0-7): ", 0, 7);

        if (std::cin.eof() && choice == 0) {
            break;
        }

        switch (choice) {
            case 1:
                features::runSafetyGuidanceMenu(state);
                break;
            case 2:
                features::runSearchSafetyInfo(state);
                break;
            case 3:
                features::runInteractiveChecklist(state);
                break;
            case 4:
                features::showPreparationProgress(state);
                break;
            case 5:
                features::showIndianEmergencyContacts(state);
                break;
            case 6:
                features::runFloodSafetyQuiz(state);
                break;
            case 7:
                features::showAboutProject();
                break;
            case 0:
                storage::saveChecklistProgress(state);
                storage::saveQuizHistory(state);
                std::cout << "\n" << ui::GREEN << ui::BOLD
                          << "  Progress saved. Stay safe and prepared! Goodbye.\n"
                          << ui::RESET;
                return 0;
            default:
                break;
        }
    }

    return 0;
}
