CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
LIB = src/gpa.cpp

all: cgpa

cgpa: src/main.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -Isrc $^ -o $@

test_runner: tests/test_gpa.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -Isrc $^ -o $@

test: test_runner
	./test_runner

run: cgpa
	./cgpa

clean:
	rm -f cgpa test_runner *.exe *.db *.tmp

.PHONY: all test run clean
