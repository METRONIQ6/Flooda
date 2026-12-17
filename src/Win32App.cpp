#include "Win32App.hpp"
#include "Features.hpp"
#include "FloodaData.hpp"
#include "Storage.hpp"

#include <commctrl.h>

#include <algorithm>
#include <iomanip>
#include <map>
#include <sstream>

namespace flooda::gui {

using namespace Gdiplus;

namespace {

constexpr UINT IDC_SEARCH_EDIT = 1001;

// Modern Blue & White Palette
const Color kDeepBlue    (255, 13, 71, 161);
const Color kPrimaryBlue (255, 25, 118, 210);
const Color kBrightBlue  (255, 33, 150, 243);
const Color kSoftBlue    (255, 227, 242, 253);
const Color kCanvasBg    (255, 244, 248, 255);
const Color kWhite       (255, 255, 255, 255);
const Color kCardBorder  (255, 214, 228, 245);
const Color kShadow      (22, 13, 71, 161);

const Color kTextDark    (255, 15, 23, 42);
const Color kTextMuted   (255, 90, 108, 130);
const Color kGreen       (255, 22, 163, 74);
const Color kSoftGreen   (255, 220, 252, 231);
const Color kRed         (255, 220, 38, 38);
const Color kSoftRed     (255, 254, 226, 226);
const Color kAmber       (255, 217, 119, 6);
const Color kSoftAmber   (255, 254, 243, 199);

std::wstring toWide(const std::string& utf8) {
    if (utf8.empty()) return L"";
    int needed = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(),
                                     static_cast<int>(utf8.size()), nullptr, 0);
    if (needed <= 0) return L"";
    std::wstring out(static_cast<size_t>(needed), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(),
                        static_cast<int>(utf8.size()), &out[0], needed);
    return out;
}

std::string toUtf8(const std::wstring& wide) {
    if (wide.empty()) return "";
    int needed = WideCharToMultiByte(CP_UTF8, 0, wide.c_str(),
                                     static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0) return "";
    std::string out(static_cast<size_t>(needed), '\0');
    WideCharToMultiByte(CP_UTF8, 0, wide.c_str(),
                        static_cast<int>(wide.size()), &out[0], needed, nullptr, nullptr);
    return out;
}

void addRoundedRectPath(GraphicsPath& path, const RectF& r, float radius) {
    float d = radius * 2.0f;
    if (d > r.Width) d = r.Width;
    if (d > r.Height) d = r.Height;
    path.AddArc(r.X, r.Y, d, d, 180.0f, 90.0f);
    path.AddArc(r.X + r.Width - d, r.Y, d, d, 270.0f, 90.0f);
    path.AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0.0f, 90.0f);
    path.AddArc(r.X, r.Y + r.Height - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

std::wstring formatPct(double pct) {
    std::wostringstream oss;
    oss << std::fixed << std::setprecision(1) << pct << L"%";
    return oss.str();
}

} // namespace

FloodaGuiApp::FloodaGuiApp(AppState& state) : state_(state) {
    GdiplusStartupInput gdiplusStartupInput;
    GdiplusStartup(&gdiplusToken_, &gdiplusStartupInput, nullptr);
}

FloodaGuiApp::~FloodaGuiApp() {
    if (searchFont_) {
        DeleteObject(searchFont_);
        searchFont_ = nullptr;
    }
    if (searchBgBrush_) {
        DeleteObject(searchBgBrush_);
        searchBgBrush_ = nullptr;
    }
    if (gdiplusToken_ != 0) {
        GdiplusShutdown(gdiplusToken_);
        gdiplusToken_ = 0;
    }
}

bool FloodaGuiApp::create(HINSTANCE hInstance, int nCmdShow) {
    SetProcessDPIAware();

    const wchar_t* kClassName = L"FloodaMobileWin32Class";
    WNDCLASSEXW wc = {};
    wc.cbSize        = sizeof(WNDCLASSEXW);
    wc.style         = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc   = FloodaGuiApp::WindowProc;
    wc.hInstance     = hInstance;
    wc.hCursor       = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon         = LoadIconW(nullptr, IDI_SHIELD);
    wc.hIconSm       = LoadIconW(nullptr, IDI_SHIELD);
    wc.hbrBackground = nullptr;
    wc.lpszClassName = kClassName;

    if (!RegisterClassExW(&wc)) {
        return false;
    }

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT rc = { 0, 0, kClientWidth, kClientHeight };
    AdjustWindowRectEx(&rc, style, FALSE, 0);

    int winW = rc.right - rc.left;
    int winH = rc.bottom - rc.top;
    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    int posX = std::max(0, (screenW - winW) / 2);
    int posY = std::max(0, (screenH - winH) / 2);

    hwnd_ = CreateWindowExW(
        0,
        kClassName,
        L"Flooda - Disaster Management & Flood Preparation",
        style,
        posX, posY, winW, winH,
        nullptr, nullptr, hInstance, this
    );

    if (!hwnd_) {
        return false;
    }

    // Native EDIT control used on the Search screen inside a rounded card
    searchEdit_ = CreateWindowExW(
        0, L"EDIT", L"",
        WS_CHILD | ES_AUTOHSCROLL,
        34, kTopBarHeight + 24, kClientWidth - 108, 24,
        hwnd_, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_SEARCH_EDIT)),
        hInstance, nullptr
    );
    searchFont_ = CreateFontW(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                              DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                              CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    SendMessageW(searchEdit_, WM_SETFONT, reinterpret_cast<WPARAM>(searchFont_), TRUE);
    SendMessageW(searchEdit_, EM_SETCUEBANNER, TRUE,
                 reinterpret_cast<LPARAM>(L"Search safety tips (water, power, ndrf...)"));
    searchBgBrush_ = CreateSolidBrush(RGB(255, 255, 255));

    ShowWindow(hwnd_, nCmdShow);
    UpdateWindow(hwnd_);
    return true;
}

int FloodaGuiApp::runMessageLoop() {
    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return static_cast<int>(msg.wParam);
}

LRESULT CALLBACK FloodaGuiApp::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    FloodaGuiApp* app = nullptr;
    if (uMsg == WM_NCCREATE) {
        auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        app = static_cast<FloodaGuiApp*>(cs->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(app));
        app->hwnd_ = hwnd;
    } else {
        app = reinterpret_cast<FloodaGuiApp*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    }

    if (app) {
        return app->handleMessage(uMsg, wParam, lParam);
    }
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

LRESULT FloodaGuiApp::handleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_ERASEBKGND:
            return 1; // Double-buffered painting handles background
        case WM_PAINT:
            onPaint();
            return 0;
        case WM_MOUSEMOVE:
            onMouseMove(static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam)));
            return 0;
        case WM_LBUTTONDOWN:
            onLButtonDown(static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam)));
            return 0;
        case WM_MOUSEWHEEL:
            onMouseWheel(GET_WHEEL_DELTA_WPARAM(wParam));
            return 0;
        case WM_KEYDOWN:
            onKeyDown(wParam);
            return 0;
        case WM_COMMAND:
            if (LOWORD(wParam) == IDC_SEARCH_EDIT && HIWORD(wParam) == EN_CHANGE) {
                onSearchTextChanged();
            }
            return 0;
        case WM_CTLCOLOREDIT:
            if (reinterpret_cast<HWND>(lParam) == searchEdit_) {
                HDC hdc = reinterpret_cast<HDC>(wParam);
                SetTextColor(hdc, RGB(15, 23, 42));
                SetBkColor(hdc, RGB(255, 255, 255));
                return reinterpret_cast<LRESULT>(searchBgBrush_);
            }
            break;
        case WM_DESTROY:
            storage::saveChecklistProgress(state_);
            storage::saveQuizHistory(state_);
            PostQuitMessage(0);
            return 0;
        default:
            break;
    }
    return DefWindowProcW(hwnd_, uMsg, wParam, lParam);
}

void FloodaGuiApp::navigateTo(Screen target) {
    screen_ = target;
    scrollY_ = 0;
    maxScrollY_ = 0;
    hoveredRegionId_ = -1;
    updateSearchControlVisibility();
    InvalidateRect(hwnd_, nullptr, FALSE);
}

void FloodaGuiApp::updateSearchControlVisibility() {
    if (!searchEdit_) return;
    if (screen_ == Screen::Search) {
        ShowWindow(searchEdit_, SW_SHOW);
        SetFocus(searchEdit_);
    } else {
        ShowWindow(searchEdit_, SW_HIDE);
    }
}

