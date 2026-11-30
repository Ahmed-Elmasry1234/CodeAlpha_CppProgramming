CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
LIB = src/sudoku.cpp

all: sudoku

sudoku: src/main.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -Isrc $^ -o $@

test_runner: tests/test_sudoku.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -Isrc $^ -o $@

test: test_runner
	./test_runner

run: sudoku
	./sudoku

clean:
	rm -f sudoku test_runner *.exe *.db *.tmp

.PHONY: all test run clean
