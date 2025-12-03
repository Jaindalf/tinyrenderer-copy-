

@echo off
REM Compile main.cpp and tgaimage.cpp into main.exe using g++
C:\MinGW\bin\g++.exe rasterization.cpp tgaimage.cpp -o rasterization.exe -std=c++17 -O2 -Wall

REM Check if compilation succeeded
if %errorlevel% neq 0 (
    echo.
    echo ❌ Compilation failed!
    pause
    exit /b %errorlevel%
)

REM Run the compiled executable
echo.
echo ✅ Running program...
rasterization.exe

REM Keep window open so you can see output
echo.
pause
