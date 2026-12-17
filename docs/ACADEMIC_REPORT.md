# Flooda — Academic Project Report

| Field | Details |
| :--- | :--- |
| **Project Name** | Flooda |
| **Student Name** | BALAGOWTHAM G |
| **Register Number** | 2526J0818 |
| **Department** | IT |
| **Class** | II A |
| **Domain** | Disaster Management |
| **Topic** | Flood Preparation |
| **Stack** | Flutter & Dart (Frontend), C++17 (Backend), Dart FFI & Android NDK, SharedPreferences |

---

## 1. Abstract

Floods are among the most frequent and destructive natural disasters in India, often disrupting electricity, communication networks, and access to clean water. **Flooda** is an offline-first Android disaster preparedness and response application built with **Flutter (Material 3)** for the mobile UI and a **C++17 native backend** integrated via **Dart FFI** and **Android NDK/CMake**. It organizes flood-safety protocols into **Before**, **During**, and **After** phases with practical examples, provides instant keyword search, tracks household readiness through a persistent 15-item checklist with category-wise analytics, lists verified Indian emergency helplines, evaluates knowledge via a 10-question quiz, and adds six practical tools: Personal Flood Risk Assessment, One-Touch SOS Message Generator, Emergency Supply Calculator, Family Safety Plan, Floodwater Danger Awareness, and Smart Safety Decision Assistant.

---

## 2. Objectives

1. Present structured, phase-wise flood safety guidance (Before, During, After) with practical examples.
2. Enable rapid, case-insensitive offline search across all safety topics.
3. Track household preparedness with an interactive checklist, readiness percentage, and category analytics.
4. Provide verified Indian emergency helplines (`112`, `1078`, `1070`, `1077`, `108`, `101`, `100`, `1091`, `1098`, `1916`).
5. Integrate a native C++17 decision and calculation engine via Dart FFI (`libflooda_native.so`).
6. Ensure 100% offline privacy with local storage and a one-tap data reset option.

---

## 3. Algorithms

### A. Indicative Flood Risk Assessment (`flooda_assess_risk` in C++17)
- Sums 5 binary vulnerability indicators (`q0..q4`).
- Maps `score >= 4 -> HIGH (2)`, `score >= 2 -> MODERATE (1)`, `score < 2 -> LOW (0)`.
- Clearly labelled as an educational self-check, not an official IMD/CWC forecast.

### B. Emergency Supply Calculation (`flooda_calc_water_liters`, `flooda_calc_food_tenths_kg`)
- Clamps `people` to `[1, 15]` and `days` to `[1, 7]`.
- Computes drinking water as $3 \times \text{people} \times \text{days}$ liters and dry food as $0.6 \times \text{people} \times \text{days}$ kg.

### C. Case-Insensitive Keyword Search & Readiness Analytics
- Normalizes query and safety fields to lowercase before substring matching.
- Aggregates checklist completion per category to highlight pending `HIGH`-priority tasks.

---

## 4. Viva Questions & Answers

1. **Q: How does Flutter communicate with C++17 in Flooda?**
   **A:** Through **Dart FFI** (`dart:ffi`). CMake and Android NDK compile `backend/src/FloodaNative.cpp` into `libflooda_native.so`, and `NativeBridge` in `frontend/lib/services/native_bridge.dart` loads and invokes the `extern "C"` functions directly.
2. **Q: Why is Flooda designed to work completely offline?**
   **A:** During severe floods, cellular towers and internet services frequently fail. Storing safety guides, helplines, checklists, and family plans locally ensures critical information remains accessible.
3. **Q: How is user data stored and protected?**
   **A:** All user data (checklist state, quiz scores, family safety plan) is stored locally on the device via `SharedPreferences` with zero cloud uploads or login requirements, and users can reset all saved data anytime.
4. **Q: What is the difference between `112`, `1078`, `1070`, and `1077` in India?**
   **A:** `112` is the unified National Emergency Response number (ERSS), `1078` is the NDRF disaster rescue helpline, `1070` is the State Disaster Management Authority (SDMA), and `1077` is the District Emergency Operation Centre (DEOC).
