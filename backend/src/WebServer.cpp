#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>

#include "WebServer.hpp"
#include "Features.hpp"
#include "FloodaData.hpp"
#include "FloodaNative.hpp"
#include "Storage.hpp"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>

namespace flooda::web {

namespace {

std::string htmlEscape(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        switch (c) {
            case '&':  out += "&amp;";  break;
            case '<':  out += "&lt;";   break;
            case '>':  out += "&gt;";   break;
            case '"':  out += "&quot;"; break;
            default:   out += c;        break;
        }
    }
    return out;
}

std::string urlDecode(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '+') {
            out += ' ';
        } else if (s[i] == '%' && i + 2 < s.size() &&
                   std::isxdigit(static_cast<unsigned char>(s[i + 1])) &&
                   std::isxdigit(static_cast<unsigned char>(s[i + 2]))) {
            int hexVal = std::stoi(s.substr(i + 1, 2), nullptr, 16);
            out += static_cast<char>(hexVal);
            i += 2;
        } else {
            out += s[i];
        }
    }
    return out;
}

std::map<std::string, std::string> parseQuery(const std::string& queryStr) {
    std::map<std::string, std::string> params;
    std::istringstream iss(queryStr);
    std::string pair;
    while (std::getline(iss, pair, '&')) {
        size_t eq = pair.find('=');
        if (eq != std::string::npos) {
            params[urlDecode(pair.substr(0, eq))] = urlDecode(pair.substr(eq + 1));
        } else if (!pair.empty()) {
            params[urlDecode(pair)] = "";
        }
    }
    return params;
}

int toIntOr(const std::map<std::string, std::string>& m, const std::string& key, int fallback) {
    auto it = m.find(key);
    if (it == m.end() || it->second.empty()) return fallback;
    try {
        return std::stoi(it->second);
    } catch (...) {
        return fallback;
    }
}

std::string fmtPct(double pct) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1) << pct;
    return oss.str();
}

} // namespace

FloodaWebServer::FloodaWebServer(AppState& state, int port)
    : state_(state), port_(port) {}

int FloodaWebServer::run() {
    WSADATA wsaData{};
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "[ERROR] WSAStartup failed.\n";
        return 1;
    }

    SOCKET listenSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSock == INVALID_SOCKET) {
        WSACleanup();
        return 1;
    }

    int opt = 1;
    setsockopt(listenSock, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&opt), sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    bool bound = false;
    for (int p = port_; p < port_ + 20; ++p) {
        addr.sin_port = htons(static_cast<u_short>(p));
        if (bind(listenSock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == 0) {
            port_ = p;
            bound = true;
            break;
        }
    }
    if (!bound) {
        closesocket(listenSock);
        WSACleanup();
        return 1;
    }

    if (listen(listenSock, SOMAXCONN) == SOCKET_ERROR) {
        closesocket(listenSock);
        WSACleanup();
        return 1;
    }

    std::cout << "Flooda Localhost Server running at http://localhost:" << port_ << "/\n";

    while (true) {
        SOCKET clientSock = accept(listenSock, nullptr, nullptr);
        if (clientSock == INVALID_SOCKET) continue;

        char buffer[8192];
        int received = recv(clientSock, buffer, sizeof(buffer) - 1, 0);
        if (received > 0) {
            buffer[received] = '\0';
            std::string resp = handleHttpRequest(std::string(buffer, static_cast<size_t>(received)));
            size_t totalSent = 0;
            while (totalSent < resp.size()) {
                int sent = send(clientSock, resp.data() + totalSent,
                                static_cast<int>(resp.size() - totalSent), 0);
                if (sent <= 0) break;
                totalSent += static_cast<size_t>(sent);
            }
        }
        closesocket(clientSock);
    }

    closesocket(listenSock);
    WSACleanup();
    return 0;
}

std::string FloodaWebServer::buildHtmlResponse(const std::string& body, const std::string& status) {
    std::ostringstream oss;
    oss << "HTTP/1.1 " << status << "\r\n"
        << "Content-Type: text/html; charset=utf-8\r\n"
        << "Content-Length: " << body.size() << "\r\n"
        << "Cache-Control: no-store\r\n"
        << "Connection: close\r\n\r\n"
        << body;
    return oss.str();
}

std::string FloodaWebServer::buildRedirectResponse(const std::string& location) {
    std::ostringstream oss;
    oss << "HTTP/1.1 302 Found\r\n"
        << "Location: " << location << "\r\n"
        << "Content-Length: 0\r\n"
        << "Connection: close\r\n\r\n";
    return oss.str();
}

