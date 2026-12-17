#include "FloodaNative.hpp"
#include <algorithm>

extern "C" {

FLOODA_EXPORT int flooda_assess_risk(int q0, int q1, int q2, int q3, int q4) {
    int score = (q0 ? 1 : 0) + (q1 ? 1 : 0) + (q2 ? 1 : 0) + (q3 ? 1 : 0) + (q4 ? 1 : 0);
    if (score >= 4) return 2; // HIGH indicative risk
    if (score >= 2) return 1; // MODERATE indicative risk
    return 0;                 // LOW indicative risk
}

FLOODA_EXPORT int flooda_calc_water_liters(int people, int days) {
    int p = std::max(1, std::min(15, people));
    int d = std::max(1, std::min(7, days));
    return 3 * p * d;
}

FLOODA_EXPORT int flooda_calc_food_tenths_kg(int people, int days) {
    int p = std::max(1, std::min(15, people));
    int d = std::max(1, std::min(7, days));
    return 6 * p * d; // 0.6 kg * p * d in tenths
}

FLOODA_EXPORT double flooda_calc_readiness_pct(int completed, int total) {
    if (total <= 0) return 0.0;
    int clamped = std::max(0, std::min(total, completed));
    return (static_cast<double>(clamped) * 100.0) / static_cast<double>(total);
}

FLOODA_EXPORT const char* flooda_decision_guidance(int situation_index) {
    static const char* kGuidance[6] = {
        "1. Switch off main MCB & LPG regulator.\n2. Grab Go-Bag & waterproof IDs.\n3. Move to upper floor or relief camp.",
        "1. Move to open terrace/roof.\n2. Signal rescue with bright cloth & whistle.\n3. Call 112 or NDRF 1078 with landmark.",
        "1. Stop immediately — Turn Around, Don't Drown.\n2. Take high-ground detour.\n3. Exit stalled car if water rises.",
        "1. Stay at least 10 meters away.\n2. Warn others not to step into water.\n3. Call 112 and electricity board.",
        "1. Boil drinking water for 1+ minute.\n2. Have an electrician inspect wet wiring.\n3. Wear boots & gloves while cleaning.",
        "1. Charge phones & 10,000mAh power bank.\n2. Clear roof/street drains.\n3. Store 3L/person/day drinking water."
    };
    int idx = std::max(0, std::min(5, situation_index));
    return kGuidance[idx];
}

} // extern "C"