void FloodaGuiApp::clampScroll() {
    if (scrollY_ < 0) scrollY_ = 0;
    if (scrollY_ > maxScrollY_) scrollY_ = maxScrollY_;
}

void FloodaGuiApp::onMouseWheel(int delta) {
    if (maxScrollY_ <= 0) return;
    scrollY_ -= (delta / 120) * 42;
    clampScroll();
    InvalidateRect(hwnd_, nullptr, FALSE);
}

void FloodaGuiApp::onKeyDown(WPARAM vk) {
    if (vk == VK_DOWN) {
        scrollY_ += 40;
        clampScroll();
        InvalidateRect(hwnd_, nullptr, FALSE);
    } else if (vk == VK_UP) {
        scrollY_ -= 40;
        clampScroll();
        InvalidateRect(hwnd_, nullptr, FALSE);
    } else if (vk == VK_NEXT) {
        scrollY_ += 240;
        clampScroll();
        InvalidateRect(hwnd_, nullptr, FALSE);
    } else if (vk == VK_PRIOR) {
        scrollY_ -= 240;
        clampScroll();
        InvalidateRect(hwnd_, nullptr, FALSE);
    } else if (vk == VK_ESCAPE && screen_ != Screen::Welcome && screen_ != Screen::Dashboard) {
        navigateTo(Screen::Dashboard);
    }
}

void FloodaGuiApp::onSearchTextChanged() {
    int len = GetWindowTextLengthW(searchEdit_);
    std::wstring buf(static_cast<size_t>(len + 1), L'\0');
    GetWindowTextW(searchEdit_, &buf[0], len + 1);
    buf.resize(static_cast<size_t>(len));
    searchQuery_ = toUtf8(buf);
    scrollY_ = 0;
    InvalidateRect(hwnd_, nullptr, FALSE);
}

void FloodaGuiApp::onMouseMove(int x, int y) {
    int foundId = -1;
    for (auto it = hitRegions_.rbegin(); it != hitRegions_.rend(); ++it) {
        if (it->rect.Contains(static_cast<float>(x), static_cast<float>(y))) {
            foundId = it->id;
            break;
        }
    }
    SetCursor(LoadCursorW(nullptr, foundId != -1 ? IDC_HAND : IDC_ARROW));
    if (foundId != hoveredRegionId_) {
        hoveredRegionId_ = foundId;
        InvalidateRect(hwnd_, nullptr, FALSE);
    }
}

void FloodaGuiApp::onLButtonDown(int x, int y) {
    for (auto it = hitRegions_.rbegin(); it != hitRegions_.rend(); ++it) {
        if (it->rect.Contains(static_cast<float>(x), static_cast<float>(y))) {
            executeAction(it->action, it->param);
            return;
        }
    }
}

void FloodaGuiApp::executeAction(ActionType action, int param) {
    switch (action) {
        case ActionType::Navigate:
            navigateTo(static_cast<Screen>(param));
            break;
        case ActionType::SetGuidanceFilter:
            guidanceFilter_ = param;
            scrollY_ = 0;
            InvalidateRect(hwnd_, nullptr, FALSE);
            break;
        case ActionType::ToggleChecklistItem:
            for (auto& item : state_.checklist) {
                if (item.id == param) {
                    item.completed = !item.completed;
                    break;
                }
            }
            storage::saveChecklistProgress(state_);
            InvalidateRect(hwnd_, nullptr, FALSE);
            break;
        case ActionType::MarkAllChecklist:
            for (auto& item : state_.checklist) item.completed = true;
            storage::saveChecklistProgress(state_);
            InvalidateRect(hwnd_, nullptr, FALSE);
            break;
        case ActionType::ResetChecklist:
            if (MessageBoxW(hwnd_, L"Reset all checklist items to incomplete?",
                            L"Flooda Checklist", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                for (auto& item : state_.checklist) item.completed = false;
                storage::saveChecklistProgress(state_);
                InvalidateRect(hwnd_, nullptr, FALSE);
            }
            break;
        case ActionType::ClearSearch:
            SetWindowTextW(searchEdit_, L"");
            SetFocus(searchEdit_);
            break;
        case ActionType::SelectQuizOption:
            if (!quizFinished_ && quizSelectedOption_ == -1) {
                quizSelectedOption_ = param;
                const auto& q = state_.quizQuestions[static_cast<size_t>(quizIndex_)];
                if (param == q.correctIndex) {
                    ++quizCurrentScore_;
                }
                InvalidateRect(hwnd_, nullptr, FALSE);
            }
            break;
        case ActionType::NextQuizQuestion:
            if (quizIndex_ + 1 < static_cast<int>(state_.quizQuestions.size())) {
                ++quizIndex_;
                quizSelectedOption_ = -1;
                scrollY_ = 0;
            } else {
                quizFinished_ = true;
                state_.lastQuizScore = quizCurrentScore_;
                state_.quizTotal = static_cast<int>(state_.quizQuestions.size());
                if (quizCurrentScore_ > state_.bestQuizScore) {
                    state_.bestQuizScore = quizCurrentScore_;
                }
                storage::saveQuizHistory(state_);
                scrollY_ = 0;
            }
            InvalidateRect(hwnd_, nullptr, FALSE);
            break;
        case ActionType::RestartQuiz:
            quizIndex_ = 0;
            quizSelectedOption_ = -1;
            quizCurrentScore_ = 0;
            quizFinished_ = false;
            scrollY_ = 0;
            InvalidateRect(hwnd_, nullptr, FALSE);
            break;
        default:
            break;
    }
}

void FloodaGuiApp::addHitRegion(const RectF& rect, ActionType action, int param) {
    HitRegion r;
    r.rect = rect;
    r.action = action;
    r.param = param;
    r.id = static_cast<int>(hitRegions_.size()) + 1;
    hitRegions_.push_back(r);
}

float FloodaGuiApp::measureTextHeight(Graphics& g, const std::wstring& text,
                                      const Font& font, float maxWidth) {
    RectF layout(0.0f, 0.0f, maxWidth, 2000.0f);
    RectF bound;
    g.MeasureString(text.c_str(), -1, &font, layout, &bound);
    return bound.Height;
}

void FloodaGuiApp::drawRoundedCard(Graphics& g, const RectF& rect, float radius,
                                   const Color& fill, const Color& border, bool shadow) {
    if (shadow) {
        GraphicsPath shadowPath;
        RectF sRect(rect.X + 1.0f, rect.Y + 3.0f, rect.Width, rect.Height);
        addRoundedRectPath(shadowPath, sRect, radius);
        SolidBrush shadowBrush(kShadow);
        g.FillPath(&shadowBrush, &shadowPath);
    }

    GraphicsPath path;
    addRoundedRectPath(path, rect, radius);
    SolidBrush fillBrush(fill);
    g.FillPath(&fillBrush, &path);

    if (border.GetA() > 0) {
        Pen borderPen(border, 1.0f);
        g.DrawPath(&borderPen, &path);
    }
}

void FloodaGuiApp::drawProgressBar(Graphics& g, const RectF& rect, double pct,
                                   const Color& fillColor) {
    if (pct < 0.0) pct = 0.0;
    if (pct > 100.0) pct = 100.0;

    drawRoundedCard(g, rect, rect.Height / 2.0f, kSoftBlue, Color(0, 0, 0, 0), false);

    float fillW = static_cast<float>((pct / 100.0) * rect.Width);
    if (fillW > 2.0f) {
        if (fillW < rect.Height) fillW = rect.Height;
        RectF fRect(rect.X, rect.Y, fillW, rect.Height);
        drawRoundedCard(g, fRect, rect.Height / 2.0f, fillColor, Color(0, 0, 0, 0), false);
    }
}

void FloodaGuiApp::onPaint() {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd_, &ps);

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, kClientWidth, kClientHeight);
    HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

    {
        Graphics g(memDC);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);

        hitRegions_.clear();

        SolidBrush bgBrush(kCanvasBg);
        g.FillRectangle(&bgBrush, 0, 0, kClientWidth, kClientHeight);

        if (screen_ == Screen::Welcome) {
            drawWelcomeScreen(g);
        } else {
            // Clip scrollable content between TopBar and BottomNav
            RectF contentClip(0.0f, static_cast<float>(kTopBarHeight),
                              static_cast<float>(kClientWidth),
                              static_cast<float>(kClientHeight - kTopBarHeight - kBottomNavHeight));
            g.SetClip(contentClip);

            switch (screen_) {
                case Screen::Dashboard: drawDashboardScreen(g); break;
                case Screen::Guidance:  drawGuidanceScreen(g);  break;
                case Screen::Search:    drawSearchScreen(g);    break;
                case Screen::Checklist: drawChecklistScreen(g); break;
                case Screen::Analytics: drawAnalyticsScreen(g); break;
                case Screen::Contacts:  drawContactsScreen(g);  break;
                case Screen::Quiz:      drawQuizScreen(g);      break;
                case Screen::About:     drawAboutScreen(g);     break;
                default: break;
            }

            // Draw subtle mobile scroll indicator if content overflows
            if (maxScrollY_ > 0) {
                float trackH = contentClip.Height - 16.0f;
                float ratio = contentClip.Height / (contentClip.Height + static_cast<float>(maxScrollY_));
                float thumbH = std::max(28.0f, trackH * ratio);
                float thumbY = contentClip.Y + 8.0f +
                               (static_cast<float>(scrollY_) / static_cast<float>(maxScrollY_)) *
                               (trackH - thumbH);
                RectF thumb(static_cast<float>(kClientWidth - 6), thumbY, 3.5f, thumbH);
                drawRoundedCard(g, thumb, 2.0f, Color(120, 25, 118, 210), Color(0, 0, 0, 0), false);
            }

            g.ResetClip();

            // Draw TopBar and BottomNav last so they sit above scrolled cards
            std::wstring title = L"Flooda";
            bool showBack = (screen_ != Screen::Dashboard);
            switch (screen_) {
                case Screen::Dashboard: title = L"Flooda Dashboard";    break;
                case Screen::Guidance:  title = L"Safety Guidance";     break;
                case Screen::Search:    title = L"Search Safety Info";  break;
                case Screen::Checklist: title = L"Prep Checklist";      break;
                case Screen::Analytics: title = L"Readiness Report";    break;
                case Screen::Contacts:  title = L"Emergency Helplines"; break;
                case Screen::Quiz:      title = L"Flood Safety Quiz";   break;
                case Screen::About:     title = L"About Project";       break;
                default: break;
            }
            drawTopBar(g, title, showBack);
            drawBottomNav(g);
        }
    }

    BitBlt(hdc, 0, 0, kClientWidth, kClientHeight, memDC, 0, 0, SRCCOPY);

    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
    EndPaint(hwnd_, &ps);
}

