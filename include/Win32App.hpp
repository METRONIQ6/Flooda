#ifndef WIN32_APP_HPP
#define WIN32_APP_HPP

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <gdiplus.h>

#include "FloodaTypes.hpp"
#include <string>
#include <vector>

namespace flooda::gui {

enum class Screen {
    Welcome,
    Dashboard,
    Guidance,
    Search,
    Checklist,
    Analytics,
    Contacts,
    Quiz,
    About
};

enum class ActionType {
    None,
    Navigate,
    SetGuidanceFilter,
    ToggleChecklistItem,
    MarkAllChecklist,
    ResetChecklist,
    ClearSearch,
    SelectQuizOption,
    NextQuizQuestion,
    RestartQuiz
};

struct HitRegion {
    Gdiplus::RectF rect;
    ActionType action = ActionType::None;
    int param = 0;
    int id = 0;
};

class FloodaGuiApp {
public:
    explicit FloodaGuiApp(AppState& state);
    ~FloodaGuiApp();

    bool create(HINSTANCE hInstance, int nCmdShow);
    int runMessageLoop();

    // Exposed for automated smoke testing
    HWND hwnd() const { return hwnd_; }
    Screen currentScreen() const { return screen_; }
    void navigateTo(Screen target);

private:
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    LRESULT handleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);

    void onPaint();
    void onMouseMove(int x, int y);
    void onLButtonDown(int x, int y);
    void onMouseWheel(int delta);
    void onKeyDown(WPARAM vk);
    void onSearchTextChanged();

    void updateSearchControlVisibility();
    void clampScroll();
    void executeAction(ActionType action, int param);

    // Drawing helpers
    void drawTopBar(Gdiplus::Graphics& g, const std::wstring& title, bool showBack);
    void drawBottomNav(Gdiplus::Graphics& g);
    void drawWelcomeScreen(Gdiplus::Graphics& g);
    void drawDashboardScreen(Gdiplus::Graphics& g);
    void drawGuidanceScreen(Gdiplus::Graphics& g);
    void drawSearchScreen(Gdiplus::Graphics& g);
    void drawChecklistScreen(Gdiplus::Graphics& g);
    void drawAnalyticsScreen(Gdiplus::Graphics& g);
    void drawContactsScreen(Gdiplus::Graphics& g);
    void drawQuizScreen(Gdiplus::Graphics& g);
    void drawAboutScreen(Gdiplus::Graphics& g);

    // Geometry & primitives
    void addHitRegion(const Gdiplus::RectF& rect, ActionType action, int param = 0);
    float measureTextHeight(Gdiplus::Graphics& g, const std::wstring& text,
                            const Gdiplus::Font& font, float maxWidth);
    void drawRoundedCard(Gdiplus::Graphics& g, const Gdiplus::RectF& rect, float radius,
                         const Gdiplus::Color& fill, const Gdiplus::Color& border,
                         bool shadow = true);
    void drawProgressBar(Gdiplus::Graphics& g, const Gdiplus::RectF& rect, double pct,
                         const Gdiplus::Color& fillColor);

    AppState& state_;
    HWND hwnd_ = nullptr;
    HWND searchEdit_ = nullptr;
    HFONT searchFont_ = nullptr;
    HBRUSH searchBgBrush_ = nullptr;
    ULONG_PTR gdiplusToken_ = 0;

    static constexpr int kClientWidth  = 400;
    static constexpr int kClientHeight = 800;
    static constexpr int kTopBarHeight = 64;
    static constexpr int kBottomNavHeight = 64;

    Screen screen_ = Screen::Welcome;
    int guidanceFilter_ = 0; // 0=All, 1=Before, 2=During, 3=After
    std::string searchQuery_;

    // Quiz state
    int quizIndex_ = 0;
    int quizSelectedOption_ = -1; // -1 = not answered yet
    int quizCurrentScore_ = 0;
    bool quizFinished_ = false;

    // Scroll & interaction state
    int scrollY_ = 0;
    int maxScrollY_ = 0;
    int hoveredRegionId_ = -1;
    std::vector<HitRegion> hitRegions_;
};

} // namespace flooda::gui

#endif // WIN32_APP_HPP
