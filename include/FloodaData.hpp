#ifndef FLOODA_DATA_HPP
#define FLOODA_DATA_HPP

#include "FloodaTypes.hpp"
#include <vector>

namespace flooda::data {

std::vector<SafetyTip> createDefaultSafetyTips();
std::vector<ChecklistItem> createDefaultChecklist();
std::vector<EmergencyContact> createIndianEmergencyContacts();
std::vector<QuizQuestion> createFloodQuizQuestions();
std::string phaseToString(FloodPhase phase);

} // namespace flooda::data

#endif // FLOODA_DATA_HPP
