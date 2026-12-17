# Flooda

![Platform](https://img.shields.io/badge/Platform-Android-00796B)
![Frontend](https://img.shields.io/badge/Frontend-Flutter%20%26%20Dart-1565C0)
![Backend](https://img.shields.io/badge/Backend-C%2B%2B17%20(Dart%20FFI)-0D47A1)
![Version](https://img.shields.io/badge/Release-v1.0.0-2E7D32)

**Flooda** is an offline-capable Android disaster preparedness application that helps individuals and families prepare for floods through practical safety guidance, interactive checklists, emergency planning, and situation-based assistance.

---

## Try Flooda (Android APK & Localhost Preview)

You can run and verify **Flooda** in two ways:

### 1. Download Android App (`.apk`)

- **Latest Release:** [Download Flooda-v1.0.0.apk](https://github.com/METRONIQ6/Flooda/releases/download/v1.0.0/Flooda-v1.0.0.apk)
- **Version:** `v1.0.0` (`1.0.0+1`)
- **Minimum Supported Android Version:** Android 7.0 (API 24) and above

1. Download `Flooda-v1.0.0.apk` from the [GitHub Releases](https://github.com/METRONIQ6/Flooda/releases/tag/v1.0.0) page on your Android device.
2. Tap the downloaded `.apk` file.
3. If prompted, enable **Install unknown apps** for your browser or file manager.
4. Tap **Install** and open **Flooda**.

### 2. Run on Localhost (`http://localhost:8090/`)

Preview the full mobile interface directly in your browser using the built-in C++17 WinSock2 server:

```bat
scripts\run_localhost.bat
```

Or compile and start manually with `g++`:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 -Ibackend/include backend/src/web_main.cpp backend/src/WebServer.cpp backend/src/FloodaData.cpp backend/src/TerminalUI.cpp backend/src/Storage.cpp backend/src/Features.cpp backend/src/FloodaNative.cpp -lws2_32 -o FloodaWeb.exe
./FloodaWeb.exe
```

Then open **http://localhost:8090/** in your browser.

---

## Key Features

- **Home Dashboard & Checklist:** Track household readiness with a 15-item preparation checklist, live progress bar, and category-wise analytics.
- **Before, During & After-Flood Guidance:** Practical safety protocols with real-world examples and instant keyword search.
- **Indian Emergency Helplines:** Offline directory of verified numbers (`112`, `1078`, `1070`, `1077`, `108`, `101`, `100`, `1091`, `1098`, `1916`).
- **Flood Safety Quiz:** 10-question awareness quiz with explanations and locally saved best/last scores.
- **Personal Flood Risk Assessment:** Simple 5-question self-check powered by C++17 logic that provides indicative risk levels (educational only, not an official flood forecast).
- **One-Touch SOS Generator:** Builds a structured emergency message from your name, manual location, and assistance needed, with copy and dialer (`112`) options—never sending messages or placing calls automatically.
- **Emergency Supply Calculator:** Estimates drinking water, dry food, ORS packets, flashlights, and power banks by family size and days.
- **Family Safety Plan:** Saves emergency contacts, meeting points, evacuation destinations, and medical notes locally.
- **Floodwater Danger Awareness:** Visual depth gauge (`15 cm` to `120+ cm`) with pedestrian and vehicle warnings.
- **Smart Safety Decision Assistant:** Situation-based **Do This Now** and **Avoid** instructions for common flood emergencies.
- **Light & Dark Modes + Data Reset:** Material Design 3 interface with a theme toggle and a one-tap option to reset locally saved data.

---

## Technology Stack

- **Frontend:** Flutter and Dart (Material Design 3)
- **Backend:** C++17 (`FloodaNative`, `FloodaData`, `Features`, `Storage`)
- **Native Integration:** Dart FFI (`dart:ffi`) and Android NDK / CMake (`libflooda_native.so`)
- **Local Storage:** `SharedPreferences` for offline persistence

---

## Project Architecture

```text
+-------------------------------------------------------+
|              Flutter UI (Material 3, Dart)            |
|  Dashboard • Guidance • Checklist • Quiz • 6 Tools    |
+---------------------------+---------------------------+
                            |
                            v  (dart:ffi)
+-------------------------------------------------------+
|           Native Bridge (native_bridge.dart)          |
+---------------------------+---------------------------+
                            |
                            v  (libflooda_native.so)
+-------------------------------------------------------+
|          C++17 Backend (Android NDK / CMake)          |
|  Risk Assessment • Supply Calc • Decision Assistant   |
+---------------------------+---------------------------+
                            |
                            v
+-------------------------------------------------------+
|         Local Storage (SharedPreferences, Offline)    |
+-------------------------------------------------------+
```

---

## Project Structure

```text
Flooda/
├── frontend/               # Flutter & Dart Android application
│   ├── lib/
│   │   ├── data/           # Curated safety guides, contacts, quiz data
│   │   ├── models/         # Core Dart data models
│   │   ├── screens/        # Feature screens and interactive tools
│   │   ├── services/       # Dart FFI NativeBridge & SharedPreferences storage
│   │   └── main.dart       # App entry point, Material 3 theme & navigation
│   ├── android/            # Android Gradle & NDK configuration
│   ├── test/               # Flutter widget & FFI integration tests
│   └── pubspec.yaml        # Flutter dependencies and app version
├── backend/                # C++17 core logic & native library
│   ├── include/            # C++ headers & C ABI declarations
│   ├── src/                # C++17 implementations & FFI exports
│   ├── tests/              # C++ unit & persistence tests
│   └── CMakeLists.txt      # CMake build configuration for libflooda_native.so
├── native_bridge/          # C ABI contract header (flooda_ffi.h)
├── docs/                   # Academic report, algorithms & viva Q&A
├── scripts/                # Build and test automation scripts
└── release/                # Local release APK output folder
```

---

## Getting Started

### Prerequisites

- Flutter SDK (stable)
- Java JDK 17
- Android SDK, NDK, and CMake
- C++17 compiler (for running desktop backend unit tests)

### Build & Test

```bash
# Run Flutter analysis and unit/widget tests
cd frontend
flutter pub get
flutter analyze
flutter test

# Build release Android APK
flutter build apk --release
```

Detailed academic documentation, algorithms, and viva preparation notes are available in [docs/ACADEMIC_REPORT.md](docs/ACADEMIC_REPORT.md).  
The 20 key milestone prompts from start to finish are documented in [docs/PROMPT_JOURNEY.md](docs/PROMPT_JOURNEY.md).

---

## Developer

**BALAGOWTHAM G**  
Department of Information Technology  
Class: II A  
Project: Flooda – Flood Preparation

---

## Safety Disclaimer

Flooda provides educational flood preparedness guidance and indicative self-assessments only. It does **not** replace official meteorological alerts, flood forecasts (IMD/CWC), or professional emergency rescue services. In an emergency, contact **112** or **1078** (NDRF).