void FloodaGuiApp::drawTopBar(Graphics& g, const std::wstring& title, bool showBack) {
    LinearGradientBrush grad(Point(0, 0), Point(kClientWidth, kTopBarHeight), kDeepBlue, kPrimaryBlue);
    g.FillRectangle(&grad, 0, 0, kClientWidth, kTopBarHeight);

    Font titleFont(L"Segoe UI", 14.5f, FontStyleBold, UnitPoint);
    Font smallFont(L"Segoe UI", 10.0f, FontStyleBold, UnitPoint);
    SolidBrush whiteBrush(kWhite);

    float titleX = 20.0f;
    if (showBack) {
        RectF backBtn(14.0f, 15.0f, 36.0f, 34.0f);
        drawRoundedCard(g, backBtn, 10.0f, Color(45, 255, 255, 255), Color(0, 0, 0, 0), false);
        StringFormat fmt;
        fmt.SetAlignment(StringAlignmentCenter);
        fmt.SetLineAlignment(StringAlignmentCenter);
        Font arrowFont(L"Segoe UI", 13.0f, FontStyleBold, UnitPoint);
        g.DrawString(L"←", -1, &arrowFont, backBtn, &fmt, &whiteBrush);
        addHitRegion(backBtn, ActionType::Navigate, static_cast<int>(Screen::Dashboard));
        titleX = 60.0f;
    }

    RectF titleRect(titleX, 0.0f, static_cast<float>(kClientWidth) - titleX - 60.0f,
                    static_cast<float>(kTopBarHeight));
    StringFormat leftFmt;
    leftFmt.SetLineAlignment(StringAlignmentCenter);
    g.DrawString(title.c_str(), -1, &titleFont, titleRect, &leftFmt, &whiteBrush);

    // Right info button -> About
    RectF infoBtn(static_cast<float>(kClientWidth - 50), 15.0f, 36.0f, 34.0f);
    drawRoundedCard(g, infoBtn, 10.0f, Color(45, 255, 255, 255), Color(0, 0, 0, 0), false);
    StringFormat cFmt;
    cFmt.SetAlignment(StringAlignmentCenter);
    cFmt.SetLineAlignment(StringAlignmentCenter);
    g.DrawString(L"i", -1, &smallFont, infoBtn, &cFmt, &whiteBrush);
    addHitRegion(infoBtn, ActionType::Navigate, static_cast<int>(Screen::About));
}

void FloodaGuiApp::drawBottomNav(Graphics& g) {
    float top = static_cast<float>(kClientHeight - kBottomNavHeight);
    SolidBrush navBg(kWhite);
    g.FillRectangle(&navBg, 0.0f, top, static_cast<float>(kClientWidth),
                    static_cast<float>(kBottomNavHeight));

    Pen topLine(kCardBorder, 1.0f);
    g.DrawLine(&topLine, 0.0f, top, static_cast<float>(kClientWidth), top);

    struct NavItem {
        const wchar_t* label;
        const wchar_t* badge;
        Screen target;
    };
    const NavItem items[5] = {
        { L"Home",   L"H", Screen::Dashboard },
        { L"Guides", L"G", Screen::Guidance  },
        { L"Tasks",  L"C", Screen::Checklist },
        { L"Quiz",   L"Q", Screen::Quiz      },
        { L"SOS",    L"!", Screen::Contacts  }
    };

    float tabW = static_cast<float>(kClientWidth) / 5.0f;
    Font badgeFont(L"Segoe UI", 9.5f, FontStyleBold, UnitPoint);
    Font labelFont(L"Segoe UI", 8.5f, FontStyleBold, UnitPoint);
    StringFormat fmt;
    fmt.SetAlignment(StringAlignmentCenter);
    fmt.SetLineAlignment(StringAlignmentCenter);

    for (int i = 0; i < 5; ++i) {
        float x = i * tabW;
        RectF hit(x, top, tabW, static_cast<float>(kBottomNavHeight));
        bool active = (screen_ == items[i].target);
        bool isSos = (items[i].target == Screen::Contacts);

        Color pillBg = active ? kPrimaryBlue : (isSos ? kSoftRed : kSoftBlue);
        Color pillFg = active ? kWhite : (isSos ? kRed : kPrimaryBlue);
        Color textFg = active ? kPrimaryBlue : (isSos ? kRed : kTextMuted);

        RectF pill(x + (tabW - 28.0f) / 2.0f, top + 9.0f, 28.0f, 24.0f);
        drawRoundedCard(g, pill, 8.0f, pillBg, Color(0, 0, 0, 0), false);

        SolidBrush fgBrush(pillFg);
        g.DrawString(items[i].badge, -1, &badgeFont, pill, &fmt, &fgBrush);

        RectF lblRect(x, top + 36.0f, tabW, 20.0f);
        SolidBrush txtBrush(textFg);
        g.DrawString(items[i].label, -1, &labelFont, lblRect, &fmt, &txtBrush);

        addHitRegion(hit, ActionType::Navigate, static_cast<int>(items[i].target));
    }
}

