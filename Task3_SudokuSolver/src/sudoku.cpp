#include "sudoku.hpp"

#include <cctype>

namespace sudoku {
namespace {

// Finds the empty cell with the fewest possible numbers. This is the same
// backtracking search, but it fails early and so tries far fewer numbers.
bool most_constrained_cell(const Grid& grid, int& row, int& col)
{
    int best = kSize + 1;
    for (int r = 0; r < kSize; ++r) {
        for (int c = 0; c < kSize; ++c) {
            if (grid[r][c] != 0) {
                continue;
            }
            int options = 0;
            for (int v = 1; v <= kSize; ++v) {
                options += can_place(grid, r, c, v) ? 1 : 0;
            }
            if (options < best) {
                best = options;
                row = r;
                col = c;
            }
        }
    }
    return best <= kSize;
}

// Searches until two solutions are found, which shows the puzzle is ambiguous.
void search(Grid& grid, Solution& out, int& found)
{
    int row = 0;
    int col = 0;
    if (!most_constrained_cell(grid, row, col)) {
        if (++found == 1) {
            out.grid = grid;
        }
        return;
    }
    for (int value = 1; value <= kSize && found < 2; ++value) {
        if (can_place(grid, row, col, value)) {
            ++out.guesses;
            grid[row][col] = value;
            search(grid, out, found);
            grid[row][col] = 0;  // backtrack
        }
    }
}

}  // namespace

std::optional<Grid> parse(const std::string& text)
{
    Grid grid{};
    int cells = 0;
    for (char c : text) {
        if (std::isspace(static_cast<unsigned char>(c)) || c == '|' || c == '-' || c == '+') {
            continue;
        }
        int value = 0;
        if (c >= '0' && c <= '9') {
            value = c - '0';
        } else if (c != '.') {
            return std::nullopt;
        }
        if (cells >= kSize * kSize) {
            return std::nullopt;
        }
        grid[cells / kSize][cells % kSize] = value;
        ++cells;
    }
    if (cells != kSize * kSize) {
        return std::nullopt;
    }
    return grid;
}

bool can_place(const Grid& grid, int row, int col, int value)
{
    for (int i = 0; i < kSize; ++i) {
        if ((i != col && grid[row][i] == value) || (i != row && grid[i][col] == value)) {
            return false;
        }
    }
    const int top = row - row % 3;
    const int left = col - col % 3;
    for (int r = top; r < top + 3; ++r) {
        for (int c = left; c < left + 3; ++c) {
            if ((r != row || c != col) && grid[r][c] == value) {
                return false;
            }
        }
    }
    return true;
}

bool is_valid(const Grid& grid)
{
    for (int r = 0; r < kSize; ++r) {
        for (int c = 0; c < kSize; ++c) {
            const int value = grid[r][c];
            if (value < 0 || value > kSize || (value != 0 && !can_place(grid, r, c, value))) {
                return false;
            }
        }
    }
    return true;
}

Solution solve(const Grid& puzzle)
{
    Solution out{Result::Invalid, puzzle, 0};
    if (!is_valid(puzzle)) {
        return out;
    }
    Grid working = puzzle;
    int found = 0;
    search(working, out, found);
    out.result = found == 0 ? Result::NoSolution
                 : found == 1 ? Result::Solved
                              : Result::ManySolutions;
    return out;
}

std::string to_string(const Grid& grid)
{
    const std::string rule = "+-------+-------+-------+\n";
    std::string text;
    for (int r = 0; r < kSize; ++r) {
        if (r % 3 == 0) {
            text += rule;
        }
        for (int c = 0; c < kSize; ++c) {
            if (c % 3 == 0) {
                text += "| ";
            }
            text += grid[r][c] == 0 ? '.' : static_cast<char>('0' + grid[r][c]);
            text += ' ';
        }
        text += "|\n";
    }
    return text + rule;
}

}  // namespace sudoku
