# Flooda — Flood Preparedness & Disaster Management System (Win32 Mobile GUI)

**Flooda** is an interactive, modern **400 × 800 mobile-style graphical desktop application** built with **C++17 and the native Windows Win32 API / GDI+**, designed for **Disaster Management (Flood Preparation)**. It operates completely offline with zero external frameworks, helping individuals and families prepare before floods, survive safely during floods, recover after floods, track emergency readiness, access verified Indian emergency helplines, and test their knowledge through an interactive quiz.

---

## Student & Project Details

| Field | Details |
| :--- | :--- |
| **Project Name** | Flooda |
| **Student Name** | BALAGOWTHAM G |
| **Register Number** | 2526J0818 |
| **Department** | IT |
| **Class** | II A |
| **Domain** | Disaster Management |
| **Topic** | Flood Preparation |
| **Language & Standard** | C++17 (Standard Library + Native Win32 API / GDI+) |
| **Compiler & Debugger** | MSYS2 UCRT64 GCC/G++ (`16.2.0`), GDB (`C:\msys64\ucrt64\bin\gdb.exe`) |
| **IDE** | Visual Studio Code |

---

## 1. Project Abstract

Floods are among the most frequent and destructive natural disasters in India, often disrupting electricity, communication networks, and access to clean water. **Flooda** is a lightweight, offline-first C++17 disaster preparedness and response assistant built to bridge the gap between awareness and actionable readiness. Using a colourful terminal dashboard, Flooda organizes critical flood-safety protocols into **Before**, **During**, and **After** phases with practical real-world examples, provides instant keyword search, tracks household preparedness through a persistent 15-item checklist with category-wise analytics, lists verified Indian emergency helplines (`112`, `1078`, `1070`, `1077`, `108`, `101`, `100`, `1091`, `1098`, `1916`), and reinforces safety knowledge via an interactive 10-question quiz.

---

## 2. Objectives

1. **Structured Disaster Guidance**: Present clear, phase-wise flood safety protocols (Before, During, After) paired with practical examples.
2. **Rapid Information Retrieval**: Enable fast, case-insensitive keyword search across all safety topics.
3. **Quantifiable Readiness Tracking**: Provide an interactive emergency preparation checklist with automatic file persistence and visual progress bars.
4. **Actionable Analytics**: Break down readiness by category (`Emergency Kit`, `Power & Comms`, `Documents`, `Home Prep`, `Evacuation Plan`, `Recovery`) and highlight pending high-priority actions.
5. **Emergency Access**: Provide an offline directory of Indian disaster and emergency helplines.
6. **Awareness Assessment**: Evaluate user preparedness knowledge using an interactive quiz with immediate explanations and score history.
7. **Reliability & Portability**: Ensure strict input validation and zero external library dependencies using pure C++17.

---

## 3. System Modules

| Module | Files | Responsibility |
| :--- | :--- | :--- |
| **Core Data Models** | `include/FloodaTypes.hpp` | Defines `FloodPhase`, `SafetyTip`, `ChecklistItem`, `EmergencyContact`, `QuizQuestion`, and `AppState`. |
| **Knowledge Base** | `include/FloodaData.hpp`, `src/FloodaData.cpp` | Supplies curated Before/During/After safety tips, 15 checklist tasks, 10 Indian helplines, and 10 quiz questions. |
| **Win32 Mobile GUI** | `include/Win32App.hpp`, `src/Win32App.cpp`, `src/win_main.cpp` | Implements the 400 × 800 blue-and-white mobile UI using Win32 API, double-buffered GDI+ rounded cards, custom navigation, scrolling, and native search input. |
| **Terminal UI & Validation** | `include/TerminalUI.hpp`, `src/TerminalUI.cpp` | Provides shared text utilities (`toLower`) and console fallback helpers. |
| **Persistence Engine** | `include/Storage.hpp`, `src/Storage.cpp` | Automatically creates `data/` and saves/loads checklist progress (`checklist_progress.txt`) and quiz scores (`quiz_history.txt`) using `std::filesystem` and `std::fstream`. |
| **Application Features** | `include/Features.hpp`, `src/Features.cpp` | Implements the dashboard, guidance viewer, keyword search, interactive checklist, readiness analytics, helpline directory, quiz engine, and project info screen. |
| **Entry Point** | `src/main.cpp` | Initializes console, loads saved state, runs the main menu loop, and saves state on exit. |
| **Automated Test Suite** | `tests/test_flooda.cpp` | Verifies dataset integrity, phase coverage, search accuracy, readiness math, and file persistence. |

