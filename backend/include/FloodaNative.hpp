#ifndef FLOODA_NATIVE_HPP
#define FLOODA_NATIVE_HPP

#ifdef _WIN32
  #define FLOODA_EXPORT __declspec(dllexport)
#else
  #define FLOODA_EXPORT __attribute__((visibility("default"))) __attribute__((used))
#endif

extern "C" {

// Returns indicative risk level: 0 = LOW, 1 = MODERATE, 2 = HIGH
FLOODA_EXPORT int flooda_assess_risk(int q0, int q1, int q2, int q3, int q4);

// Returns recommended drinking water in liters (3 L * people * days)
FLOODA_EXPORT int flooda_calc_water_liters(int people, int days);

// Returns recommended dry food in tenths of a kg (e.g., 72 -> 7.2 kg)
FLOODA_EXPORT int flooda_calc_food_tenths_kg(int people, int days);

// Returns readiness percentage (0.0 - 100.0)
FLOODA_EXPORT double flooda_calc_readiness_pct(int completed, int total);

// Returns situation-based guidance string (static UTF-8) for situation index 0..5
FLOODA_EXPORT const char* flooda_decision_guidance(int situation_index);

} // extern "C"

#endif // FLOODA_NATIVE_HPP
