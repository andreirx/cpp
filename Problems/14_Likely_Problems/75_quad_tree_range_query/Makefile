CXX ?= clang++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -O2

TARGET = solution
SRC = solution.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run1: $(TARGET)
	./$(TARGET) input1.txt

run2: $(TARGET)
	./$(TARGET) input2.txt

run3: $(TARGET)
	./$(TARGET) input3.txt

clean:
	rm -f $(TARGET)

.PHONY: all clean run1 run2 run3
