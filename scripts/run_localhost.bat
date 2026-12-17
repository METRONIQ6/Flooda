@echo off
setlocal
cd /d "%~dp0.."

if not exist "release" mkdir "release"

echo ==================================================
echo   Building Flooda Localhost Server (C++17 WinSock2)
echo ==================================================

g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 -Ibackend\include ^
    backend\src\web_main.cpp ^
    backend\src\WebServer.cpp ^
    backend\src\FloodaData.cpp ^
    backend\src\TerminalUI.cpp ^
    backend\src\Storage.cpp ^
    backend\src\Features.cpp ^
    backend\src\FloodaNative.cpp ^
    -lws2_32 ^
    -o "%TEMP%\FloodaWeb.exe"

if %errorlevel% neq 0 (
    echo [ERROR] Localhost server build failed!
    pause
    exit /b %errorlevel%
)

echo Starting Flooda Localhost Server at http://localhost:8090/
start "Flooda Localhost Server" "%TEMP%\FloodaWeb.exe"
timeout /t 1 /nobreak >nul
start "" "http://localhost:8090/"
exit /b 0
