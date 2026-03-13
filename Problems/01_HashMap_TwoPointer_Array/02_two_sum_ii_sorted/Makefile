CXX ?= clang++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -g

solution: solution.cpp
	$(CXX) $(CXXFLAGS) -o solution solution.cpp

run: solution
	./solution input1.txt

clean:
	rm -f solution

.PHONY: run clean
