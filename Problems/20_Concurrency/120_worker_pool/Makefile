CXX ?= clang++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -g -pthread

solution: solution.cpp
	$(CXX) $(CXXFLAGS) -o solution solution.cpp

run: solution
	./solution input1.txt

run-all: solution
	@echo "=== Test 1 ===" && ./solution input1.txt
	@echo "\n=== Test 2 ===" && ./solution input2.txt
	@echo "\n=== Test 3 ===" && ./solution input3.txt

clean:
	rm -f solution

.PHONY: run run-all clean
