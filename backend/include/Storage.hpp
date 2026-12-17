#ifndef STORAGE_HPP
#define STORAGE_HPP

#include "FloodaTypes.hpp"

namespace flooda::storage {

bool saveChecklistProgress(const AppState& state);
bool loadChecklistProgress(AppState& state);

bool saveQuizHistory(const AppState& state);
bool loadQuizHistory(AppState& state);

bool saveFamilyPlan(const AppState& state);
bool loadFamilyPlan(AppState& state);

} // namespace flooda::storage

#endif // STORAGE_HPP
