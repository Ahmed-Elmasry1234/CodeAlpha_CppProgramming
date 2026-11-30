# Sudoku Solver

CodeAlpha C++ Programming internship, Task 3.

Solves a 9 x 9 Sudoku with a backtracking algorithm.

## Features
- Grid stored as a 2D array
- Row, column and 3 x 3 box rules checked before placing a number
- Recursive backtracking
- Reports invalid puzzles, puzzles with no solution and puzzles with several solutions
- Reads a file or keyboard input

## Build and run

You need `g++` (C++17).

**Windows** (MinGW-w64 `g++` on PATH):

```bat
build.bat
sudoku.exe puzzles/hard.txt
```

**Linux / macOS**:

```bash
make
./sudoku puzzles/hard.txt
make test
```

`build.bat` and `make test` also run the automated tests in `tests/`.

## Project layout
- `src/sudoku.cpp`, `src/sudoku.hpp`: solver
- `src/main.cpp`: console interface
- `puzzles/`: example puzzles (`hard.txt` is Arto Inkala's well-known 2012 puzzle)
- `tests/test_sudoku.cpp`: tests

## Design notes
- The solver fills the cell with the fewest possible numbers first, so wrong paths end early.
- It continues until a second solution is found or ruled out, to say whether the answer is unique.

## Limitations
- Console only (the GUI in the task is optional and not included).
- A nearly empty or specially built impossible puzzle can take much longer.
