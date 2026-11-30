// Sudoku solver using backtracking on a 2D array.
#pragma once

#include <array>
#include <optional>
#include <string>

namespace sudoku {

constexpr int kSize = 9;
using Grid = std::array<std::array<int, kSize>, kSize>;  // 0 means empty

enum class Result { Solved, Invalid, NoSolution, ManySolutions };

// Reads 81 cells. Digits 1-9 are values, '0' or '.' are empty; spaces,
// new lines and the drawing characters | - + are ignored.
std::optional<Grid> parse(const std::string& text);

// True when no row, column or 3x3 box repeats a number.
bool is_valid(const Grid& grid);

// Can `value` go in this empty cell without breaking a rule?
bool can_place(const Grid& grid, int row, int col, int value);

struct Solution {
    Result result;
    Grid grid;      // a solution when result is Solved or ManySolutions
    long guesses;   // numbers tried during the search
};

Solution solve(const Grid& puzzle);

std::string to_string(const Grid& grid);

}  // namespace sudoku