std::string FloodaWebServer::handleHttpRequest(const std::string& rawRequest) {
    std::istringstream iss(rawRequest);
    std::string method, target;
    iss >> method >> target;
    if (target.empty()) target = "/";

    std::string path = target;
    std::string queryStr;
    size_t qPos = target.find('?');
    if (qPos != std::string::npos) {
        path = target.substr(0, qPos);
        queryStr = target.substr(qPos + 1);
    }
    auto params = parseQuery(queryStr);

    if (path == "/") return buildHtmlResponse(renderWelcome());
    if (path == "/dashboard") return buildHtmlResponse(renderDashboard());
    if (path == "/guidance") return buildHtmlResponse(renderGuidance(params.count("phase") ? params["phase"] : "all"));
    if (path == "/search") return buildHtmlResponse(renderSearch(params.count("q") ? params["q"] : ""));
    if (path == "/checklist") return buildHtmlResponse(renderChecklist());
    if (path == "/checklist/toggle") {
        int id = toIntOr(params, "id", -1);
        for (auto& item : state_.checklist) if (item.id == id) { item.completed = !item.completed; break; }
        storage::saveChecklistProgress(state_);
        return buildRedirectResponse("/checklist");
    }
    if (path == "/checklist/markall") {
        for (auto& item : state_.checklist) item.completed = true;
        storage::saveChecklistProgress(state_);
        return buildRedirectResponse("/checklist");
    }
    if (path == "/checklist/reset") {
        for (auto& item : state_.checklist) item.completed = false;
        storage::saveChecklistProgress(state_);
        return buildRedirectResponse("/checklist");
    }
    if (path == "/analytics") return buildHtmlResponse(renderAnalytics());
    if (path == "/contacts") return buildHtmlResponse(renderContacts());
    if (path == "/quiz") {
        return buildHtmlResponse(renderQuiz(
            toIntOr(params, "idx", 0),
            toIntOr(params, "sel", -1),
            toIntOr(params, "score", 0),
            toIntOr(params, "done", 0) != 0));
    }
    if (path == "/risk") return buildHtmlResponse(renderRiskAssessment(toIntOr(params, "mask", 0)));
    if (path == "/sos") {
        return buildHtmlResponse(renderSosGenerator(
            params.count("name") ? params["name"] : "",
            params.count("loc") ? params["loc"] : "",
            toIntOr(params, "assist", 0)));
    }
    if (path == "/supply") {
        return buildHtmlResponse(renderSupplyCalc(
            std::max(1, std::min(15, toIntOr(params, "p", 4))),
            std::max(1, std::min(7, toIntOr(params, "d", 3)))));
    }
    if (path == "/plan") {
        bool saved = false;
        if (params.count("save")) {
            state_.familyPlan.emergencyContact = params["contact"];
            state_.familyPlan.meetingPoint     = params["meeting"];
            state_.familyPlan.evacuationDest   = params["dest"];
            state_.familyPlan.medicalNote      = params["med"];
            saved = storage::saveFamilyPlan(state_);
        }
        return buildHtmlResponse(renderFamilyPlan(saved));
    }
    if (path == "/danger") return buildHtmlResponse(renderWaterDanger(std::max(0, std::min(3, toIntOr(params, "lvl", 0)))));
    if (path == "/decision") return buildHtmlResponse(renderDecisionAssistant(std::max(0, std::min(5, toIntOr(params, "s", 0)))));
    if (path == "/about") return buildHtmlResponse(renderAbout());

    return buildHtmlResponse(renderDashboard());
}