void FloodaGuiApp::drawWelcomeScreen(Graphics& g) {
    maxScrollY_ = 0;

    // Hero gradient top section
    LinearGradientBrush heroGrad(Point(0, 0), Point(kClientWidth, 430), kDeepBlue, kBrightBlue);
    g.FillRectangle(&heroGrad, 0, 0, kClientWidth, 430);

    // Decorative translucent circles
    SolidBrush glowBrush(Color(28, 255, 255, 255));
    g.FillEllipse(&glowBrush, -60, -40, 220, 220);
    g.FillEllipse(&glowBrush, 260, 180, 200, 200);

    // White rounded wave-curve transition
    SolidBrush canvasBrush(kCanvasBg);
    g.FillEllipse(&canvasBrush, -40, 380, kClientWidth + 80, 110);

    // Vector Shield + Water Drop Emblem
    RectF emblemCard(148.0f, 88.0f, 104.0f, 104.0f);
    drawRoundedCard(g, emblemCard, 28.0f, kWhite, Color(0, 0, 0, 0), true);

    GraphicsPath drop;
    drop.AddBezier(200.0f, 108.0f, 224.0f, 138.0f, 228.0f, 160.0f, 200.0f, 174.0f);
    drop.AddBezier(200.0f, 174.0f, 172.0f, 160.0f, 176.0f, 138.0f, 200.0f, 108.0f);
    SolidBrush dropBrush(kPrimaryBlue);
    g.FillPath(&dropBrush, &drop);

    // Title & Tagline
    StringFormat cFmt;
    cFmt.SetAlignment(StringAlignmentCenter);
    Font appTitleFont(L"Segoe UI", 28.0f, FontStyleBold, UnitPoint);
    Font subFont(L"Segoe UI", 11.0f, FontStyleRegular, UnitPoint);
    SolidBrush whiteBrush(kWhite);
    SolidBrush softWhite(Color(225, 255, 255, 255));

    g.DrawString(L"FLOODA", -1, &appTitleFont, RectF(20.0f, 212.0f, 360.0f, 52.0f), &cFmt, &whiteBrush);
    g.DrawString(L"Disaster Management  •  Flood Preparation", -1, &subFont,
                 RectF(20.0f, 268.0f, 360.0f, 30.0f), &cFmt, &softWhite);

    // Student Info Card
    RectF studentCard(24.0f, 352.0f, 352.0f, 166.0f);
    drawRoundedCard(g, studentCard, 18.0f, kWhite, kCardBorder, true);

    Font cardHeadFont(L"Segoe UI", 10.5f, FontStyleBold, UnitPoint);
    Font cardBodyFont(L"Segoe UI", 10.0f, FontStyleRegular, UnitPoint);
    SolidBrush blueBrush(kPrimaryBlue);
    SolidBrush darkBrush(kTextDark);
    SolidBrush mutedBrush(kTextMuted);

    g.DrawString(L"COLLEGE PROJECT EDITION", -1, &cardHeadFont,
                 RectF(42.0f, 370.0f, 316.0f, 22.0f), &cFmt, &blueBrush);

    Pen divPen(kCardBorder, 1.0f);
    g.DrawLine(&divPen, 48.0f, 398.0f, 352.0f, 398.0f);

    g.DrawString(L"Student: BALAGOWTHAM G", -1, &cardHeadFont,
                 RectF(42.0f, 412.0f, 316.0f, 24.0f), &cFmt, &darkBrush);
    g.DrawString(L"Register No: 2526J0818", -1, &cardBodyFont,
                 RectF(42.0f, 440.0f, 316.0f, 22.0f), &cFmt, &mutedBrush);
    g.DrawString(L"Department: IT  |  Class: II A", -1, &cardBodyFont,
                 RectF(42.0f, 466.0f, 316.0f, 22.0f), &cFmt, &mutedBrush);

    // Highlights
    double pct = features::calculateReadinessPercentage(state_.checklist);
    std::wstring statusLine = L"Current Checklist Readiness: " + formatPct(pct);
    g.DrawString(statusLine.c_str(), -1, &cardBodyFont,
                 RectF(24.0f, 550.0f, 352.0f, 24.0f), &cFmt, &mutedBrush);

    // Get Started Button
    RectF startBtn(36.0f, 610.0f, 328.0f, 54.0f);
    drawRoundedCard(g, startBtn, 16.0f, kPrimaryBlue, Color(0, 0, 0, 0), true);
    Font btnFont(L"Segoe UI", 13.0f, FontStyleBold, UnitPoint);
    StringFormat vcFmt;
    vcFmt.SetAlignment(StringAlignmentCenter);
    vcFmt.SetLineAlignment(StringAlignmentCenter);
    g.DrawString(L"Open Flooda Dashboard  →", -1, &btnFont, startBtn, &vcFmt, &whiteBrush);
    addHitRegion(startBtn, ActionType::Navigate, static_cast<int>(Screen::Dashboard));

    // Quick Emergency SOS link
    RectF sosBtn(96.0f, 682.0f, 208.0f, 38.0f);
    drawRoundedCard(g, sosBtn, 12.0f, kSoftRed, Color(0, 0, 0, 0), false);
    SolidBrush redBrush(kRed);
    Font sosFont(L"Segoe UI", 9.5f, FontStyleBold, UnitPoint);
    g.DrawString(L"Emergency Helplines (112)", -1, &sosFont, sosBtn, &vcFmt, &redBrush);
    addHitRegion(sosBtn, ActionType::Navigate, static_cast<int>(Screen::Contacts));
}

void FloodaGuiApp::drawDashboardScreen(Graphics& g) {
    float y = static_cast<float>(kTopBarHeight + 16 - scrollY_);
    const float margin = 16.0f;
    const float cardW = static_cast<float>(kClientWidth) - 2 * margin;

    // 1. Readiness Hero Card
    double pct = features::calculateReadinessPercentage(state_.checklist);
    int done = features::countCompleted(state_.checklist);
    int total = static_cast<int>(state_.checklist.size());

    RectF heroCard(margin, y, cardW, 134.0f);
    drawRoundedCard(g, heroCard, 16.0f, kWhite, kCardBorder, true);

    Font hFont(L"Segoe UI", 11.5f, FontStyleBold, UnitPoint);
    Font subFont(L"Segoe UI", 9.5f, FontStyleRegular, UnitPoint);
    Font bigPctFont(L"Segoe UI", 20.0f, FontStyleBold, UnitPoint);
    SolidBrush darkBrush(kTextDark);
    SolidBrush mutedBrush(kTextMuted);

    Color statusColor = (pct >= 80.0) ? kGreen : ((pct >= 45.0) ? kAmber : kRed);
    std::wstring badge = (pct >= 80.0) ? L"FLOOD READY" : ((pct >= 45.0) ? L"IN PROGRESS" : L"NEEDS ACTION");

    g.DrawString(L"Family Flood Readiness", -1, &hFont,
                 RectF(margin + 16.0f, y + 14.0f, 210.0f, 24.0f), nullptr, &darkBrush);

    // Status pill
    RectF pill(margin + cardW - 114.0f, y + 14.0f, 98.0f, 22.0f);
    drawRoundedCard(g, pill, 11.0f, kSoftBlue, Color(0, 0, 0, 0), false);
    StringFormat cFmt;
    cFmt.SetAlignment(StringAlignmentCenter);
    cFmt.SetLineAlignment(StringAlignmentCenter);
    Font pillFont(L"Segoe UI", 8.0f, FontStyleBold, UnitPoint);
    SolidBrush statusBrush(statusColor);
    g.DrawString(badge.c_str(), -1, &pillFont, pill, &cFmt, &statusBrush);

    // Percentage + Progress Bar
    g.DrawString(formatPct(pct).c_str(), -1, &bigPctFont,
                 RectF(margin + 16.0f, y + 42.0f, 130.0f, 36.0f), nullptr, &statusBrush);

    std::wostringstream taskSs;
    taskSs << done << L" of " << total << L" tasks done";
    g.DrawString(taskSs.str().c_str(), -1, &subFont,
                 RectF(margin + 150.0f, y + 52.0f, 190.0f, 22.0f), nullptr, &mutedBrush);

    drawProgressBar(g, RectF(margin + 16.0f, y + 86.0f, cardW - 32.0f, 12.0f), pct, statusColor);

    std::wostringstream quizSs;
    if (state_.lastQuizScore >= 0 && state_.quizTotal > 0) {
        quizSs << L"Quiz Last: " << state_.lastQuizScore << L"/" << state_.quizTotal
               << L"  •  Best: " << state_.bestQuizScore << L"/" << state_.quizTotal;
    } else {
        quizSs << L"Quiz not attempted yet  •  Tap Quiz below";
    }
    g.DrawString(quizSs.str().c_str(), -1, &subFont,
                 RectF(margin + 16.0f, y + 106.0f, cardW - 32.0f, 20.0f), nullptr, &mutedBrush);

    y += 148.0f;

    // 2. Search Bar Shortcut Card
    RectF searchCard(margin, y, cardW, 46.0f);
    drawRoundedCard(g, searchCard, 14.0f, kWhite, kCardBorder, true);
    SolidBrush blueBrush(kPrimaryBlue);
    g.DrawString(L"Search flood safety guides & examples...", -1, &subFont,
                 RectF(margin + 16.0f, y + 13.0f, cardW - 60.0f, 22.0f), nullptr, &mutedBrush);
    g.DrawString(L"→", -1, &hFont,
                 RectF(margin + cardW - 36.0f, y + 11.0f, 24.0f, 24.0f), nullptr, &blueBrush);
    addHitRegion(searchCard, ActionType::Navigate, static_cast<int>(Screen::Search));
    y += 60.0f;

    // 3. 2-Column Feature Grid
    struct Tile {
        const wchar_t* tag;
        const wchar_t* title;
        const wchar_t* sub;
        Color accent;
        Color softBg;
        Screen target;
    };
    const Tile tiles[6] = {
        { L"GUIDE", L"Safety Protocols",  L"Before / During / After", kPrimaryBlue, kSoftBlue,  Screen::Guidance  },
        { L"TASKS", L"Prep Checklist",    L"15 Auto-saved items",     kGreen,       kSoftGreen, Screen::Checklist },
        { L"STATS", L"Readiness Report",  L"Category breakdown",      kBrightBlue,  kSoftBlue,  Screen::Analytics },
        { L"SOS",   L"India Helplines",   L"112, 1078, 1070, 108",    kRed,         kSoftRed,   Screen::Contacts  },
        { L"QUIZ",  L"Safety Quiz",       L"10 Questions + Score",    kAmber,       kSoftAmber, Screen::Quiz      },
        { L"INFO",  L"About Project",     L"BALAGOWTHAM G",           kDeepBlue,    kSoftBlue,  Screen::About     }
    };

    const float gap = 12.0f;
    const float tileW = (cardW - gap) / 2.0f;
    const float tileH = 104.0f;
    Font tileTitleFont(L"Segoe UI", 10.5f, FontStyleBold, UnitPoint);
    Font tileSubFont(L"Segoe UI", 8.5f, FontStyleRegular, UnitPoint);

    for (int i = 0; i < 6; ++i) {
        int row = i / 2;
        int col = i % 2;
        float tx = margin + col * (tileW + gap);
        float ty = y + row * (tileH + gap);

        RectF tRect(tx, ty, tileW, tileH);
        drawRoundedCard(g, tRect, 16.0f, kWhite, kCardBorder, true);

        RectF tagPill(tx + 12.0f, ty + 12.0f, 54.0f, 22.0f);
        drawRoundedCard(g, tagPill, 8.0f, tiles[i].softBg, Color(0, 0, 0, 0), false);
        SolidBrush accBrush(tiles[i].accent);
        g.DrawString(tiles[i].tag, -1, &pillFont, tagPill, &cFmt, &accBrush);

        g.DrawString(tiles[i].title, -1, &tileTitleFont,
                     RectF(tx + 12.0f, ty + 44.0f, tileW - 24.0f, 22.0f), nullptr, &darkBrush);
        g.DrawString(tiles[i].sub, -1, &tileSubFont,
                     RectF(tx + 12.0f, ty + 68.0f, tileW - 24.0f, 22.0f), nullptr, &mutedBrush);

        addHitRegion(tRect, ActionType::Navigate, static_cast<int>(tiles[i].target));
    }

    y += 3 * (tileH + gap) + 12.0f;
    float viewH = static_cast<float>(kClientHeight - kTopBarHeight - kBottomNavHeight);
    maxScrollY_ = std::max(0, static_cast<int>((y + scrollY_) - (kTopBarHeight + viewH)));
}