---

## 4. Key Algorithms

### A. Case-Insensitive Keyword Search (`searchSafetyTips`)
1. Convert the user's query string `q` to lowercase (`toLower`).
2. If `q` is empty, return an empty result list.
3. For each `SafetyTip` in `safetyTips`:
   - Convert `phase`, `category`, `title`, `guidance`, and `practicalExample` to lowercase.
   - Check if `q` is a substring of any field using `std::string::find`.
   - If matched, append a pointer to the `SafetyTip` into `results`.
4. Return `results` (Time Complexity: $O(N \cdot M)$ where $N$ is the number of tips and $M$ is average text length).

### B. Readiness Percentage & Category Analytics (`calculateReadinessPercentage`, `showPreparationProgress`)
1. Count `completed` items in `checklist` (`done`).
2. Compute overall readiness: $\text{pct} = \frac{\text{done}}{\text{total}} \times 100.0$ (guarded against division by zero).
3. Group checklist items into a `std::map<std::string, CatStats>` keyed by `category` to compute per-category completion percentages and filter incomplete `"HIGH"` priority tasks.

### C. Checklist & Quiz Persistence (`saveChecklistProgress`, `loadChecklistProgress`)
1. Ensure parent directory `data/` exists via `std::filesystem::create_directories`.
2. Serialize each checklist item as `id=1` or `id=0` in `data/checklist_progress.txt`.
3. On startup, parse key-value pairs into an `std::unordered_map<int, bool>` (skipping comments/malformed lines) and restore `completed` flags in $O(N)$ time.
4. Clamp loaded quiz scores to `[0, quizTotal]` to guard against corrupted files.

### D. Strict Input Validation (`readIntInRange`, `readChoiceChar`)
1. Read a full line with `std::getline` and trim leading/trailing whitespace.
2. Reject empty lines, non-numeric characters, trailing junk (checked via `std::istringstream` extra-char extraction), and out-of-range values.
3. Loop until valid input is provided or `std::cin.eof()` is reached.

---

## 5. Features

- **Colourful Dashboard**: UTF-8 box headers, ANSI colour palette, readiness badge, and block progress bar (`█`/`░`).
- **Before, During & After-Flood Safety Guidance**: 15 protocols with practical examples.
- **Searchable Safety Information**: Instant keyword lookup across all guides.
- **Interactive Emergency Preparation Checklist**: Toggle single items, mark all, or reset with confirmation.
- **Automatic Save & Load**: Zero-effort persistence across sessions.
- **Indian Emergency Contact Numbers**: `112`, `1078`, `1070`, `1077`, `108`, `101`, `100`, `1091`, `1098`, `1916`.
- **Flood Safety Quiz**: 10 questions with explanations, grading, and high-score tracking.

---

## 6. Project Structure

```text
Flooda/
├── .vscode/
│   ├── c_cpp_properties.json
│   ├── launch.json
│   └── tasks.json
├── bin/
│   ├── Flooda.exe
│   └── test_flooda.exe
├── data/
│   ├── checklist_progress.txt   (auto-generated at runtime)
│   └── quiz_history.txt         (auto-generated at runtime)
├── include/
│   ├── Features.hpp
│   ├── FloodaData.hpp
│   ├── FloodaTypes.hpp
│   ├── Storage.hpp
│   └── TerminalUI.hpp
├── src/
│   ├── Features.cpp
│   ├── FloodaData.cpp
│   ├── Storage.cpp
│   ├── TerminalUI.cpp
│   └── main.cpp
├── tests/
│   └── test_flooda.cpp
├── build.bat
├── run.bat
└── README.md
```