std::string FloodaWebServer::renderLayout(const std::string& title,
                                          const std::string& activeTab,
                                          const std::string& contentHtml) {
    std::ostringstream html;
    html << "<!DOCTYPE html><html lang='en'><head><meta charset='UTF-8'>"
         << "<meta name='viewport' content='width=device-width,initial-scale=1'>"
         << "<title>" << htmlEscape(title) << " - Flooda</title>"
         << "<style>"
         << "*{box-sizing:border-box;margin:0;padding:0;font-family:-apple-system,BlinkMacSystemFont,'SF Pro Display','Segoe UI',system-ui,sans-serif;}"
         << "body{background:radial-gradient(circle at top,#dbeafe,#eff6ff 55%,#e2e8f0);min-height:100vh;display:flex;justify-content:center;align-items:center;padding:24px;color:#0f172a;}"
         << ".iphone-17pm{position:relative;width:424px;padding:12px;background:linear-gradient(145deg,#3f3f46,#18181b 50%,#09090b);border-radius:56px;box-shadow:0 34px 80px rgba(9,9,11,.48),inset 0 0 0 2px #71717a,inset 0 0 0 4px #18181b;}"
         << ".ip-btn-l{position:absolute;left:-4px;width:4px;background:linear-gradient(180deg,#a1a1aa,#52525b);border-radius:3px 0 0 3px;}"
         << ".ip-action{top:118px;height:28px;} .ip-vol-up{top:164px;height:50px;} .ip-vol-dn{top:224px;height:50px;}"
         << ".ip-btn-r{position:absolute;right:-4px;width:4px;background:linear-gradient(180deg,#a1a1aa,#52525b);border-radius:0 3px 3px 0;}"
         << ".ip-power{top:186px;height:74px;} .ip-cam-ctrl{top:490px;height:46px;background:linear-gradient(180deg,#71717a,#3f3f46);}"
         << ".phone{width:400px;height:800px;background:#f4f8ff;border-radius:44px;display:flex;flex-direction:column;overflow:hidden;position:relative;}"
         << ".ios-statusbar{background:#09357a;color:#fff;padding:12px 24px 8px;display:flex;align-items:center;justify-content:space-between;font-size:12px;font-weight:700;position:relative;flex-shrink:0;}"
         << ".ios-statusbar.light{background:#0f172a;}"
         << ".dynamic-island{position:absolute;left:50%;top:9px;transform:translateX(-50%);width:116px;height:30px;border-radius:99px;background:#000;display:flex;align-items:center;justify-content:flex-end;padding-right:10px;}"
         << ".di-lens{width:11px;height:11px;border-radius:50%;background:radial-gradient(circle at 35% 35%,#38bdf8,#1e3a8a 45%,#020617 75%);border:1.5px solid #1e293b;}"
         << ".status-icons{display:flex;align-items:center;gap:6px;font-size:11px;font-weight:700;}"
         << ".batt-body{width:22px;height:11px;border:1.5px solid rgba(255,255,255,.85);border-radius:3.5px;padding:1.5px;display:flex;align-items:center;position:relative;}"
         << ".batt-fill{width:88%;height:100%;background:#4ade80;border-radius:1.5px;}"
         << ".ios-home-bar{background:#fff;padding:6px 0 9px;display:flex;justify-content:center;align-items:center;flex-shrink:0;}"
         << ".ios-home-bar.welcome-g{background:#f4f8ff;}"
         << ".home-pill{width:132px;height:4.5px;border-radius:99px;background:#0f172a;opacity:.82;}"
         << ".topbar{background:linear-gradient(135deg,#0d47a1,#1976d2);color:#fff;padding:10px 18px 13px;display:flex;align-items:center;justify-content:space-between;flex-shrink:0;}"
         << ".topbar h1{font-size:17px;font-weight:700;}"
         << ".iconbtn{width:34px;height:34px;border-radius:10px;background:rgba(255,255,255,.18);color:#fff;text-decoration:none;display:flex;align-items:center;justify-content:center;font-weight:700;font-size:14px;}"
         << ".content{flex:1;overflow-y:auto;padding:14px 16px;display:flex;flex-direction:column;gap:12px;}"
         << ".card{background:#fff;border:1px solid #d6e4f5;border-radius:16px;padding:14px;box-shadow:0 4px 12px rgba(13,71,161,.06);}"
         << ".grid{display:grid;grid-template-columns:1fr 1fr;gap:12px;}"
         << ".tile{background:#fff;border:1px solid #d6e4f5;border-radius:16px;padding:14px;text-decoration:none;color:#0f172a;display:flex;flex-direction:column;gap:6px;box-shadow:0 4px 10px rgba(13,71,161,.05);}"
         << ".tile:hover{border-color:#1976d2;}"
         << ".pill{display:inline-block;padding:3px 9px;border-radius:8px;font-size:11px;font-weight:700;width:fit-content;}"
         << ".p-blue{background:#e3f2fd;color:#1976d2;} .p-green{background:#dcfce7;color:#16a34a;} .p-red{background:#fee2e2;color:#dc2626;} .p-amber{background:#fef3c7;color:#d97706;}"
         << ".bar-bg{width:100%;height:11px;background:#e3f2fd;border-radius:99px;overflow:hidden;margin:8px 0;}"
         << ".bar-fill{height:100%;border-radius:99px;}"
         << ".btn{display:inline-block;text-align:center;text-decoration:none;padding:11px 14px;border-radius:12px;font-weight:700;font-size:14px;border:none;cursor:pointer;}"
         << ".btn-primary{background:#1976d2;color:#fff;width:100%;} .btn-green{background:#dcfce7;color:#16a34a;} .btn-red{background:#fee2e2;color:#dc2626;}"
         << ".tabs{display:grid;grid-template-columns:repeat(4,1fr);gap:6px;}"
         << ".tab{text-align:center;text-decoration:none;padding:8px 4px;border-radius:10px;font-size:12px;font-weight:700;background:#fff;border:1px solid #d6e4f5;color:#0f172a;}"
         << ".tab.active{background:#1976d2;color:#fff;border-color:#1976d2;}"
         << ".exbox{background:#e3f2fd;color:#0d47a1;padding:9px 11px;border-radius:10px;font-size:12.5px;margin-top:8px;line-height:1.4;}"
         << ".nav{background:#fff;border-top:1px solid #d6e4f5;display:grid;grid-template-columns:repeat(5,1fr);padding:8px 4px 4px;flex-shrink:0;}"
         << ".nav a{text-decoration:none;display:flex;flex-direction:column;align-items:center;gap:3px;font-size:11px;font-weight:700;color:#5a6c82;}"
         << ".nav .nb{width:54px;height:28px;border-radius:14px;display:flex;align-items:center;justify-content:center;color:#5a6c82;font-size:14px;}"
         << ".nav a.active{color:#0d47a1;} .nav a.active .nb{background:#e3f2fd;color:#0d47a1;}"
         << ".nav a.sos{color:#dc2626;} .nav a.sos .nb{color:#dc2626;}"
         << ".m3-fab{position:absolute;right:18px;bottom:92px;width:54px;height:54px;border-radius:16px;background:#0d47a1;color:#fff;text-decoration:none;display:flex;align-items:center;justify-content:center;font-weight:800;font-size:12px;box-shadow:0 8px 20px rgba(13,71,161,.38);z-index:5;}"
         << ".muted{color:#5a6c82;font-size:12.5px;line-height:1.4;}"
         << "input[type=text]{width:100%;padding:10px 12px;border:1.5px solid #1976d2;border-radius:12px;font-size:14px;outline:none;}"
         << "</style></head><body><div class='iphone-17pm'>"
         << "<div class='ip-btn-l ip-action'></div><div class='ip-btn-l ip-vol-up'></div><div class='ip-btn-l ip-vol-dn'></div>"
         << "<div class='ip-btn-r ip-power'></div><div class='ip-btn-r ip-cam-ctrl'></div>"
         << "<div class='phone'><div class='ios-statusbar" << (activeTab == "welcome" ? " light" : "") << "'>"
         << "<span>6:00</span><div class='dynamic-island'><span class='di-lens'></span></div>"
         << "<span class='status-icons'><span>5G</span><span>Wi-Fi</span><span class='batt-body'><span class='batt-fill'></span></span></span></div>";

    if (activeTab != "welcome") {
        html << "<div class='topbar'>"
             << (activeTab == "dashboard" ? "<a class='iconbtn' href='/'>⌂</a>" : "<a class='iconbtn' href='/dashboard'>←</a>")
             << "<h1>" << htmlEscape(title) << "</h1><a class='iconbtn' href='/about'>i</a></div>";
    }
    html << "<div class='content'>" << contentHtml << "</div>";
    if (activeTab != "welcome") {
        auto cls = [&](const std::string& t, bool isSos = false) {
            if (activeTab == t) return std::string("active");
            return isSos ? std::string("sos") : std::string("");
        };
        html << "<a class='m3-fab' href='/sos'>SOS</a>"
             << "<div class='nav'>"
             << "<a class='" << cls("dashboard") << "' href='/dashboard'><span class='nb'>⌂</span>Home</a>"
             << "<a class='" << cls("guidance")  << "' href='/guidance'><span class='nb'>☰</span>Guides</a>"
             << "<a class='" << cls("checklist") << "' href='/checklist'><span class='nb'>☑</span>Tasks</a>"
             << "<a class='" << cls("quiz")      << "' href='/quiz'><span class='nb'>?</span>Quiz</a>"
             << "<a class='" << cls("contacts", true) << "' href='/contacts'><span class='nb'>!</span>SOS</a>"
             << "</div>";
    }
    html << "<div class='ios-home-bar" << (activeTab == "welcome" ? " welcome-g" : "")
         << "'><span class='home-pill'></span></div></div></div></body></html>";
    return html.str();
}

