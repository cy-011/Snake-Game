CXX = clang++
CPPFLAGS = -Iinclude
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic

.PHONY: all test clean

all: snake

snake: src/main.cpp src/snake_logic.cpp include/snake_logic.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) src/main.cpp src/snake_logic.cpp -o snake

snake_tests: tests/tests.cpp src/snake_logic.cpp include/snake_logic.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/tests.cpp src/snake_logic.cpp -o snake_tests

test: snake_tests
	./snake_tests

clean:
	rm -f snake snake_tests