void FloodaGuiApp::drawGuidanceScreen(Graphics& g) {
    float y = static_cast<float>(kTopBarHeight + 14 - scrollY_);
    const float margin = 16.0f;
    const float cardW = static_cast<float>(kClientWidth) - 2 * margin;

    // Segmented Filter Pills
    const wchar_t* tabs[4] = { L"All", L"Before", L"During", L"After" };
    float tabW = (cardW - 18.0f) / 4.0f;
    Font tabFont(L"Segoe UI", 9.5f, FontStyleBold, UnitPoint);
    StringFormat cFmt;
    cFmt.SetAlignment(StringAlignmentCenter);
    cFmt.SetLineAlignment(StringAlignmentCenter);

    for (int i = 0; i < 4; ++i) {
        RectF tRect(margin + i * (tabW + 6.0f), y, tabW, 34.0f);
        bool active = (guidanceFilter_ == i);
        drawRoundedCard(g, tRect, 12.0f, active ? kPrimaryBlue : kWhite,
                        active ? kPrimaryBlue : kCardBorder, false);
        SolidBrush fg(active ? kWhite : kTextDark);
        g.DrawString(tabs[i], -1, &tabFont, tRect, &cFmt, &fg);
        addHitRegion(tRect, ActionType::SetGuidanceFilter, i);
    }
    y += 46.0f;

    Font badgeFont(L"Segoe UI", 8.0f, FontStyleBold, UnitPoint);
    Font titleFont(L"Segoe UI", 11.0f, FontStyleBold, UnitPoint);
    Font bodyFont(L"Segoe UI", 9.5f, FontStyleRegular, UnitPoint);
    SolidBrush darkBrush(kTextDark);
    SolidBrush mutedBrush(kTextMuted);

    for (const auto& tip : state_.safetyTips) {
        if ((guidanceFilter_ == 1 && tip.phase != FloodPhase::Before) ||
            (guidanceFilter_ == 2 && tip.phase != FloodPhase::During) ||
            (guidanceFilter_ == 3 && tip.phase != FloodPhase::After)) {
            continue;
        }

        std::wstring wTitle = toWide(tip.title);
        std::wstring wGuide = toWide(tip.guidance);
        std::wstring wEx    = L"Example: " + toWide(tip.practicalExample);

        float textW = cardW - 28.0f;
        float hTitle = measureTextHeight(g, wTitle, titleFont, textW);
        float hGuide = measureTextHeight(g, wGuide, bodyFont, textW);
        float hEx    = measureTextHeight(g, wEx, bodyFont, textW - 16.0f);
        float cardH  = 42.0f + hTitle + 6.0f + hGuide + 12.0f + (hEx + 16.0f) + 14.0f;

        RectF card(margin, y, cardW, cardH);
        drawRoundedCard(g, card, 14.0f, kWhite, kCardBorder, true);

        Color pBg = kSoftGreen, pFg = kGreen;
        const wchar_t* pTxt = L"BEFORE";
        if (tip.phase == FloodPhase::During) { pBg = kSoftRed; pFg = kRed; pTxt = L"DURING"; }
        else if (tip.phase == FloodPhase::After) { pBg = kSoftAmber; pFg = kAmber; pTxt = L"AFTER"; }

        RectF pill(margin + 14.0f, y + 12.0f, 68.0f, 20.0f);
        drawRoundedCard(g, pill, 8.0f, pBg, Color(0, 0, 0, 0), false);
        SolidBrush pBrush(pFg);
        g.DrawString(pTxt, -1, &badgeFont, pill, &cFmt, &pBrush);

        g.DrawString(toWide(tip.category).c_str(), -1, &badgeFont,
                     RectF(margin + 90.0f, y + 14.0f, 200.0f, 18.0f), nullptr, &mutedBrush);

        float cy = y + 40.0f;
        g.DrawString(wTitle.c_str(), -1, &titleFont, RectF(margin + 14.0f, cy, textW, hTitle + 4.0f), nullptr, &darkBrush);
        cy += hTitle + 6.0f;
        g.DrawString(wGuide.c_str(), -1, &bodyFont, RectF(margin + 14.0f, cy, textW, hGuide + 4.0f), nullptr, &mutedBrush);
        cy += hGuide + 10.0f;

        RectF exBox(margin + 14.0f, cy, textW, hEx + 14.0f);
        drawRoundedCard(g, exBox, 10.0f, kSoftBlue, Color(0, 0, 0, 0), false);
        SolidBrush blueBrush(kDeepBlue);
        g.DrawString(wEx.c_str(), -1, &bodyFont,
                     RectF(exBox.X + 8.0f, exBox.Y + 7.0f, exBox.Width - 16.0f, hEx + 4.0f),
                     nullptr, &blueBrush);

        y += cardH + 12.0f;
    }

    float viewH = static_cast<float>(kClientHeight - kTopBarHeight - kBottomNavHeight);
    maxScrollY_ = std::max(0, static_cast<int>((y + scrollY_) - (kTopBarHeight + viewH)));
}

