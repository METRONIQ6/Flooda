#include "Features.hpp"
#include "FloodaData.hpp"
#include "Storage.hpp"
#include "TerminalUI.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include <vector>

namespace flooda::features {

int countCompleted(const std::vector<ChecklistItem>& items) {
    int count = 0;
    for (const auto& item : items) {
        if (item.completed) {
            ++count;
        }
    }
    return count;
}

double calculateReadinessPercentage(const std::vector<ChecklistItem>& items) {
    if (items.empty()) {
        return 0.0;
    }
    return (static_cast<double>(countCompleted(items)) * 100.0) /
           static_cast<double>(items.size());
}

std::vector<const SafetyTip*> searchSafetyTips(const std::vector<SafetyTip>& tips,
                                               const std::string& query) {
    std::vector<const SafetyTip*> results;
    std::string q = ui::toLower(query);
    if (q.empty()) {
        return results;
    }

    for (const auto& tip : tips) {
        std::string phaseStr = ui::toLower(data::phaseToString(tip.phase));
        std::string catStr   = ui::toLower(tip.category);
        std::string titleStr = ui::toLower(tip.title);
        std::string guideStr = ui::toLower(tip.guidance);
        std::string exStr    = ui::toLower(tip.practicalExample);

        if (phaseStr.find(q) != std::string::npos ||
            catStr.find(q) != std::string::npos ||
            titleStr.find(q) != std::string::npos ||
            guideStr.find(q) != std::string::npos ||
            exStr.find(q) != std::string::npos) {
            results.push_back(&tip);
        }
    }
    return results;
}

static std::pair<std::string, const char*> getReadinessBadge(double pct) {
    if (pct >= 85.0) return { "EXCELLENT (FLOOD READY)", ui::GREEN };
    if (pct >= 55.0) return { "MODERATE (IN PROGRESS)",  ui::YELLOW };
    if (pct > 0.0)   return { "LOW (NEEDS ATTENTION)",   ui::RED };
    return { "NOT STARTED", ui::RED };
}

void showDashboard(const AppState& state) {
    ui::clearScreen();
    ui::printHeaderBox("FLOODA - FLOOD PREPAREDNESS & DISASTER MANAGEMENT SYSTEM",
                       "BALAGOWTHAM G | Reg: 2526J0818 | IT - II A");

    int done = countCompleted(state.checklist);
    int total = static_cast<int>(state.checklist.size());
    double pct = calculateReadinessPercentage(state.checklist);
    auto [badgeText, badgeColor] = getReadinessBadge(pct);

    std::cout << "\n";
    std::cout << ui::BOLD << ui::WHITE << "  PREPAREDNESS STATUS: " << ui::RESET;
    ui::printProgressBar(pct, 30);
    std::cout << "  (" << done << "/" << total << " tasks)\n";
    std::cout << ui::BOLD << ui::WHITE << "  READINESS LEVEL    : " << ui::RESET
              << badgeColor << ui::BOLD << badgeText << ui::RESET << "\n";

    std::cout << ui::BOLD << ui::WHITE << "  QUIZ RECORD        : " << ui::RESET;
    if (state.lastQuizScore >= 0 && state.quizTotal > 0) {
        std::cout << ui::GREEN << "Last: " << state.lastQuizScore << "/" << state.quizTotal
                  << ui::CYAN << "  |  Best: " << state.bestQuizScore << "/" << state.quizTotal
                  << ui::RESET << "\n";
    } else {
        std::cout << ui::YELLOW << "Not attempted yet (Take Option 6!)" << ui::RESET << "\n";
    }

    ui::printDivider('-', 76, ui::CYAN);
    std::cout << ui::BOLD << ui::CYAN << "  MAIN MENU" << ui::RESET << "\n\n";

    std::cout << "   " << ui::YELLOW << "[1]" << ui::RESET << " Before, During & After-Flood Safety Guidance\n";
    std::cout << "   " << ui::YELLOW << "[2]" << ui::RESET << " Search Safety Information & Practical Examples\n";
    std::cout << "   " << ui::YELLOW << "[3]" << ui::RESET << " Interactive Emergency Preparation Checklist "
              << ui::DIM << "(Auto-Saved)" << ui::RESET << "\n";
    std::cout << "   " << ui::YELLOW << "[4]" << ui::RESET << " Preparation Analytics & Progress Breakdown\n";
    std::cout << "   " << ui::YELLOW << "[5]" << ui::RESET << " Indian Emergency Contact Numbers\n";
    std::cout << "   " << ui::YELLOW << "[6]" << ui::RESET << " Flood Safety Quiz "
              << ui::DIM << "(10 Questions)" << ui::RESET << "\n";
    std::cout << "   " << ui::YELLOW << "[7]" << ui::RESET << " About Project & Student Details\n";
    std::cout << "   " << ui::RED    << "[0]" << ui::RESET << " Exit Flooda\n\n";
    ui::printDivider('-', 76, ui::CYAN);
}

static void displaySafetyTipCard(const SafetyTip& tip) {
    const char* phaseColor = ui::CYAN;
    if (tip.phase == FloodPhase::Before) phaseColor = ui::GREEN;
    else if (tip.phase == FloodPhase::During) phaseColor = ui::RED;
    else if (tip.phase == FloodPhase::After) phaseColor = ui::YELLOW;

    std::cout << phaseColor << ui::BOLD << "  [" << tip.id << "] " << tip.title << ui::RESET
              << ui::DIM << "  (" << tip.category << " | " << data::phaseToString(tip.phase) << ")"
              << ui::RESET << "\n";
    std::cout << ui::WHITE << "  Guidance:\n" << ui::RESET;
    ui::printWrapped(tip.guidance, "    ", 74);
    std::cout << ui::CYAN << "  Practical Example:\n" << ui::RESET;
    ui::printWrapped(tip.practicalExample, "    ", 74);
    ui::printDivider('.', 76, ui::DIM);
}

void runSafetyGuidanceMenu(const AppState& state) {
    while (true) {
        ui::clearScreen();
        ui::printHeaderBox("FLOOD SAFETY GUIDANCE",
                           "Actionable Protocols: Before, During & After a Flood");
        std::cout << "\n";
        std::cout << "   " << ui::GREEN  << "[1]" << ui::RESET << " BEFORE FLOOD (Preparedness & Planning)\n";
        std::cout << "   " << ui::RED    << "[2]" << ui::RESET << " DURING FLOOD (Response & Survival)\n";
        std::cout << "   " << ui::YELLOW << "[3]" << ui::RESET << " AFTER FLOOD  (Recovery & Hygiene)\n";
        std::cout << "   " << ui::CYAN   << "[4]" << ui::RESET << " View All Phases\n";
        std::cout << "   " << ui::WHITE  << "[0]" << ui::RESET << " Back to Dashboard\n\n";

        int choice = ui::readIntInRange("  Select phase (0-4): ", 0, 4);
        if (choice == 0) {
            return;
        }

        ui::clearScreen();
        std::string title = "ALL FLOOD SAFETY PHASES";
        if (choice == 1) title = "BEFORE FLOOD - PREPAREDNESS";
        else if (choice == 2) title = "DURING FLOOD - RESPONSE & SURVIVAL";
        else if (choice == 3) title = "AFTER FLOOD - RECOVERY & HYGIENE";

        ui::printHeaderBox(title);
        std::cout << "\n";

        for (const auto& tip : state.safetyTips) {
            if (choice == 4 ||
                (choice == 1 && tip.phase == FloodPhase::Before) ||
                (choice == 2 && tip.phase == FloodPhase::During) ||
                (choice == 3 && tip.phase == FloodPhase::After)) {
                displaySafetyTipCard(tip);
            }
        }
        ui::pressEnterToContinue();
    }
}

void runSearchSafetyInfo(const AppState& state) {
    while (true) {
        ui::clearScreen();
        ui::printHeaderBox("SEARCH SAFETY INFORMATION",
                           "Keywords: kit, electricity, water, documents, ndrf, snake, roof, etc.");
        std::cout << "\n";
        std::string query = ui::readLineTrimmed("  Enter search keyword (or 'back' to return): ");

        if (std::cin.eof() || ui::toLower(query) == "back" || ui::toLower(query) == "0") {
            return;
        }
        if (query.empty()) {
            std::cout << ui::RED << "  [!] Please enter a non-empty keyword.\n" << ui::RESET;
            ui::pressEnterToContinue();
            continue;
        }

        auto matches = searchSafetyTips(state.safetyTips, query);
        std::cout << "\n";
        if (matches.empty()) {
            std::cout << ui::YELLOW << "  No safety tips matched \"" << query << "\"."
                      << " Try: water, power, evacuation, documents, or boil." << ui::RESET << "\n";
        } else {
            std::cout << ui::GREEN << ui::BOLD << "  Found " << matches.size()
                      << " matching safety guide(s) for \"" << query << "\":" << ui::RESET << "\n\n";
            for (const auto* tip : matches) {
                displaySafetyTipCard(*tip);
            }
        }

        char again = ui::readChoiceChar("  Search another keyword? (y/n): ", "yn");
        if (again == 'n') {
            return;
        }
    }
}

void runInteractiveChecklist(AppState& state) {
    while (true) {
        ui::clearScreen();
        ui::printHeaderBox("INTERACTIVE EMERGENCY PREPARATION CHECKLIST",
                           "Progress is automatically saved to data/checklist_progress.txt");

        double pct = calculateReadinessPercentage(state.checklist);
        int done = countCompleted(state.checklist);
        int total = static_cast<int>(state.checklist.size());

        std::cout << "\n  Progress: ";
        ui::printProgressBar(pct, 32);
        std::cout << "  (" << done << "/" << total << " completed)\n\n";
        ui::printDivider('-', 76, ui::CYAN);

        for (const auto& item : state.checklist) {
            const char* statusColor = item.completed ? ui::GREEN : ui::YELLOW;
            const char* box = item.completed ? "[X]" : "[ ]";
            const char* prioColor = (item.priority == "HIGH") ? ui::RED : ui::CYAN;

            std::cout << "  " << std::setw(2) << item.id << ". "
                      << statusColor << ui::BOLD << box << ui::RESET << " "
                      << prioColor << "[" << std::setw(6) << std::left << item.priority << "]" << ui::RESET << " "
                      << ui::DIM << "(" << std::setw(15) << std::left << item.category << ")" << ui::RESET << " "
                      << (item.completed ? ui::DIM : ui::WHITE) << item.task << ui::RESET << "\n";
        }

        std::cout << std::right; // Reset alignment
        ui::printDivider('-', 76, ui::CYAN);
        std::cout << "  " << ui::YELLOW << "[1-" << total << "]" << ui::RESET << " Toggle item   "
                  << ui::GREEN << "[16]" << ui::RESET << " Mark All Done   "
                  << ui::RED << "[17]" << ui::RESET << " Reset All   "
                  << ui::WHITE << "[0]" << ui::RESET << " Back\n\n";

        int choice = ui::readIntInRange("  Enter choice (0-17): ", 0, 17);
        if (choice == 0) {
            return;
        } else if (choice >= 1 && choice <= total) {
            for (auto& item : state.checklist) {
                if (item.id == choice) {
                    item.completed = !item.completed;
                    break;
                }
            }
            storage::saveChecklistProgress(state);
        } else if (choice == 16) {
            for (auto& item : state.checklist) {
                item.completed = true;
            }
            storage::saveChecklistProgress(state);
        } else if (choice == 17) {
            char confirm = ui::readChoiceChar("  Reset all checklist items to incomplete? (y/n): ", "yn");
            if (confirm == 'y') {
                for (auto& item : state.checklist) {
                    item.completed = false;
                }
                storage::saveChecklistProgress(state);
            }
        }
    }
}

void showPreparationProgress(const AppState& state) {
    ui::clearScreen();
    ui::printHeaderBox("PREPARATION ANALYTICS & READINESS REPORT",
                       "Category-wise Breakdown & Priority Recommendations");

    double overallPct = calculateReadinessPercentage(state.checklist);
    int done = countCompleted(state.checklist);
    int total = static_cast<int>(state.checklist.size());
    auto [badgeText, badgeColor] = getReadinessBadge(overallPct);

    std::cout << "\n  Overall Readiness : ";
    ui::printProgressBar(overallPct, 32);
    std::cout << "  (" << done << "/" << total << ")\n";
    std::cout << "  Status Assessment : " << badgeColor << ui::BOLD << badgeText << ui::RESET << "\n\n";
    ui::printDivider('-', 76, ui::CYAN);

    struct CatStats { int done = 0; int total = 0; };
    std::map<std::string, CatStats> byCategory;
    for (const auto& item : state.checklist) {
        byCategory[item.category].total++;
        if (item.completed) byCategory[item.category].done++;
    }

    std::cout << ui::BOLD << ui::CYAN << "  CATEGORY BREAKDOWN:\n\n" << ui::RESET;
    for (const auto& [cat, st] : byCategory) {
        double catPct = (st.total > 0) ? (static_cast<double>(st.done) * 100.0 / st.total) : 0.0;
        std::cout << "  " << std::setw(18) << std::left << cat << std::right << " ";
        ui::printProgressBar(catPct, 24);
        std::cout << "  (" << st.done << "/" << st.total << ")\n";
    }

    std::cout << "\n";
    ui::printDivider('-', 76, ui::CYAN);
    std::cout << ui::BOLD << ui::RED << "  PENDING HIGH-PRIORITY ACTIONS:\n\n" << ui::RESET;
    int pendingHigh = 0;
    for (const auto& item : state.checklist) {
        if (!item.completed && item.priority == "HIGH") {
            std::cout << "   - [" << item.id << "] " << item.task << "\n";
            ++pendingHigh;
        }
    }
    if (pendingHigh == 0) {
        std::cout << ui::GREEN << "   All HIGH-priority flood preparation tasks are completed!\n" << ui::RESET;
    }

    ui::pressEnterToContinue();
}

void showIndianEmergencyContacts(const AppState& state) {
    ui::clearScreen();
    ui::printHeaderBox("INDIAN EMERGENCY CONTACT NUMBERS",
                       "Verified Helplines for Flood & Disaster Response");
    std::cout << "\n";
    std::cout << ui::BOLD << ui::CYAN
              << "  " << std::setw(36) << std::left << "SERVICE"
              << std::setw(9)  << std::left << "NUMBER"
              << std::setw(12) << std::left << "COVERAGE"
              << "USE CASE" << ui::RESET << "\n";
    ui::printDivider('-', 76, ui::CYAN);

    for (const auto& c : state.contacts) {
        std::cout << "  " << ui::WHITE << ui::BOLD << std::setw(36) << std::left << c.service << ui::RESET
                  << ui::RED << ui::BOLD << std::setw(9) << std::left << c.number << ui::RESET
                  << ui::YELLOW << std::setw(12) << std::left << c.scope << ui::RESET << "\n";
        std::cout << ui::DIM << "    -> " << c.whenToCall << ui::RESET << "\n";
    }
    std::cout << std::right;

    std::cout << "\n";
    ui::printDivider('-', 76, ui::CYAN);
    std::cout << ui::GREEN << ui::BOLD << "  CALLING TIPS:\n" << ui::RESET;
    std::cout << "   * 112 works even without a SIM balance or when mobile signal is weak.\n";
    std::cout << "   * Share your exact landmark, GPS coordinates, and number of stranded people.\n";
    std::cout << "   * Keep SMS alerts enabled for NDMA SACHET and IMD weather warnings.\n";

    ui::pressEnterToContinue();
}

void runFloodSafetyQuiz(AppState& state) {
    ui::clearScreen();
    ui::printHeaderBox("FLOOD SAFETY AWARENESS QUIZ",
                       "10 Questions | Test Your Disaster Readiness");
    std::cout << "\n";

    if (state.quizQuestions.empty()) {
        std::cout << ui::RED << "  No quiz questions available.\n" << ui::RESET;
        ui::pressEnterToContinue();
        return;
    }

    int score = 0;
    const int total = static_cast<int>(state.quizQuestions.size());

    for (int i = 0; i < total; ++i) {
        const auto& q = state.quizQuestions[static_cast<size_t>(i)];
        std::cout << ui::CYAN << ui::BOLD << "  Question " << (i + 1) << " of " << total << ":\n" << ui::RESET;
        ui::printWrapped(q.question, "  ", 74);
        std::cout << "\n";

        const char labels[4] = { 'A', 'B', 'C', 'D' };
        for (size_t opt = 0; opt < q.options.size(); ++opt) {
            std::cout << "    " << ui::YELLOW << "[" << labels[opt] << "] " << ui::RESET
                      << q.options[opt] << "\n";
        }

        char ans = ui::readChoiceChar("\n  Your answer (A/B/C/D): ", "ABCD");
        int chosenIdx = static_cast<int>(std::toupper(static_cast<unsigned char>(ans)) - 'A');

        if (chosenIdx == q.correctIndex) {
            ++score;
            std::cout << ui::GREEN << ui::BOLD << "  [CORRECT] " << ui::RESET;
        } else {
            std::cout << ui::RED << ui::BOLD << "  [INCORRECT] Correct answer: "
                      << labels[q.correctIndex] << ". " << ui::RESET;
        }
        std::cout << q.explanation << "\n";
        ui::printDivider('-', 76, ui::DIM);
    }

    double pct = (static_cast<double>(score) * 100.0) / static_cast<double>(total);
    state.lastQuizScore = score;
    state.quizTotal = total;
    if (score > state.bestQuizScore) {
        state.bestQuizScore = score;
    }
    storage::saveQuizHistory(state);

    std::cout << "\n";
    ui::printHeaderBox("QUIZ COMPLETED - SCORE SUMMARY");
    std::cout << "\n  Your Score : " << ui::BOLD << ui::WHITE << score << " / " << total << ui::RESET << "  ";
    ui::printProgressBar(pct, 26);
    std::cout << "\n  Best Score : " << ui::CYAN << ui::BOLD << state.bestQuizScore << " / " << total << ui::RESET << "\n\n";

    if (pct >= 80.0) {
        std::cout << ui::GREEN << "  Grade: A (Disaster Ready!) - Excellent flood preparedness knowledge.\n" << ui::RESET;
    } else if (pct >= 50.0) {
        std::cout << ui::YELLOW << "  Grade: B (Good) - Review the Safety Guidance section to reach 100%.\n" << ui::RESET;
    } else {
        std::cout << ui::RED << "  Grade: C (Needs Review) - Please study Before/During/After safety tips.\n" << ui::RESET;
    }

    ui::pressEnterToContinue();
}

void showAboutProject() {
    ui::clearScreen();
    ui::printHeaderBox("ABOUT FLOODA - COLLEGE PROJECT DETAILS");
    std::cout << "\n";
    std::cout << "  " << ui::CYAN << ui::BOLD << "Project Name    : " << ui::WHITE << "Flooda\n" << ui::RESET;
    std::cout << "  " << ui::CYAN << ui::BOLD << "Student Name    : " << ui::WHITE << "BALAGOWTHAM G\n" << ui::RESET;
    std::cout << "  " << ui::CYAN << ui::BOLD << "Register Number : " << ui::WHITE << "2526J0818\n" << ui::RESET;
    std::cout << "  " << ui::CYAN << ui::BOLD << "Department      : " << ui::WHITE << "IT\n" << ui::RESET;
    std::cout << "  " << ui::CYAN << ui::BOLD << "Class           : " << ui::WHITE << "II A\n" << ui::RESET;
    std::cout << "  " << ui::CYAN << ui::BOLD << "Domain          : " << ui::WHITE << "Disaster Management\n" << ui::RESET;
    std::cout << "  " << ui::CYAN << ui::BOLD << "Topic           : " << ui::WHITE << "Flood Preparation\n" << ui::RESET;
    std::cout << "  " << ui::CYAN << ui::BOLD << "Technology      : " << ui::WHITE << "C++17 (Standard Library), GCC/G++, MSYS2 UCRT64, VS Code\n" << ui::RESET;
    std::cout << "\n";
    ui::printDivider('-', 76, ui::CYAN);
    std::cout << ui::DIM << "  Flooda helps individuals and families prepare before floods, survive safely\n"
              << "  during floods, recover after floods, track readiness, and access Indian\n"
              << "  emergency helplines offline from any terminal.\n" << ui::RESET;

    ui::pressEnterToContinue();
}

} // namespace flooda::features