std::string FloodaWebServer::renderWelcome() {
    double pct = flooda_calc_readiness_pct(features::countCompleted(state_.checklist),
                                           static_cast<int>(state_.checklist.size()));
    std::ostringstream c;
    c << "<div style='background:linear-gradient(135deg,#0d47a1,#2196f3);color:#fff;border-radius:22px;padding:34px 20px;text-align:center;margin-top:8px;'>"
      << "<div style='width:72px;height:72px;background:#fff;color:#1976d2;border-radius:22px;margin:0 auto 14px;display:flex;align-items:center;justify-content:center;font-size:32px;font-weight:800;'>F</div>"
      << "<h1 style='font-size:30px;'>FLOODA</h1><p style='opacity:.92;font-size:13px;margin-top:6px;'>Disaster Management • Flood Preparation</p></div>"
      << "<div class='card' style='text-align:center;'><span class='pill p-blue'>LOCALHOST PREVIEW</span>"
      << "<h3 style='margin-top:10px;'>BALAGOWTHAM G</h3><p class='muted'>Department: IT &nbsp;|&nbsp; Class: II A</p></div>"
      << "<div class='card' style='text-align:center;'><p class='muted'>Current Readiness: <b>" << fmtPct(pct) << "%</b></p></div>"
      << "<a class='btn btn-primary' style='padding:15px;' href='/dashboard'>Open Flooda Dashboard →</a>";
    return renderLayout("Welcome", "welcome", c.str());
}