void FloodaGuiApp::drawSearchScreen(Graphics& g) {
    const float margin = 16.0f;
    const float cardW = static_cast<float>(kClientWidth) - 2 * margin;

    // Fixed Search Bar Card at top (below TopBar)
    float barY = static_cast<float>(kTopBarHeight + 14);
    RectF searchBar(margin, barY, cardW, 44.0f);
    drawRoundedCard(g, searchBar, 14.0f, kWhite, kPrimaryBlue, true);

    RectF clrBtn(margin + cardW - 56.0f, barY + 8.0f, 48.0f, 28.0f);
    drawRoundedCard(g, clrBtn, 8.0f, kSoftBlue, Color(0, 0, 0, 0), false);
    Font smallFont(L"Segoe UI", 8.5f, FontStyleBold, UnitPoint);
    StringFormat cFmt;
    cFmt.SetAlignment(StringAlignmentCenter);
    cFmt.SetLineAlignment(StringAlignmentCenter);
    SolidBrush blueBrush(kPrimaryBlue);
    g.DrawString(L"Clear", -1, &smallFont, clrBtn, &cFmt, &blueBrush);
    addHitRegion(clrBtn, ActionType::ClearSearch);

    float y = barY + 58.0f - static_cast<float>(scrollY_);
    Font titleFont(L"Segoe UI", 10.5f, FontStyleBold, UnitPoint);
    Font bodyFont(L"Segoe UI", 9.5f, FontStyleRegular, UnitPoint);
    SolidBrush darkBrush(kTextDark);
    SolidBrush mutedBrush(kTextMuted);

    if (searchQuery_.empty()) {
        RectF hintCard(margin, y, cardW, 90.0f);
        drawRoundedCard(g, hintCard, 14.0f, kWhite, kCardBorder, true);
        g.DrawString(L"Type any keyword above to search:", -1, &titleFont,
                     RectF(margin + 14.0f, y + 16.0f, cardW - 28.0f, 22.0f), nullptr, &darkBrush);
        g.DrawString(L"Try: water, power, ndrf, boil, documents, roof, snake", -1, &bodyFont,
                     RectF(margin + 14.0f, y + 44.0f, cardW - 28.0f, 34.0f), nullptr, &mutedBrush);
        maxScrollY_ = 0;
        return;
    }

    auto matches = features::searchSafetyTips(state_.safetyTips, searchQuery_);
    std::wostringstream hdr;
    hdr << matches.size() << L" result(s) for \"" << toWide(searchQuery_) << L"\"";
    g.DrawString(hdr.str().c_str(), -1, &smallFont,
                 RectF(margin + 4.0f, y, cardW - 8.0f, 20.0f), nullptr, &blueBrush);
    y += 26.0f;

    if (matches.empty()) {
        RectF emptyCard(margin, y, cardW, 72.0f);
        drawRoundedCard(g, emptyCard, 14.0f, kWhite, kCardBorder, true);
        g.DrawString(L"No matching safety tips found.", -1, &bodyFont,
                     RectF(margin + 14.0f, y + 24.0f, cardW - 28.0f, 24.0f), nullptr, &mutedBrush);
    } else {
        for (const auto* tip : matches) {
            std::wstring wTitle = toWide(tip->title);
            std::wstring wGuide = toWide(tip->guidance);
            std::wstring wEx    = L"Example: " + toWide(tip->practicalExample);
            float textW = cardW - 28.0f;
            float hTitle = measureTextHeight(g, wTitle, titleFont, textW);
            float hGuide = measureTextHeight(g, wGuide, bodyFont, textW);
            float hEx    = measureTextHeight(g, wEx, bodyFont, textW);
            float cardH  = 18.0f + hTitle + 6.0f + hGuide + 6.0f + hEx + 16.0f;

            RectF card(margin, y, cardW, cardH);
            drawRoundedCard(g, card, 14.0f, kWhite, kCardBorder, true);

            float cy = y + 12.0f;
            g.DrawString(wTitle.c_str(), -1, &titleFont, RectF(margin + 14.0f, cy, textW, hTitle + 4.0f), nullptr, &darkBrush);
            cy += hTitle + 6.0f;
            g.DrawString(wGuide.c_str(), -1, &bodyFont, RectF(margin + 14.0f, cy, textW, hGuide + 4.0f), nullptr, &mutedBrush);
            cy += hGuide + 6.0f;
            g.DrawString(wEx.c_str(), -1, &bodyFont, RectF(margin + 14.0f, cy, textW, hEx + 4.0f), nullptr, &blueBrush);

            y += cardH + 10.0f;
        }
    }

    float viewH = static_cast<float>(kClientHeight - kTopBarHeight - kBottomNavHeight);
    maxScrollY_ = std::max(0, static_cast<int>((y + scrollY_) - (kTopBarHeight + viewH)));
}

void FloodaGuiApp::drawChecklistScreen(Graphics& g) {
    float y = static_cast<float>(kTopBarHeight + 14 - scrollY_);
    const float margin = 16.0f;
    const float cardW = static_cast<float>(kClientWidth) - 2 * margin;

    double pct = features::calculateReadinessPercentage(state_.checklist);
    int done = features::countCompleted(state_.checklist);
    int total = static_cast<int>(state_.checklist.size());
    Color pColor = (pct >= 80.0) ? kGreen : ((pct >= 45.0) ? kAmber : kPrimaryBlue);

    // Summary & Action Buttons Card
    RectF topCard(margin, y, cardW, 108.0f);
    drawRoundedCard(g, topCard, 16.0f, kWhite, kCardBorder, true);

    Font hFont(L"Segoe UI", 10.5f, FontStyleBold, UnitPoint);
    Font smallFont(L"Segoe UI", 8.5f, FontStyleBold, UnitPoint);
    SolidBrush darkBrush(kTextDark);

    std::wostringstream ss;
    ss << L"Preparedness: " << done << L"/" << total << L" (" << formatPct(pct) << L")";
    g.DrawString(ss.str().c_str(), -1, &hFont, RectF(margin + 14.0f, y + 12.0f, cardW - 28.0f, 22.0f), nullptr, &darkBrush);

    drawProgressBar(g, RectF(margin + 14.0f, y + 40.0f, cardW - 28.0f, 12.0f), pct, pColor);

    StringFormat cFmt;
    cFmt.SetAlignment(StringAlignmentCenter);
    cFmt.SetLineAlignment(StringAlignmentCenter);

    RectF markBtn(margin + 14.0f, y + 64.0f, (cardW - 38.0f) / 2.0f, 32.0f);
    drawRoundedCard(g, markBtn, 10.0f, kSoftGreen, Color(0, 0, 0, 0), false);
    SolidBrush greenBrush(kGreen);
    g.DrawString(L"Mark All Done", -1, &smallFont, markBtn, &cFmt, &greenBrush);
    addHitRegion(markBtn, ActionType::MarkAllChecklist);

    RectF resetBtn(margin + 24.0f + (cardW - 38.0f) / 2.0f, y + 64.0f, (cardW - 38.0f) / 2.0f, 32.0f);
    drawRoundedCard(g, resetBtn, 10.0f, kSoftRed, Color(0, 0, 0, 0), false);
    SolidBrush redBrush(kRed);
    g.DrawString(L"Reset All", -1, &smallFont, resetBtn, &cFmt, &redBrush);
    addHitRegion(resetBtn, ActionType::ResetChecklist);

    y += 120.0f;

    Font taskFont(L"Segoe UI", 9.5f, FontStyleBold, UnitPoint);
    Font metaFont(L"Segoe UI", 8.0f, FontStyleBold, UnitPoint);
    SolidBrush mutedBrush(kTextMuted);
    SolidBrush whiteBrush(kWhite);

    for (const auto& item : state_.checklist) {
        std::wstring wTask = toWide(item.task);
        float textW = cardW - 68.0f;
        float hTask = measureTextHeight(g, wTask, taskFont, textW);
        float cardH = std::max(64.0f, 32.0f + hTask + 14.0f);

        RectF card(margin, y, cardW, cardH);
        drawRoundedCard(g, card, 14.0f, kWhite, item.completed ? kGreen : kCardBorder, true);

        // Checkbox circle/square
        RectF chk(margin + 14.0f, y + (cardH - 24.0f) / 2.0f, 24.0f, 24.0f);
        drawRoundedCard(g, chk, 7.0f, item.completed ? kGreen : kSoftBlue,
                        item.completed ? kGreen : kPrimaryBlue, false);
        if (item.completed) {
            g.DrawString(L"✓", -1, &hFont, chk, &cFmt, &whiteBrush);
        }

        // Task text + Category + Priority
        g.DrawString(wTask.c_str(), -1, &taskFont,
                     RectF(margin + 50.0f, y + 10.0f, textW, hTask + 4.0f),
                     nullptr, item.completed ? &mutedBrush : &darkBrush);

        bool isHigh = (item.priority == "HIGH");
        std::wstring meta = toWide(item.category) + L"  •  " + toWide(item.priority);
        g.DrawString(meta.c_str(), -1, &metaFont,
                     RectF(margin + 50.0f, y + 12.0f + hTask + 2.0f, textW, 18.0f),
                     nullptr, isHigh ? &redBrush : &mutedBrush);

        addHitRegion(card, ActionType::ToggleChecklistItem, item.id);
        y += cardH + 10.0f;
    }

    float viewH = static_cast<float>(kClientHeight - kTopBarHeight - kBottomNavHeight);
    maxScrollY_ = std::max(0, static_cast<int>((y + scrollY_) - (kTopBarHeight + viewH)));
}

