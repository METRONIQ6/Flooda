/* Flooda Native C++17 FFI ABI Contract */
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

int flooda_assess_risk(int q0, int q1, int q2, int q3, int q4);
int flooda_calc_water_liters(int people, int days);
int flooda_calc_food_tenths_kg(int people, int days);
double flooda_calc_readiness_pct(int completed, int total);
const char* flooda_decision_guidance(int situation_index);

#ifdef __cplusplus
}
#endif
