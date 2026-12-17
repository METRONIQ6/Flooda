STEP@echo off
setlocal
cd /d "%~dp0"

call "%~dp0build.bat"
if %errorlevel% neq 0 (
    pause
    exit /b %errorlevel%
)

echo.
echo Launching Flooda GUI...
start "" "%~dp0bin\Flooda.exe"
exit /b 0
