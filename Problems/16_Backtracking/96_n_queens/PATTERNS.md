# Patterns to Recognize - N-Queens

## Pattern Category
**Constraint Satisfaction Backtracking**

## Recognition Triggers

1. **"Place n items"** - Placement problem
2. **"No conflicts"** - Constraint satisfaction
3. **"All solutions"** - Exhaustive backtracking
4. **"Grid/board"** - Spatial constraints

## Core Backtracking Template

```cpp
void backtrack(int row) {
    if (row == n) {
        result.push_back(buildBoard());
        return;
    }

    for (int col = 0; col < n; col++) {
        if (isValid(row, col)) {
            placeQueen(row, col);
            backtrack(row + 1);
            removeQueen(row, col);
        }
    }
}
```

## Constraint Representation

Queens attack along:
1. **Column**: Same column index
2. **Main diagonal**: row - col is constant
3. **Anti-diagonal**: row + col is constant

```
   0 1 2 3
0  . . Q .    col=2
1  Q . . .    col=0
2  . . . Q    col=3
3  . Q . .    col=1

Main diagonals (row - col):       Anti-diagonals (row + col):
   -3 -2 -1  0                       0  1  2  3
   -2 -1  0  1                       1  2  3  4
   -1  0  1  2                       2  3  4  5
    0  1  2  3                       3  4  5  6
```

## O(1) Constraint Checking

```cpp
unordered_set<int> cols;      // columns with queens
unordered_set<int> diag1;     // main diagonals (row - col)
unordered_set<int> diag2;     // anti-diagonals (row + col)

bool isValid(int row, int col) {
    return !cols.count(col) &&
           !diag1.count(row - col) &&
           !diag2.count(row + col);
}

void placeQueen(int row, int col) {
    cols.insert(col);
    diag1.insert(row - col);
    diag2.insert(row + col);
    queens[row] = col;
}

void removeQueen(int row, int col) {
    cols.erase(col);
    diag1.erase(row - col);
    diag2.erase(row + col);
    queens[row] = -1;
}
```

## State Representation Options

### Option 1: Full Board (Simple, Memory-heavy)
```cpp
vector<string> board(n, string(n, '.'));
```

### Option 2: Column Array (Efficient)
```cpp
vector<int> queens(n, -1);  // queens[row] = column
```

Option 2 is more memory-efficient; board is built only at solution time.

## Pruning Power

Without one-queen-per-row constraint:
- n^2 cells, 2^(n^2) subsets = 2^64 for n=8

With one-queen-per-row:
- n choices per row, n rows = n^n = 16 million for n=8
- With column/diagonal pruning: ~2000 valid placements explored

## Time Complexity

Upper bound: O(n!)
- Row 0: n choices
- Row 1: at most n-1 (column blocked)
- Row 2: at most n-2
- ... = n * (n-1) * (n-2) * ... = n!

Actual: Better due to diagonal constraints.

## Common Mistakes

1. **Checking only column**: Must check both diagonals
2. **Wrong diagonal formula**: row-col and row+col, not absolute values
3. **Forgetting to backtrack**: Must remove queen after recursion
4. **Off-by-one in diagonal indexing**: row-col can be negative

## Related Problems

- N-Queens II (count solutions only)
- Sudoku Solver (9 constraints per cell)
- Word Search (grid constraint navigation)
