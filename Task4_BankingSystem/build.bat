@echo off
rem Build and test on Windows. Needs g++ (MinGW-w64) on PATH.
cd /d "%~dp0"
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 -Isrc src\main.cpp src\bank.cpp src\money.cpp src\storage.cpp -o bank.exe || exit /b 1
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 -Isrc tests\test_bank.cpp src\bank.cpp src\money.cpp src\storage.cpp -o test_runner.exe || exit /b 1
test_runner.exe || exit /b 1
echo Build finished. Run bank.exe
