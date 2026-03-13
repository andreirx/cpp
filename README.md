# C++11 Deep Dives

Interview preparation materials focusing on modern C++ (C++11) patterns and common algorithmic problems.

## Structure

- **Deep dive documents** (`C++11 *.md`) - Reference materials covering STL containers, algorithms, language features, and problem-solving patterns
- **Problems/** - Coding problems organized by category with solutions and test inputs

## Problems

They are placed in 14 categories:

1. HashMap, Two-Pointer, Array
2. Sliding Window
3. Graph Traversal (DFS/BFS)
4. Tree Traversal, BST
5. Dynamic Programming
6. Stack-Based
7. Binary Search
8. Linked List
9. Trie
10. Interval Problems
11. Bit Manipulation
12. Heap / Priority Queue
13. Advanced O(1) Data Structures
14. "Likely" Interview Problems

Each problem directory contains:
- `solution.cpp` - Implementation
- `input*.txt` - Test cases
- `Makefile` - Build configuration

## Building

### Single problem

```bash
cd Problems/01_HashMap_TwoPointer_Array/01_two_sum
make        # build
make run    # build and run with input1.txt
make clean  # remove binary
```

### All problems

```bash
cd Problems
./build_all.sh
```

### Changing the compiler

Edit `Problems/config.sh`:

```bash
export CXX="g++"                    # or clang++, g++-13, etc.
export CXXFLAGS="-std=c++11 -Wall -Wextra -g"
```

Then rebuild with `./build_all.sh`.

## First-time setup

Run the migration script once to enable centralized compiler configuration:

```bash
cd Problems
chmod +x migrate_makefiles.sh build_all.sh
./migrate_makefiles.sh
```

This modifies all Makefiles to respect environment variables from `config.sh`.
