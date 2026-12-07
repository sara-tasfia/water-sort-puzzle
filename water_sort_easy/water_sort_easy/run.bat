@echo off
REM Windows: double-click this file to build and run the program
cd /d "%~dp0"
g++ -std=c++17 src\water_sort.cpp -o water_sort.exe
if errorlevel 1 (
    echo.
    echo Compile error. Check that MinGW / g++ is installed.
    pause
    exit /b 1
)
water_sort.exe
pause