std::string FloodaWebServer::renderDashboard() {
    int done = features::countCompleted(state_.checklist);
    int total = static_cast<int>(state_.checklist.size());
    double pct = flooda_calc_readiness_pct(done, total);
    std::string barCol = (pct >= 80.0) ? "#16a34a" : ((pct >= 45.0) ? "#d97706" : "#dc2626");

    std::ostringstream c;
    c << "<div class='card'><strong>Family Flood Readiness: " << fmtPct(pct) << "%</strong>"
      << "<div class='bar-bg'><div class='bar-fill' style='width:" << fmtPct(pct) << "%;background:" << barCol << ";'></div></div>"
      << "<p class='muted'>" << done << " of " << total << " tasks done</p></div>"
      << "<a class='card' href='/search' style='text-decoration:none;display:flex;justify-content:space-between;'>"
      << "<span class='muted'>Search flood safety guides...</span><strong style='color:#1976d2;'>→</strong></a>"
      << "<div class='grid'>"
      << "<a class='tile' href='/guidance'><span class='pill p-blue'>GUIDE</span><strong>Safety Protocols</strong><span class='muted'>Before / During / After</span></a>"
      << "<a class='tile' href='/checklist'><span class='pill p-green'>TASKS</span><strong>Prep Checklist</strong><span class='muted'>15 Auto-saved items</span></a>"
      << "<a class='tile' href='/analytics'><span class='pill p-blue'>STATS</span><strong>Readiness Report</strong><span class='muted'>Category breakdown</span></a>"
      << "<a class='tile' href='/contacts'><span class='pill p-red'>SOS</span><strong>India Helplines</strong><span class='muted'>112, 1078, 1070, 108</span></a>"
      << "<a class='tile' href='/quiz'><span class='pill p-amber'>QUIZ</span><strong>Safety Quiz</strong><span class='muted'>10 Questions + Score</span></a>"
      << "<a class='tile' href='/risk'><span class='pill p-amber'>RISK</span><strong>Flood Risk Check</strong><span class='muted'>Indicative self-check</span></a>"
      << "<a class='tile' href='/sos'><span class='pill p-red'>MSG</span><strong>One-Touch SOS</strong><span class='muted'>Generate &amp; copy SMS</span></a>"
      << "<a class='tile' href='/supply'><span class='pill p-green'>KIT</span><strong>Supply Calculator</strong><span class='muted'>Water, food &amp; gear</span></a>"
      << "<a class='tile' href='/plan'><span class='pill p-blue'>PLAN</span><strong>Family Safety Plan</strong><span class='muted'>Contacts &amp; shelter</span></a>"
      << "<a class='tile' href='/danger'><span class='pill p-blue'>DEPTH</span><strong>Water Danger</strong><span class='muted'>Visual level warnings</span></a>"
      << "<a class='tile' href='/decision'><span class='pill p-blue'>SMART</span><strong>Decision Helper</strong><span class='muted'>Situation guidance</span></a>"
      << "<a class='tile' href='/about'><span class='pill p-blue'>INFO</span><strong>About Project</strong><span class='muted'>BALAGOWTHAM G</span></a>"
      << "</div>";
    return renderLayout("Flooda", "dashboard", c.str());
}

