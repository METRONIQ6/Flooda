@echo off
setlocal
cd /d "%~dp0.."

echo [1/3] Running C++17 Backend Tests...
g++ -std=c++17 -Wall -Wextra -Wpedantic -Ibackend\include ^
    backend\tests\test_flooda.cpp ^
    backend\src\FloodaNative.cpp ^
    backend\src\FloodaData.cpp ^
    backend\src\TerminalUI.cpp ^
    backend\src\Storage.cpp ^
    backend\src\Features.cpp ^
    -o "%TEMP%\test_flooda.exe"
if %errorlevel% neq 0 exit /b %errorlevel%
"%TEMP%\test_flooda.exe"
if %errorlevel% neq 0 exit /b %errorlevel%

echo [2/3] Running Flutter Analyze...
cd frontend
call C:\src\flutter\bin\flutter.bat analyze
if %errorlevel% neq 0 exit /b %errorlevel%

echo [3/3] Running Flutter Tests...
call C:\src\flutter\bin\flutter.bat test
exit /b %errorlevel%
