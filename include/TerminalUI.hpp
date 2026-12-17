#ifndef TERMINAL_UI_HPP
#define TERMINAL_UI_HPP

#include <string>

namespace flooda::ui {

// ANSI color codes
inline constexpr const char* RESET   = "\033[0m";
inline constexpr const char* BOLD    = "\033[1m";
inline constexpr const char* DIM     = "\033[2m";

inline constexpr const char* RED     = "\033[91m";
inline constexpr const char* GREEN   = "\033[92m";
inline constexpr const char* YELLOW  = "\033[93m";
inline constexpr const char* BLUE    = "\033[94m";
inline constexpr const char* MAGENTA = "\033[95m";
inline constexpr const char* CYAN    = "\033[96m";
inline constexpr const char* WHITE   = "\033[97m";

inline constexpr const char* BG_BLUE = "\033[44m";
inline constexpr const char* BG_CYAN = "\033[46m";

void initConsole();
void clearScreen();
void printDivider(char ch = '-', int width = 76, const char* color = CYAN);
void printHeaderBox(const std::string& title, const std::string& subtitle = "");
void printProgressBar(double percentage, int width = 32);

int readIntInRange(const std::string& prompt, int minVal, int maxVal);
std::string readLineTrimmed(const std::string& prompt);
char readChoiceChar(const std::string& prompt, const std::string& validChars);
void pressEnterToContinue();

std::string toLower(const std::string& text);
void printWrapped(const std::string& text, const std::string& prefix = "  ", int maxWidth = 74);

} // namespace flooda::ui

#endif // TERMINAL_UI_HPP
