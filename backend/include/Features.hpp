#ifndef FEATURES_HPP
#define FEATURES_HPP

#include "FloodaTypes.hpp"

namespace flooda::features {

double calculateReadinessPercentage(const std::vector<ChecklistItem>& items);
int countCompleted(const std::vector<ChecklistItem>& items);
std::vector<const SafetyTip*> searchSafetyTips(const std::vector<SafetyTip>& tips,
                                               const std::string& query);

void showDashboard(const AppState& state);
void runSafetyGuidanceMenu(const AppState& state);
void runSearchSafetyInfo(const AppState& state);
void runInteractiveChecklist(AppState& state);
void showPreparationProgress(const AppState& state);
void showIndianEmergencyContacts(const AppState& state);
void runFloodSafetyQuiz(AppState& state);
void showAboutProject();

} // namespace flooda::features

#endif // FEATURES_HPP