std::string FloodaWebServer::renderGuidance(const std::string& phaseFilter) {
    std::ostringstream c;
    auto tabCls = [&](const std::string& p) { return (phaseFilter == p) ? "tab active" : "tab"; };
    c << "<div class='tabs'>"
      << "<a class='" << tabCls("all")    << "' href='/guidance?phase=all'>All</a>"
      << "<a class='" << tabCls("before") << "' href='/guidance?phase=before'>Before</a>"
      << "<a class='" << tabCls("during") << "' href='/guidance?phase=during'>During</a>"
      << "<a class='" << tabCls("after")  << "' href='/guidance?phase=after'>After</a></div>";

    for (const auto& tip : state_.safetyTips) {
        if ((phaseFilter == "before" && tip.phase != FloodPhase::Before) ||
            (phaseFilter == "during" && tip.phase != FloodPhase::During) ||
            (phaseFilter == "after"  && tip.phase != FloodPhase::After)) continue;
        c << "<div class='card'><strong>" << htmlEscape(tip.title) << "</strong>"
          << "<p class='muted' style='margin-top:6px;'>" << htmlEscape(tip.guidance) << "</p>"
          << "<div class='exbox'><b>Example:</b> " << htmlEscape(tip.practicalExample) << "</div></div>";
    }
    return renderLayout("Safety Guidance", "guidance", c.str());
}

std::string FloodaWebServer::renderSearch(const std::string& query) {
    std::ostringstream c;
    c << "<form class='card' method='GET' action='/search' style='display:flex;gap:8px;'>"
      << "<input type='text' name='q' value='" << htmlEscape(query) << "' placeholder='Search: water, power, ndrf...'>"
      << "<button class='btn btn-primary' style='width:auto;' type='submit'>Go</button></form>";
    if (!query.empty()) {
        for (const auto* tip : features::searchSafetyTips(state_.safetyTips, query)) {
            c << "<div class='card'><strong>" << htmlEscape(tip->title) << "</strong>"
              << "<p class='muted' style='margin-top:6px;'>" << htmlEscape(tip->guidance) << "</p>"
              << "<div class='exbox'><b>Example:</b> " << htmlEscape(tip->practicalExample) << "</div></div>";
        }
    }
    return renderLayout("Search Safety Info", "search", c.str());
}

std::string FloodaWebServer::renderChecklist() {
    int done = features::countCompleted(state_.checklist);
    int total = static_cast<int>(state_.checklist.size());
    double pct = flooda_calc_readiness_pct(done, total);
    std::ostringstream c;
    c << "<div class='card'><strong>Preparedness: " << done << "/" << total << " (" << fmtPct(pct) << "%)</strong>"
      << "<div class='bar-bg'><div class='bar-fill' style='width:" << fmtPct(pct) << "%;background:#1976d2;'></div></div>"
      << "<div class='grid'><a class='btn btn-green' href='/checklist/markall'>Mark All</a>"
      << "<a class='btn btn-red' href='/checklist/reset'>Reset</a></div></div>";
    for (const auto& item : state_.checklist) {
        c << "<a class='card' href='/checklist/toggle?id=" << item.id << "' style='text-decoration:none;color:inherit;'>"
          << "<b>" << (item.completed ? "[✓] " : "[ ] ") << "</b>" << htmlEscape(item.task) << "</a>";
    }
    return renderLayout("Prep Checklist", "checklist", c.str());
}

std::string FloodaWebServer::renderAnalytics() {
    std::map<std::string, std::pair<int, int>> byCat;
    for (const auto& item : state_.checklist) {
        byCat[item.category].second++;
        if (item.completed) byCat[item.category].first++;
    }
    std::ostringstream c;
    c << "<div class='card'><strong>Category Readiness Breakdown</strong>";
    for (const auto& [cat, st] : byCat) {
        double pct = flooda_calc_readiness_pct(st.first, st.second);
        c << "<div style='margin-top:8px;'><span class='muted'>" << htmlEscape(cat) << ": " << st.first << "/" << st.second << "</span>"
          << "<div class='bar-bg'><div class='bar-fill' style='width:" << fmtPct(pct) << "%;background:#1976d2;'></div></div></div>";
    }
    c << "</div>";
    return renderLayout("Readiness Report", "analytics", c.str());
}

std::string FloodaWebServer::renderContacts() {
    std::ostringstream c;
    for (const auto& ct : state_.contacts) {
        c << "<div class='card' style='display:flex;gap:12px;align-items:center;'>"
          << "<div style='min-width:62px;height:40px;border-radius:10px;background:#fee2e2;color:#dc2626;display:flex;align-items:center;justify-content:center;font-weight:800;'>"
          << htmlEscape(ct.number) << "</div><div><strong>" << htmlEscape(ct.service) << "</strong><p class='muted'>"
          << htmlEscape(ct.whenToCall) << "</p></div></div>";
    }
    return renderLayout("Emergency Helplines", "contacts", c.str());
}

