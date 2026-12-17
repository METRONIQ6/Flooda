#ifndef WEB_SERVER_HPP
#define WEB_SERVER_HPP

#include "FloodaTypes.hpp"
#include <string>

namespace flooda::web {

class FloodaWebServer {
public:
    explicit FloodaWebServer(AppState& state, int port = 8090);
    int run();

private:
    std::string handleHttpRequest(const std::string& rawRequest);
    std::string buildHtmlResponse(const std::string& body, const std::string& status = "200 OK");
    std::string buildRedirectResponse(const std::string& location);

    std::string renderLayout(const std::string& title, const std::string& activeTab,
                             const std::string& contentHtml);
    std::string renderWelcome();
    std::string renderDashboard();
    std::string renderGuidance(const std::string& phaseFilter);
    std::string renderSearch(const std::string& query);
    std::string renderChecklist();
    std::string renderAnalytics();
    std::string renderContacts();
    std::string renderQuiz(int qIndex, int selectedOpt, int score, bool finished);
    std::string renderRiskAssessment(int mask);
    std::string renderSosGenerator(const std::string& name, const std::string& loc, int assist);
    std::string renderSupplyCalc(int people, int days);
    std::string renderFamilyPlan(bool saved);
    std::string renderWaterDanger(int level);
    std::string renderDecisionAssistant(int situation);
    std::string renderAbout();

    AppState& state_;
    int port_;
};

} // namespace flooda::web

#endif // WEB_SERVER_HPP
