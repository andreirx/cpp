CXX ?= clang++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -g

solution: solution.cpp
	$(CXX) $(CXXFLAGS) -o solution solution.cpp

run: solution
	./solution input1.txt

run2: solution
	./solution input2.txt

run3: solution
	./solution input3.txt

clean:
	rm -f solution

.PHONY: run run2 run3 clean