std::string FloodaWebServer::renderQuiz(int qIndex, int selectedOpt, int score, bool finished) {
    int total = static_cast<int>(state_.quizQuestions.size());
    std::ostringstream c;
    if (finished || qIndex >= total) {
        state_.lastQuizScore = score;
        if (score > state_.bestQuizScore) state_.bestQuizScore = score;
        storage::saveQuizHistory(state_);
        c << "<div class='card' style='text-align:center;'><h2>Score: " << score << " / " << total << "</h2>"
          << "<p class='muted' style='margin-top:8px;'>Best: " << state_.bestQuizScore << "/" << total << "</p></div>"
          << "<a class='btn btn-primary' href='/quiz?idx=0&score=0&sel=-1&done=0'>Retake Quiz</a>";
        return renderLayout("Flood Safety Quiz", "quiz", c.str());
    }
    const auto& q = state_.quizQuestions[static_cast<size_t>(std::max(0, qIndex))];
    int nextScore = (selectedOpt != -1 && selectedOpt == q.correctIndex) ? score + 1 : score;
    c << "<div class='card'><strong>Q" << (qIndex + 1) << ": " << htmlEscape(q.question) << "</strong></div>";
    for (int i = 0; i < static_cast<int>(q.options.size()); ++i) {
        std::string href = (selectedOpt == -1) ? ("/quiz?idx=" + std::to_string(qIndex) + "&score=" + std::to_string(score) + "&sel=" + std::to_string(i)) : "#";
        c << "<a class='card' href='" << href << "' style='text-decoration:none;color:inherit;'>" << htmlEscape(q.options[static_cast<size_t>(i)]) << "</a>";
    }
    if (selectedOpt != -1) {
        c << "<div class='exbox'>" << htmlEscape(q.explanation) << "</div>"
          << "<a class='btn btn-primary' href='/quiz?idx=" << (qIndex + 1) << "&score=" << nextScore << "&done=" << (qIndex + 1 >= total ? 1 : 0) << "'>Next →</a>";
    }
    return renderLayout("Flood Safety Quiz", "quiz", c.str());
}

std::string FloodaWebServer::renderRiskAssessment(int mask) {
    int q[5] = { (mask & 1) ? 1 : 0, (mask & 2) ? 1 : 0, (mask & 4) ? 1 : 0, (mask & 8) ? 1 : 0, (mask & 16) ? 1 : 0 };
    int lvl = flooda_assess_risk(q[0], q[1], q[2], q[3], q[4]);
    const char* labels[3] = { "LOW INDICATIVE RISK", "MODERATE INDICATIVE RISK", "HIGH INDICATIVE RISK" };
    const char* qs[5] = {
        "Near river/lake/low-lying area?",
        "Ground floor flooded previously?",
        "Local drains overflow in heavy rain?",
        "Utilities/IDs NOT elevated?",
        "No 72-hour Go-Bag ready?"
    };
    std::ostringstream c;
    c << "<div class='exbox'>Educational Self-Check Only — Not an official flood forecast.</div>"
      << "<div class='card' style='text-align:center;'><strong>" << labels[lvl] << "</strong></div>";
    for (int i = 0; i < 5; ++i) {
        int nextMask = mask ^ (1 << i);
        c << "<a class='card' href='/risk?mask=" << nextMask << "' style='text-decoration:none;color:inherit;'>"
          << (q[i] ? "[YES] " : "[NO] ") << qs[i] << "</a>";
    }
    return renderLayout("Risk Assessment", "risk", c.str());
}

std::string FloodaWebServer::renderSosGenerator(const std::string& name, const std::string& loc, int assist) {
    const char* assists[4] = { "Boat Rescue", "Medical Aid", "Food & Clean Water", "Trapped Indoors" };
    std::string nm = name.empty() ? "Resident" : name;
    std::string lc = loc.empty() ? "Location not specified" : loc;
    std::string msg = "FLOOD SOS: I am " + nm + " at " + lc + ". Need: " + assists[assist % 4] + ". Call 112 / NDRF 1078.";
    std::ostringstream c;
    c << "<form class='card' method='GET' action='/sos' style='display:flex;flex-direction:column;gap:8px;'>"
      << "<input type='text' name='name' value='" << htmlEscape(name) << "' placeholder='Your Name'>"
      << "<input type='text' name='loc' value='" << htmlEscape(loc) << "' placeholder='Manual Location'>"
      << "<button class='btn btn-primary' type='submit'>Generate SOS Message</button></form>"
      << "<div class='card' style='background:#fee2e2;color:#991b1b;'><b>" << htmlEscape(msg) << "</b></div>";
    return renderLayout("One-Touch SOS", "sos", c.str());
}