void FloodaGuiApp::drawAnalyticsScreen(Graphics& g) {
    float y = static_cast<float>(kTopBarHeight + 14 - scrollY_);
    const float margin = 16.0f;
    const float cardW = static_cast<float>(kClientWidth) - 2 * margin;

    struct CatStats { int done = 0; int total = 0; };
    std::map<std::string, CatStats> byCat;
    for (const auto& item : state_.checklist) {
        byCat[item.category].total++;
        if (item.completed) byCat[item.category].done++;
    }

    float catCardH = 48.0f + static_cast<float>(byCat.size()) * 46.0f;
    RectF catCard(margin, y, cardW, catCardH);
    drawRoundedCard(g, catCard, 16.0f, kWhite, kCardBorder, true);

    Font hFont(L"Segoe UI", 11.0f, FontStyleBold, UnitPoint);
    Font bodyFont(L"Segoe UI", 9.5f, FontStyleRegular, UnitPoint);
    SolidBrush darkBrush(kTextDark);
    SolidBrush mutedBrush(kTextMuted);

    g.DrawString(L"Category Readiness Breakdown", -1, &hFont,
                 RectF(margin + 14.0f, y + 14.0f, cardW - 28.0f, 22.0f), nullptr, &darkBrush);

    float cy = y + 46.0f;
    for (const auto& [cat, st] : byCat) {
        double pct = (st.total > 0) ? (static_cast<double>(st.done) * 100.0 / st.total) : 0.0;
        Color barCol = (pct >= 80.0) ? kGreen : ((pct >= 45.0) ? kAmber : kRed);

        std::wostringstream line;
        line << toWide(cat) << L" (" << st.done << L"/" << st.total << L" • " << formatPct(pct) << L")";
        g.DrawString(line.str().c_str(), -1, &bodyFont,
                     RectF(margin + 14.0f, cy, cardW - 28.0f, 18.0f), nullptr, &darkBrush);
        drawProgressBar(g, RectF(margin + 14.0f, cy + 22.0f, cardW - 28.0f, 10.0f), pct, barCol);
        cy += 46.0f;
    }

    y += catCardH + 14.0f;

    // Pending HIGH priority card
    std::vector<std::wstring> pendingHigh;
    for (const auto& item : state_.checklist) {
        if (!item.completed && item.priority == "HIGH") {
            pendingHigh.push_back(L"• " + toWide(item.task));
        }
    }

    float pH = 54.0f + (pendingHigh.empty() ? 26.0f : static_cast<float>(pendingHigh.size()) * 24.0f);
    RectF pCard(margin, y, cardW, pH);
    drawRoundedCard(g, pCard, 16.0f, kWhite, kCardBorder, true);

    SolidBrush redBrush(kRed);
    SolidBrush greenBrush(kGreen);
    g.DrawString(L"Pending High-Priority Tasks", -1, &hFont,
                 RectF(margin + 14.0f, y + 14.0f, cardW - 28.0f, 22.0f), nullptr, &redBrush);

    float py = y + 42.0f;
    if (pendingHigh.empty()) {
        g.DrawString(L"All HIGH-priority tasks are completed!", -1, &bodyFont,
                     RectF(margin + 14.0f, py, cardW - 28.0f, 22.0f), nullptr, &greenBrush);
    } else {
        for (const auto& t : pendingHigh) {
            g.DrawString(t.c_str(), -1, &bodyFont,
                         RectF(margin + 14.0f, py, cardW - 28.0f, 22.0f), nullptr, &mutedBrush);
            py += 24.0f;
        }
    }

    y += pH + 16.0f;
    float viewH = static_cast<float>(kClientHeight - kTopBarHeight - kBottomNavHeight);
    maxScrollY_ = std::max(0, static_cast<int>((y + scrollY_) - (kTopBarHeight + viewH)));
}

void FloodaGuiApp::drawContactsScreen(Graphics& g) {
    float y = static_cast<float>(kTopBarHeight + 14 - scrollY_);
    const float margin = 16.0f;
    const float cardW = static_cast<float>(kClientWidth) - 2 * margin;

    Font titleFont(L"Segoe UI", 10.5f, FontStyleBold, UnitPoint);
    Font numFont(L"Segoe UI", 13.0f, FontStyleBold, UnitPoint);
    Font bodyFont(L"Segoe UI", 9.0f, FontStyleRegular, UnitPoint);
    SolidBrush darkBrush(kTextDark);
    SolidBrush mutedBrush(kTextMuted);
    SolidBrush redBrush(kRed);
    StringFormat cFmt;
    cFmt.SetAlignment(StringAlignmentCenter);
    cFmt.SetLineAlignment(StringAlignmentCenter);

    for (const auto& c : state_.contacts) {
        std::wstring wWhen = toWide(c.whenToCall);
        float textW = cardW - 108.0f;
        float hWhen = measureTextHeight(g, wWhen, bodyFont, textW);
        float cardH = std::max(74.0f, 36.0f + hWhen + 14.0f);

        RectF card(margin, y, cardW, cardH);
        drawRoundedCard(g, card, 14.0f, kWhite, kCardBorder, true);

        RectF numPill(margin + 12.0f, y + (cardH - 42.0f) / 2.0f, 72.0f, 42.0f);
        drawRoundedCard(g, numPill, 12.0f, kSoftRed, Color(0, 0, 0, 0), false);
        g.DrawString(toWide(c.number).c_str(), -1, &numFont, numPill, &cFmt, &redBrush);

        std::wstring wSvc = toWide(c.service) + L" (" + toWide(c.scope) + L")";
        g.DrawString(wSvc.c_str(), -1, &titleFont,
                     RectF(margin + 96.0f, y + 10.0f, textW, 22.0f), nullptr, &darkBrush);
        g.DrawString(wWhen.c_str(), -1, &bodyFont,
                     RectF(margin + 96.0f, y + 34.0f, textW, hWhen + 4.0f), nullptr, &mutedBrush);

        y += cardH + 10.0f;
    }

    float viewH = static_cast<float>(kClientHeight - kTopBarHeight - kBottomNavHeight);
    maxScrollY_ = std::max(0, static_cast<int>((y + scrollY_) - (kTopBarHeight + viewH)));
}

