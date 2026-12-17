#include "TerminalUI.hpp"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace flooda::ui {

void initConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD mode = 0;
        if (GetConsoleMode(hOut, &mode)) {
            SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
    }
#endif
}

void clearScreen() {
    // Use ANSI clear + cursor home so it works across Windows Terminal, VS Code, and Linux/macOS.
    std::cout << "\033[2J\033[H";
}

void printDivider(char ch, int width, const char* color) {
    if (ch == '-') {
        std::cout << color;
        for (int i = 0; i < width; ++i) std::cout << "─";
        std::cout << RESET << "\n";
        return;
    }
    std::cout << color << std::string(static_cast<size_t>(width), ch) << RESET << "\n";
}

void printHeaderBox(const std::string& title, const std::string& subtitle) {
    const int innerWidth = 74;
    std::cout << CYAN << BOLD << "╔";
    for (int i = 0; i < innerWidth; ++i) std::cout << "═";
    std::cout << "╗" << RESET << "\n";

    auto printCentered = [&](const std::string& text, const char* textColor) {
        std::string clipped = text.substr(0, static_cast<size_t>(innerWidth - 2));
        int totalPad = innerWidth - static_cast<int>(clipped.size());
        int leftPad = totalPad / 2;
        int rightPad = totalPad - leftPad;
        std::cout << CYAN << BOLD << "║" << RESET
                  << std::string(static_cast<size_t>(leftPad), ' ')
                  << textColor << BOLD << clipped << RESET
                  << std::string(static_cast<size_t>(rightPad), ' ')
                  << CYAN << BOLD << "║" << RESET << "\n";
    };

    printCentered(title, WHITE);
    if (!subtitle.empty()) {
        printCentered(subtitle, YELLOW);
    }

    std::cout << CYAN << BOLD << "╚";
    for (int i = 0; i < innerWidth; ++i) std::cout << "═";
    std::cout << "╝" << RESET << "\n";
}

void printProgressBar(double percentage, int width) {
    if (percentage < 0.0) percentage = 0.0;
    if (percentage > 100.0) percentage = 100.0;

    int filled = static_cast<int>((percentage / 100.0) * width + 0.5);
    if (filled > width) filled = width;
    int empty = width - filled;

    const char* barColor = RED;
    if (percentage >= 80.0) {
        barColor = GREEN;
    } else if (percentage >= 45.0) {
        barColor = YELLOW;
    }

    std::cout << WHITE << "[" << barColor;
    for (int i = 0; i < filled; ++i) std::cout << "█";
    std::cout << DIM << WHITE;
    for (int i = 0; i < empty; ++i) std::cout << "░";
    std::cout << RESET << WHITE << "] " << barColor << BOLD
              << std::fixed << std::setprecision(1) << percentage << "%" << RESET;
}

std::string toLower(const std::string& text) {
    std::string out = text;
    std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return out;
}

std::string readLineTrimmed(const std::string& prompt) {
    std::cout << CYAN << BOLD << prompt << RESET;
    std::string line;
    if (!std::getline(std::cin, line)) {
        return "";
    }
    size_t first = line.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    size_t last = line.find_last_not_of(" \t\r\n");
    return line.substr(first, last - first + 1);
}

int readIntInRange(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::string input = readLineTrimmed(prompt);
        if (std::cin.eof()) {
            return minVal;
        }
        if (input.empty()) {
            std::cout << RED << "  [!] Input cannot be empty. Enter a number between "
                      << minVal << " and " << maxVal << "." << RESET << "\n";
            continue;
        }
        std::istringstream iss(input);
        int value = 0;
        char extra = '\0';
        if (!(iss >> value) || (iss >> extra)) {
            std::cout << RED << "  [!] Invalid number. Please enter digits only ("
                      << minVal << "-" << maxVal << ")." << RESET << "\n";
            continue;
        }
        if (value < minVal || value > maxVal) {
            std::cout << RED << "  [!] Choice out of range. Enter a number between "
                      << minVal << " and " << maxVal << "." << RESET << "\n";
            continue;
        }
        return value;
    }
}

char readChoiceChar(const std::string& prompt, const std::string& validChars) {
    std::string validLower = toLower(validChars);
    while (true) {
        std::string input = toLower(readLineTrimmed(prompt));
        if (std::cin.eof()) {
            return validLower.empty() ? '\0' : validLower.front();
        }
        if (input.size() == 1 && validLower.find(input[0]) != std::string::npos) {
            return input[0];
        }
        std::cout << RED << "  [!] Invalid option. Please enter one of ["
                  << validChars << "]." << RESET << "\n";
    }
}

void pressEnterToContinue() {
    std::cout << "\n" << DIM << WHITE << "Press ENTER to continue..." << RESET;
    std::string dummy;
    std::getline(std::cin, dummy);
}

void printWrapped(const std::string& text, const std::string& prefix, int maxWidth) {
    std::istringstream words(text);
    std::string word;
    std::string line;
    const int contentWidth = std::max(20, maxWidth - static_cast<int>(prefix.size()));

    while (words >> word) {
        if (line.empty()) {
            line = word;
        } else if (static_cast<int>(line.size() + 1 + word.size()) <= contentWidth) {
            line += " " + word;
        } else {
            std::cout << prefix << line << "\n";
            line = word;
        }
    }
    if (!line.empty()) {
        std::cout << prefix << line << "\n";
    }
}

} // namespace flooda::ui