std::string FloodaWebServer::renderSupplyCalc(int people, int days) {
    int water = flooda_calc_water_liters(people, days);
    double food = flooda_calc_food_tenths_kg(people, days) / 10.0;
    std::ostringstream c;
    c << "<div class='card'><strong>Family: " << people << " | Days: " << days << "</strong>"
      << "<div class='grid' style='margin-top:8px;'>"
      << "<a class='btn btn-green' href='/supply?p=" << std::min(15, people + 1) << "&d=" << days << "'>+ Person</a>"
      << "<a class='btn btn-green' href='/supply?p=" << people << "&d=" << std::min(7, days + 1) << "'>+ Day</a></div></div>"
      << "<div class='card'><strong>Drinking Water:</strong> " << water << " Liters<br>"
      << "<strong>Dry Food:</strong> " << std::fixed << std::setprecision(1) << food << " kg<br>"
      << "<strong>ORS Packets:</strong> " << (2 * people * days) << "</div>";
    return renderLayout("Supply Calculator", "supply", c.str());
}

std::string FloodaWebServer::renderFamilyPlan(bool saved) {
    std::ostringstream c;
    if (saved) c << "<div class='card' style='background:#dcfce7;color:#166534;'>Family Safety Plan saved locally!</div>";
    c << "<form class='card' method='GET' action='/plan' style='display:flex;flex-direction:column;gap:8px;'>"
      << "<input type='hidden' name='save' value='1'>"
      << "<input type='text' name='contact' value='" << htmlEscape(state_.familyPlan.emergencyContact) << "' placeholder='Emergency Contact'>"
      << "<input type='text' name='meeting' value='" << htmlEscape(state_.familyPlan.meetingPoint) << "' placeholder='Meeting Point'>"
      << "<input type='text' name='dest' value='" << htmlEscape(state_.familyPlan.evacuationDest) << "' placeholder='Evacuation Destination'>"
      << "<input type='text' name='med' value='" << htmlEscape(state_.familyPlan.medicalNote) << "' placeholder='Medical Notes'>"
      << "<button class='btn btn-primary' type='submit'>Save Plan</button></form>";
    return renderLayout("Family Safety Plan", "plan", c.str());
}

std::string FloodaWebServer::renderWaterDanger(int level) {
    const char* lbls[4] = { "15 cm", "30 cm", "60 cm", "120+ cm" };
    const char* wrn[4] = {
        "Can knock an adult off their feet and hides open manholes.",
        "Most passenger cars lose traction and begin floating.",
        "Sweeps away SUVs/trucks. Never walk or drive through moving water!",
        "Life-threatening depth! Move to roof/upper floor and signal 112 / 1078."
    };
    std::ostringstream c;
    c << "<div class='tabs'>";
    for (int i = 0; i < 4; ++i) {
        c << "<a class='" << (level == i ? "tab active" : "tab") << "' href='/danger?lvl=" << i << "'>" << lbls[i] << "</a>";
    }
    c << "</div><div class='card'><strong>" << lbls[level] << "</strong><p class='muted' style='margin-top:6px;'>" << wrn[level] << "</p></div>";
    return renderLayout("Water Danger", "danger", c.str());
}

std::string FloodaWebServer::renderDecisionAssistant(int situation) {
    const char* sits[6] = { "Water entering", "Trapped upstairs", "Flooded road", "Downed wire", "Water receded", "Rain alert" };
    std::ostringstream c;
    c << "<div class='grid'>";
    for (int i = 0; i < 6; ++i) {
        c << "<a class='tab" << (situation == i ? " active" : "") << "' href='/decision?s=" << i << "'>" << sits[i] << "</a>";
    }
    c << "</div><div class='card'><strong>DO THIS NOW:</strong><pre style='white-space:pre-wrap;margin-top:6px;font-family:inherit;'>"
      << htmlEscape(flooda_decision_guidance(situation)) << "</pre></div>";
    return renderLayout("Decision Assistant", "decision", c.str());
}

std::string FloodaWebServer::renderAbout() {
    std::ostringstream c;
    c << "<div class='card'><h3>Flooda — Disaster Management</h3>"
      << "<p class='muted' style='margin-top:6px;'><b>Developer:</b> BALAGOWTHAM G<br><b>Department:</b> IT (II A)<br>"
      << "<b>Mode:</b> Localhost Preview (C++17 + WinSock2)</p></div>";
    return renderLayout("About", "about", c.str());
}

} // namespace flooda::web
