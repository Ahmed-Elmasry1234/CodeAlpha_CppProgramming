# CGPA Calculator

CodeAlpha C++ Programming internship, Task 1.

Calculates the semester GPA and the cumulative GPA from grades and credit hours.

## Features
- Letter grades on a 4.0 scale, with credit hours for each course
- Total credits and total grade points (grade points x credit hours)
- Individual course grades, semester GPA and cumulative GPA

## Build and run

You need `g++` (C++17).

**Windows** (MinGW-w64 `g++` on PATH):

```bat
build.bat
cgpa.exe
```

**Linux / macOS**:

```bash
make
./cgpa
make test
```

`build.bat` and `make test` also run the automated tests in `tests/`.

## Project layout
- `src/gpa.cpp`, `src/gpa.hpp`: calculation
- `src/main.cpp`: console interface
- `tests/test_gpa.cpp`: tests

## Design notes
- Semester GPA = sum(points x credits) / sum(credits).
- CGPA = (earlier CGPA x earlier credits + this semester's grade points) / all credits.

## Limitations
- Grade points differ between universities. Edit the table in `grade_scale()` to match yours.
- Repeated courses that replace an old grade are not handled.
