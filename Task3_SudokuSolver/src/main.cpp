#include <chrono>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

#include "sudoku.hpp"

namespace {

std::string read_from_keyboard()
{
    std::cout << "Type the puzzle, one row per line (9 rows). Use 0 or . for empty cells.\n";
    std::string text;
    for (int row = 1; row <= sudoku::kSize;) {
        std::cout << "Row " << row << ": " << std::flush;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return "";
        }
        int cells = 0;
        bool valid = true;
        for (char c : line) {
            if ((c >= '0' && c <= '9') || c == '.') {
                ++cells;
            } else if (c != ' ' && c != '|' && c != '\r') {
                valid = false;
            }
        }
        if (!valid || cells != sudoku::kSize) {
            std::cout << "Each row needs exactly 9 cells.\n";
            continue;
        }
        text += line + "\n";
        ++row;
    }
    return text;
}

}  // namespace

int main(int argc, char** argv)
{
    std::string text;
    if (argc > 2) {
        std::cerr << "Usage: sudoku [puzzle-file]\n";
        return 2;
    }
    if (argc == 2) {
        std::ifstream file(argv[1]);
        if (!file) {
            std::cerr << "Cannot open " << argv[1] << "\n";
            return 2;
        }
        text.assign(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
    } else {
        text = read_from_keyboard();
    }

    const auto puzzle = sudoku::parse(text);
    if (!puzzle) {
        std::cerr << "The puzzle must have exactly 81 cells (digits or dots).\n";
        return 2;
    }
    std::cout << "\nPuzzle:\n" << sudoku::to_string(*puzzle);

    const auto start = std::chrono::steady_clock::now();
    const auto solution = sudoku::solve(*puzzle);
    const std::chrono::duration<double, std::milli> elapsed =
        std::chrono::steady_clock::now() - start;

    switch (solution.result) {
    case sudoku::Result::Invalid:
        std::cout << "This puzzle breaks the Sudoku rules.\n";
        return 1;
    case sudoku::Result::NoSolution:
        std::cout << "This puzzle has no solution.\n";
        return 1;
    case sudoku::Result::ManySolutions:
        std::cout << "This puzzle has more than one solution. One of them:\n";
        break;
    case sudoku::Result::Solved:
        std::cout << "Solution (unique):\n";
        break;
    }
    std::cout << sudoku::to_string(solution.grid) << "Numbers tried: " << solution.guesses
              << ", time: " << elapsed.count() << " ms\n";
    return 0;
}
