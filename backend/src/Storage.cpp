#include "Storage.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <unordered_map>

namespace flooda::storage {

namespace fs = std::filesystem;

static void ensureParentDir(const std::string& filePath) {
    fs::path p(filePath);
    if (p.has_parent_path()) {
        std::error_code ec;
        fs::create_directories(p.parent_path(), ec);
    }
}

bool saveChecklistProgress(const AppState& state) {
    ensureParentDir(state.dataFilePath);
    std::ofstream out(state.dataFilePath, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    out << "# Flooda Checklist Progress\n";
    for (const auto& item : state.checklist) {
        out << item.id << "=" << (item.completed ? 1 : 0) << "\n";
    }
    return out.good();
}

bool loadChecklistProgress(AppState& state) {
    std::ifstream in(state.dataFilePath);
    if (!in.is_open()) {
        return false;
    }

    std::unordered_map<int, bool> statusById;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }
        size_t eqPos = line.find('=');
        if (eqPos == std::string::npos) {
            continue;
        }
        try {
            int id = std::stoi(line.substr(0, eqPos));
            int val = std::stoi(line.substr(eqPos + 1));
            statusById[id] = (val != 0);
        } catch (...) {
            // Skip malformed lines safely
        }
    }

    for (auto& item : state.checklist) {
        auto it = statusById.find(item.id);
        if (it != statusById.end()) {
            item.completed = it->second;
        }
    }
    return true;
}

bool saveQuizHistory(const AppState& state) {
    ensureParentDir(state.quizFilePath);
    std::ofstream out(state.quizFilePath, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    out << "last=" << state.lastQuizScore << "\n";
    out << "best=" << state.bestQuizScore << "\n";
    out << "total=" << state.quizTotal << "\n";
    return out.good();
}

bool loadQuizHistory(AppState& state) {
    std::ifstream in(state.quizFilePath);
    if (!in.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(in, line)) {
        size_t eqPos = line.find('=');
        if (eqPos == std::string::npos) {
            continue;
        }
        std::string key = line.substr(0, eqPos);
        try {
            int val = std::stoi(line.substr(eqPos + 1));
            if (key == "last") state.lastQuizScore = val;
            else if (key == "best") state.bestQuizScore = val;
            else if (key == "total") state.quizTotal = val;
        } catch (...) {
            // Ignore malformed lines
        }
    }

    if (state.quizTotal > 0) {
        if (state.lastQuizScore > state.quizTotal) state.lastQuizScore = state.quizTotal;
        if (state.bestQuizScore > state.quizTotal) state.bestQuizScore = state.quizTotal;
    }
    if (state.lastQuizScore < -1) state.lastQuizScore = -1;
    if (state.bestQuizScore < -1) state.bestQuizScore = -1;
    if (state.bestQuizScore < state.lastQuizScore) {
        state.bestQuizScore = state.lastQuizScore;
    }
    return true;
}

bool saveFamilyPlan(const AppState& state) {
    ensureParentDir(state.familyPlanFilePath);
    std::ofstream out(state.familyPlanFilePath, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }
    out << "contact=" << state.familyPlan.emergencyContact << "\n";
    out << "meeting=" << state.familyPlan.meetingPoint << "\n";
    out << "dest=" << state.familyPlan.evacuationDest << "\n";
    out << "medical=" << state.familyPlan.medicalNote << "\n";
    return out.good();
}

bool loadFamilyPlan(AppState& state) {
    std::ifstream in(state.familyPlanFilePath);
    if (!in.is_open()) {
        return false;
    }
    std::string line;
    while (std::getline(in, line)) {
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string k = line.substr(0, eq);
        std::string v = line.substr(eq + 1);
        if (k == "contact") state.familyPlan.emergencyContact = v;
        else if (k == "meeting") state.familyPlan.meetingPoint = v;
        else if (k == "dest") state.familyPlan.evacuationDest = v;
        else if (k == "medical") state.familyPlan.medicalNote = v;
    }
    return true;
}

} // namespace flooda::storage
