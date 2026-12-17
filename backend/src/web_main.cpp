#include "WebServer.hpp"
#include "FloodaData.hpp"
#include "FloodaTypes.hpp"
#include "Storage.hpp"

int main() {
    using namespace flooda;

    AppState state;
    state.safetyTips    = data::createDefaultSafetyTips();
    state.checklist     = data::createDefaultChecklist();
    state.contacts      = data::createIndianEmergencyContacts();
    state.quizQuestions = data::createFloodQuizQuestions();
    state.quizTotal     = static_cast<int>(state.quizQuestions.size());

    storage::loadChecklistProgress(state);
    storage::loadQuizHistory(state);
    storage::loadFamilyPlan(state);

    web::FloodaWebServer server(state, 8090);
    return server.run();
}
