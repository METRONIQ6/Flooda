# Flooda — 20 Key Development Prompts (Start to End Journey)

This document summarizes the **20 most important milestone prompts and engineering decisions** from the start of the **Flooda** project to its final Android APK & GitHub Release.

| # | Stage | Key Prompt / Milestone |
| :---: | :--- | :--- |
| **1** | **Environment Setup** | Configure Windows C++ development environment with VS Code, MSYS2 UCRT64, GCC/G++ (`16.2.0`), and `Path` (`C:\msys64\ucrt64\bin`). |
| **2** | **Core Console Project** | Build the **Flooda** C++17 Disaster Management (Flood Preparation) application with a colourful dashboard, Before/During/After safety guidance, searchable tips, interactive checklist, auto-save/load, Indian emergency helplines, and flood safety quiz. |
| **3** | **VS Code & Automation** | Configure `.vscode/tasks.json`, `launch.json`, `c_cpp_properties.json`, one-click `build.bat` / `run.bat`, and automated unit/persistence tests (`test_flooda.cpp`). |
| **4** | **Quality Check & GDB** | Audit all features, emergency contact accuracy, input validation, and persistence; install MSYS2 `gdb` (`18.1`) for debugging; add academic abstract, objectives, modules, algorithms, and viva Q&A to documentation. |
| **5** | **Win32 Mobile GUI** | Convert Flooda into a native **400 × 800 mobile-style Windows GUI** using C++17, Win32 API, and double-buffered GDI+ with a blue-and-white rounded-card interface. |
| **6** | **Localhost C++ Server** | Add a pure C++17 WinSock2 HTTP server (`FloodaWeb.exe`) so Flooda can also be previewed and tested interactively on `http://localhost:8090/`. |
| **7** | **GitHub Initialization** | Initialize Git, configure `.gitignore`, and push the Flooda repository to GitHub (`METRONIQ6/Flooda`). |
| **8** | **Mobile Device Frame** | Upgrade the localhost mobile preview with a realistic **iPhone 17 Pro Max** frame (Dynamic Island, titanium bezel, side buttons, status bar, and home indicator). |
| **9** | **Feature 1 – Flood Risk Check** | Add **Personal Flood Risk Assessment** using 5 simple Yes/No questions with indicative risk levels (`LOW` / `MODERATE` / `HIGH`) and a clear educational disclaimer. |
| **10** | **Feature 2 – One-Touch SOS** | Add **One-Touch SOS Message Generator** taking name, manual location, and assistance type with copy-to-clipboard and `112` dialer support (never auto-sending). |
| **11** | **Feature 3 – Supply Calculator** | Add **Emergency Supply Calculator** computing drinking water (`3 L/person/day`), dry food (`0.6 kg/person/day`), ORS packets, flashlights, and power banks. |
| **12** | **Feature 4 – Family Safety Plan** | Add **Family Safety Plan** to store emergency contacts, meeting points, evacuation destinations, and medical notes locally. |
| **13** | **Feature 5 – Water Danger** | Add **Floodwater Danger Awareness** with an interactive visual depth gauge (`15 cm` to `120+ cm`) and pedestrian/vehicle safety warnings. |
| **14** | **Feature 6 – Decision Assistant** | Add **Smart Safety Decision Assistant** providing situation-based **Do This Now** and **Avoid** instructions for 6 real-world flood scenarios. |
| **15** | **Flutter Material 3 Design** | Upgrade the mobile UI to **Material Design 3** aesthetics with a pill-shaped bottom `NavigationBar` and `SOS` `FloatingActionButton`. |
| **16** | **Native Android APK Toolchain** | Install **JDK 17**, **Flutter SDK**, and **Android SDK / NDK / CMake** to compile a real installable Android `.apk`. |
| **17** | **Organized Architecture** | Restructure the project into `frontend/` (Flutter & Dart), `backend/` (C++17 & `CMakeLists.txt`), `native_bridge/`, `docs/`, `scripts/`, and `release/`. |
| **18** | **Dart FFI & Android NDK** | Integrate C++17 business logic (`libflooda_native.so`) into Flutter via **Dart FFI** (`NativeBridge`), add Light/Dark mode, and add a local data reset option. |
| **19** | **Testing & Release APK** | Run C++17 backend tests, `flutter analyze`, and `flutter test`; build and verify `Flooda-v1.0.0.apk` (`50.2 MB`, SHA-256 verified) with `libflooda_native.so` bundled. |
| **20** | **GitHub Cleanup, Release & Dual Output** | Clean repository clutter, publish `v1.0.0` APK on GitHub Releases, document the 20-prompt journey, and support both **APK download** and **localhost preview**. |
