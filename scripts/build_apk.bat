@echo off
setlocal
cd /d "%~dp0..\frontend"

if not defined FLUTTER_ROOT set "FLUTTER_ROOT=C:\src\flutter"
if not defined ANDROID_SDK_ROOT set "ANDROID_SDK_ROOT=%LOCALAPPDATA%\Android\Sdk"

"%FLUTTER_ROOT%\bin\flutter.bat" pub get
if %errorlevel% neq 0 exit /b %errorlevel%

"%FLUTTER_ROOT%\bin\flutter.bat" build apk --release
if %errorlevel% neq 0 exit /b %errorlevel%

if not exist "..\release" mkdir "..\release"
copy /Y "build\app\outputs\flutter-apk\app-release.apk" "..\release\Flooda-v1.0.0.apk" >nul
echo [SUCCESS] Release APK copied to release\Flooda-v1.0.0.apk
exit /b 0
