#include <cstdlib>
#include <iostream>
#include <string>

#include "sudoku.hpp"

static int checks = 0;
#define CHECK(condition)                                                              \
    do {                                                                              \
        ++checks;                                                                     \
        if (!(condition)) {                                                           \
            std::cerr << "FAILED " << __FILE__ << ":" << __LINE__ << ": " #condition "\n"; \
            std::exit(1);                                                             \
        }                                                                             \
    } while (0)

// A finished grid is correct if it is full, follows the rules and keeps the clues.
static bool solves(const sudoku::Grid& puzzle, const sudoku::Grid& answer)
{
    for (int r = 0; r < sudoku::kSize; ++r) {
        for (int c = 0; c < sudoku::kSize; ++c) {
            if (answer[r][c] == 0 || (puzzle[r][c] != 0 && puzzle[r][c] != answer[r][c])) {
                return false;
            }
        }
    }
    return sudoku::is_valid(answer);
}

int main()
{
    const std::string easy =
        "53..7....6..195....98....6.8...6...34..8.3..17...2...6.6....28....419..5....8..79";
    const std::string easy_answer =
        "534678912672195348198342567859761423426853791713924856961537284287419635345286179";
    const std::string hard =
        "8..........36......7..9.2...5...7.......457.....1...3...1....68..85...1..9....4..";

    const auto puzzle = sudoku::parse(easy);
    CHECK(puzzle.has_value());
    const auto solved = sudoku::solve(*puzzle);
    CHECK(solved.result == sudoku::Result::Solved);
    CHECK(solved.grid == *sudoku::parse(easy_answer));

    const auto difficult = *sudoku::parse(hard);
    const auto hard_solved = sudoku::solve(difficult);
    CHECK(hard_solved.result == sudoku::Result::Solved);
    CHECK(solves(difficult, hard_solved.grid));

    // The printed drawing can be read back.
    CHECK(sudoku::parse(sudoku::to_string(*puzzle)) == puzzle);

    const auto empty = *sudoku::parse(std::string(81, '.'));
    const auto many = sudoku::solve(empty);
    CHECK(many.result == sudoku::Result::ManySolutions);
    CHECK(solves(empty, many.grid));

    std::string repeated = easy;
    repeated[2] = '5';  // second 5 in the first row
    CHECK(sudoku::solve(*sudoku::parse(repeated)).result == sudoku::Result::Invalid);

    // Legal clues, but the last cell of row 1 has no possible number.
    std::string dead_end(81, '.');
    dead_end.replace(0, 8, "12345678");
    dead_end[17] = '9';
    CHECK(sudoku::solve(*sudoku::parse(dead_end)).result == sudoku::Result::NoSolution);

    CHECK(sudoku::solve(*sudoku::parse(easy_answer)).result == sudoku::Result::Solved);
    CHECK(!sudoku::parse("123"));
    CHECK(!sudoku::parse(easy + "1"));
    CHECK(!sudoku::parse("x" + easy.substr(1)));

    std::cout << "All " << checks << " Sudoku checks passed.\n";
}
