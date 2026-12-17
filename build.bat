@echo off
setlocal
cd /d "%~dp0"

if not exist "bin" mkdir "bin"
if not exist "data" mkdir "data"

echo ==================================================
echo   Building Flooda GUI (C++17 - Win32 API and GDI+)
echo ==================================================

g++ -std=c++17 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0601 -Wall -Wextra -Wpedantic -O2 -Iinclude ^
    src\win_main.cpp ^
    src\Win32App.cpp ^
    src\FloodaData.cpp ^
    src\TerminalUI.cpp ^
    src\Storage.cpp ^
    src\Features.cpp ^
    -lgdi32 -lgdiplus -lcomctl32 -mwindows ^
    -o bin\Flooda.exe

if %errorlevel% neq 0 (
    echo.
    echo [ERROR] Build failed! Check compiler messages above.
    exit /b %errorlevel%
)

echo.
echo [SUCCESS] Built bin\Flooda.exe (Win32 Mobile-Style GUI)
exit /b 0