---

## 7. Build, Run & Test Commands

### One-Click Batch Files (Windows)
- **Build only:** `build.bat`
- **Build & Launch:** `run.bat`

### Manual G++ Compilation
```bash
g++ -std=c++17 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0601 -Wall -Wextra -Wpedantic -O2 -Iinclude src/win_main.cpp src/Win32App.cpp src/FloodaData.cpp src/TerminalUI.cpp src/Storage.cpp src/Features.cpp -lgdi32 -lgdiplus -lcomctl32 -mwindows -o bin/Flooda.exe
.\bin\Flooda.exe
```

### Automated Unit & Persistence Tests
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude tests/test_flooda.cpp src/FloodaData.cpp src/TerminalUI.cpp src/Storage.cpp src/Features.cpp -o bin/test_flooda.exe
.\bin\test_flooda.exe
```

### VS Code Build & Debug
1. Open the `Flooda` folder in VS Code.
2. Press `Ctrl + Shift + B` to run **Build Flooda (C++17)**.
3. Press `F5` to debug with **GDB** (`C:/msys64/ucrt64/bin/gdb.exe`).

---

## 8. Viva Questions & Answers

1. **Q: Why did you choose C++17 for Flooda?**
   **A:** C++17 provides `std::filesystem` for portable directory/file management, structured bindings (`for (const auto& [cat, st] : byCategory)`), `inline constexpr` constants, and fast compiled execution with zero external dependencies.

2. **Q: How does Flooda persist user progress without a database?**
   **A:** `Storage.cpp` uses `std::ofstream` and `std::ifstream` to store simple `id=status` and `key=value` text records in `data/checklist_progress.txt` and `data/quiz_history.txt`, automatically creating the `data/` folder via `std::filesystem::create_directories`.

3. **Q: How do you prevent infinite loops or crashes on invalid user input?**
   **A:** Instead of `std::cin >> intVar` (which fails on non-numeric input and leaves bad characters in the buffer), `TerminalUI.cpp` reads entire lines with `std::getline`, trims whitespace, validates full-token integer parsing via `std::istringstream`, and checks range bounds.

4. **Q: How do ANSI colours and UTF-8 box characters work in Windows Command Prompt?**
   **A:** `ui::initConsole()` calls `SetConsoleOutputCP(CP_UTF8)` and enables `ENABLE_VIRTUAL_TERMINAL_PROCESSING` via the Windows Console API, and `run.bat` also sets `chcp 65001`.

5. **Q: What happens if a user searches with uppercase or mixed-case keywords?**
   **A:** Both the search query and all searchable fields (`phase`, `category`, `title`, `guidance`, `practicalExample`) are normalized to lowercase using `ui::toLower()` before substring matching.

6. **Q: What is the difference between `112`, `1078`, `1070`, and `1077` in India?**
   **A:** `112` is the unified National Emergency Response number (ERSS), `1078` is the NDRF disaster rescue helpline, `1070` is the State Disaster Management Authority (SDMA) control room, and `1077` is the District Emergency Operation Centre (DEOC).

7. **Q: Why is a `std::map` used in `showPreparationProgress`?**
   **A:** `std::map<std::string, CatStats>` automatically groups checklist items by category in sorted alphabetical order, making category-wise analytics deterministic and clean.

8. **Q: How is the project modularized?**
   **A:** Data types (`FloodaTypes.hpp`), domain content (`FloodaData`), UI/input (`TerminalUI`), persistence (`Storage`), feature logic (`Features`), and entry point (`main.cpp`) are separated into headers (`include/`) and sources (`src/`), plus standalone unit tests (`tests/test_flooda.cpp`).
