CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
LIB = src/bank.cpp src/money.cpp src/storage.cpp

all: bank

bank: src/main.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -Isrc $^ -o $@

test_runner: tests/test_bank.cpp $(LIB)
	$(CXX) $(CXXFLAGS) -Isrc $^ -o $@

test: test_runner
	./test_runner

run: bank
	./bank

clean:
	rm -f bank test_runner *.exe *.db *.tmp

.PHONY: all test run clean