void FloodaGuiApp::drawQuizScreen(Graphics& g) {
    float y = static_cast<float>(kTopBarHeight + 16 - scrollY_);
    const float margin = 16.0f;
    const float cardW = static_cast<float>(kClientWidth) - 2 * margin;

    Font hFont(L"Segoe UI", 11.5f, FontStyleBold, UnitPoint);
    Font bodyFont(L"Segoe UI", 9.5f, FontStyleRegular, UnitPoint);
    Font btnFont(L"Segoe UI", 11.0f, FontStyleBold, UnitPoint);
    SolidBrush darkBrush(kTextDark);
    SolidBrush mutedBrush(kTextMuted);
    SolidBrush blueBrush(kPrimaryBlue);
    SolidBrush whiteBrush(kWhite);
    StringFormat cFmt;
    cFmt.SetAlignment(StringAlignmentCenter);
    cFmt.SetLineAlignment(StringAlignmentCenter);

    if (quizFinished_) {
        int total = static_cast<int>(state_.quizQuestions.size());
        double pct = (total > 0) ? (static_cast<double>(quizCurrentScore_) * 100.0 / total) : 0.0;
        Color sCol = (pct >= 80.0) ? kGreen : ((pct >= 50.0) ? kAmber : kRed);

        RectF resCard(margin, y, cardW, 230.0f);
        drawRoundedCard(g, resCard, 18.0f, kWhite, kCardBorder, true);

        g.DrawString(L"Quiz Completed!", -1, &hFont,
                     RectF(margin + 16.0f, y + 20.0f, cardW - 32.0f, 26.0f), &cFmt, &blueBrush);

        Font scoreFont(L"Segoe UI", 26.0f, FontStyleBold, UnitPoint);
        SolidBrush sBrush(sCol);
        std::wostringstream ss;
        ss << quizCurrentScore_ << L" / " << total;
        g.DrawString(ss.str().c_str(), -1, &scoreFont,
                     RectF(margin + 16.0f, y + 56.0f, cardW - 32.0f, 44.0f), &cFmt, &sBrush);

        drawProgressBar(g, RectF(margin + 24.0f, y + 114.0f, cardW - 48.0f, 14.0f), pct, sCol);

        std::wostringstream bestSs;
        bestSs << L"Best Recorded Score: " << state_.bestQuizScore << L" / " << total;
        g.DrawString(bestSs.str().c_str(), -1, &bodyFont,
                     RectF(margin + 16.0f, y + 144.0f, cardW - 32.0f, 22.0f), &cFmt, &mutedBrush);

        std::wstring grade = (pct >= 80.0) ? L"Grade A: Disaster Ready!" :
                             ((pct >= 50.0) ? L"Grade B: Good Awareness" : L"Grade C: Review Safety Guides");
        g.DrawString(grade.c_str(), -1, &hFont,
                     RectF(margin + 16.0f, y + 176.0f, cardW - 32.0f, 24.0f), &cFmt, &darkBrush);

        y += 248.0f;
        RectF retryBtn(margin, y, cardW, 48.0f);
        drawRoundedCard(g, retryBtn, 14.0f, kPrimaryBlue, Color(0, 0, 0, 0), true);
        g.DrawString(L"Retake Flood Safety Quiz", -1, &btnFont, retryBtn, &cFmt, &whiteBrush);
        addHitRegion(retryBtn, ActionType::RestartQuiz);
        maxScrollY_ = 0;
        return;
    }

    const auto& q = state_.quizQuestions[static_cast<size_t>(quizIndex_)];
    int total = static_cast<int>(state_.quizQuestions.size());

    // Progress header
    std::wostringstream qHdr;
    qHdr << L"Question " << (quizIndex_ + 1) << L" of " << total
         << L"   •   Score: " << quizCurrentScore_;
    g.DrawString(qHdr.str().c_str(), -1, &hFont,
                 RectF(margin, y, cardW, 24.0f), nullptr, &blueBrush);
    y += 30.0f;

    std::wstring wQ = toWide(q.question);
    float hQ = measureTextHeight(g, wQ, hFont, cardW - 28.0f);
    RectF qCard(margin, y, cardW, hQ + 28.0f);
    drawRoundedCard(g, qCard, 16.0f, kWhite, kCardBorder, true);
    g.DrawString(wQ.c_str(), -1, &hFont,
                 RectF(margin + 14.0f, y + 14.0f, cardW - 28.0f, hQ + 6.0f), nullptr, &darkBrush);
    y += qCard.Height + 14.0f;

    const wchar_t labels[4] = { L'A', L'B', L'C', L'D' };
    for (int i = 0; i < static_cast<int>(q.options.size()); ++i) {
        std::wstring wOpt = std::wstring(1, labels[i]) + L".  " + toWide(q.options[static_cast<size_t>(i)]);
        float hOpt = measureTextHeight(g, wOpt, bodyFont, cardW - 32.0f);
        float optH = std::max(46.0f, hOpt + 20.0f);

        Color fill = kWhite, border = kCardBorder, txtCol = kTextDark;
        if (quizSelectedOption_ != -1) {
            if (i == q.correctIndex) {
                fill = kSoftGreen; border = kGreen; txtCol = kGreen;
            } else if (i == quizSelectedOption_) {
                fill = kSoftRed; border = kRed; txtCol = kRed;
            }
        }

        RectF optCard(margin, y, cardW, optH);
        drawRoundedCard(g, optCard, 12.0f, fill, border, true);
        SolidBrush optBrush(txtCol);
        StringFormat vFmt;
        vFmt.SetLineAlignment(StringAlignmentCenter);
        g.DrawString(wOpt.c_str(), -1, &bodyFont,
                     RectF(margin + 16.0f, y, cardW - 32.0f, optH), &vFmt, &optBrush);

        if (quizSelectedOption_ == -1) {
            addHitRegion(optCard, ActionType::SelectQuizOption, i);
        }
        y += optH + 10.0f;
    }

    if (quizSelectedOption_ != -1) {
        std::wstring wExp = toWide(q.explanation);
        float hExp = measureTextHeight(g, wExp, bodyFont, cardW - 28.0f);
        RectF expCard(margin, y, cardW, hExp + 24.0f);
        drawRoundedCard(g, expCard, 12.0f, kSoftBlue, Color(0, 0, 0, 0), false);
        SolidBrush deepBrush(kDeepBlue);
        g.DrawString(wExp.c_str(), -1, &bodyFont,
                     RectF(margin + 14.0f, y + 12.0f, cardW - 28.0f, hExp + 4.0f), nullptr, &deepBrush);
        y += expCard.Height + 14.0f;

        RectF nextBtn(margin, y, cardW, 48.0f);
        drawRoundedCard(g, nextBtn, 14.0f, kPrimaryBlue, Color(0, 0, 0, 0), true);
        const wchar_t* nextTxt = (quizIndex_ + 1 < total) ? L"Next Question  →" : L"View Final Score  →";
        g.DrawString(nextTxt, -1, &btnFont, nextBtn, &cFmt, &whiteBrush);
        addHitRegion(nextBtn, ActionType::NextQuizQuestion);
        y += 60.0f;
    }

    float viewH = static_cast<float>(kClientHeight - kTopBarHeight - kBottomNavHeight);
    maxScrollY_ = std::max(0, static_cast<int>((y + scrollY_) - (kTopBarHeight + viewH)));
}

void FloodaGuiApp::drawAboutScreen(Graphics& g) {
    float y = static_cast<float>(kTopBarHeight + 16 - scrollY_);
    const float margin = 16.0f;
    const float cardW = static_cast<float>(kClientWidth) - 2 * margin;

    RectF card(margin, y, cardW, 330.0f);
    drawRoundedCard(g, card, 18.0f, kWhite, kCardBorder, true);

    Font hFont(L"Segoe UI", 13.0f, FontStyleBold, UnitPoint);
    Font lblFont(L"Segoe UI", 9.0f, FontStyleBold, UnitPoint);
    Font valFont(L"Segoe UI", 10.0f, FontStyleRegular, UnitPoint);
    SolidBrush blueBrush(kPrimaryBlue);
    SolidBrush darkBrush(kTextDark);
    SolidBrush mutedBrush(kTextMuted);

    g.DrawString(L"Flooda — College Project", -1, &hFont,
                 RectF(margin + 16.0f, y + 18.0f, cardW - 32.0f, 26.0f), nullptr, &blueBrush);

    struct Row { const wchar_t* k; const wchar_t* v; };
    const Row rows[7] = {
        { L"Student Name",    L"BALAGOWTHAM G" },
        { L"Register Number", L"2526J0818" },
        { L"Department",      L"IT" },
        { L"Class",           L"II A" },
        { L"Domain",          L"Disaster Management" },
        { L"Topic",           L"Flood Preparation" },
        { L"Technology",      L"C++17, Win32 API & GDI+" }
    };

    float ry = y + 58.0f;
    for (const auto& r : rows) {
        g.DrawString(r.k, -1, &lblFont, RectF(margin + 16.0f, ry, 124.0f, 24.0f), nullptr, &mutedBrush);
        g.DrawString(r.v, -1, &valFont, RectF(margin + 144.0f, ry, cardW - 160.0f, 24.0f), nullptr, &darkBrush);
        ry += 36.0f;
    }

    y += 348.0f;
    RectF descCard(margin, y, cardW, 108.0f);
    drawRoundedCard(g, descCard, 16.0f, kSoftBlue, Color(0, 0, 0, 0), false);
    SolidBrush deepBrush(kDeepBlue);
    g.DrawString(L"Offline-first disaster readiness app built with pure C++17 and the native Windows Win32/GDI+ graphics stack. Zero external dependencies.",
                 -1, &valFont, RectF(margin + 16.0f, y + 16.0f, cardW - 32.0f, 76.0f), nullptr, &deepBrush);

    maxScrollY_ = 0;
}

} // namespace flooda::gui
