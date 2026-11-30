@echo off
rem Build and test on Windows. Needs g++ (MinGW-w64) on PATH.
cd /d "%~dp0"
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 -Isrc src\main.cpp src\gpa.cpp -o cgpa.exe || exit /b 1
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 -Isrc tests\test_gpa.cpp src\gpa.cpp -o test_runner.exe || exit /b 1
test_runner.exe || exit /b 1
echo Build finished. Run cgpa.exe
