# N-Queens - Solution

## The Core Insight

Three key optimizations:
1. **One queen per row**: Reduces from 2^(n^2) to n^n
2. **Track columns**: O(1) column conflict check
3. **Track diagonals**: O(1) diagonal conflict check

Diagonal trick:
- Main diagonal (\\): row - col is constant
- Anti-diagonal (/): row + col is constant

## Algorithm Steps

```
Initialize: cols = {}, diag1 = {}, diag2 = {}
Call backtrack(0)

backtrack(row):
  If row == n:
    - Build board from queen positions
    - Add to result
    - Return

  For col from 0 to n-1:
    If col not in cols AND
       (row-col) not in diag1 AND
       (row+col) not in diag2:
      - Add col to cols, (row-col) to diag1, (row+col) to diag2
      - Set queens[row] = col
      - backtrack(row + 1)
      - Remove col from cols, (row-col) from diag1, (row+col) from diag2
```

## Walkthrough Example (n=4)

```
Row 0: Try col 0
  Place Q at (0,0)
  cols={0}, diag1={0}, diag2={0}

Row 1: Try col 0 -> blocked (column)
        Try col 1 -> blocked (diag1: 1-1=0)
        Try col 2 -> place Q at (1,2)
        cols={0,2}, diag1={0,-1}, diag2={0,3}

Row 2: Try col 0 -> blocked (column)
        Try col 1 -> blocked (diag2: 2+1=3)
        Try col 2 -> blocked (column)
        Try col 3 -> blocked (diag1: 2-3=-1)
        BACKTRACK to row 1

Row 1: Try col 3 -> place Q at (1,3)
        cols={0,3}, diag1={0,-2}, diag2={0,4}

Row 2: Try col 1 -> place Q at (2,1)
        cols={0,1,3}, diag1={0,1,-2}, diag2={0,3,4}

Row 3: Try col 0 -> blocked (column)
        Try col 1 -> blocked (column)
        Try col 2 -> place Q at (3,2)
        SOLUTION FOUND!

Board:
Q . . .
. . . Q
. Q . .
. . Q .
```

## Diagonal Indexing Visualization

```
Main diagonal (row - col):
   col: 0   1   2   3
row 0:  0  -1  -2  -3
row 1:  1   0  -1  -2
row 2:  2   1   0  -1
row 3:  3   2   1   0

Cells with same value are on same diagonal.
Queen at (0,0) has row-col=0, so (1,1), (2,2), (3,3) are blocked.

Anti-diagonal (row + col):
   col: 0   1   2   3
row 0:  0   1   2   3
row 1:  1   2   3   4
row 2:  2   3   4   5
row 3:  3   4   5   6

Queen at (0,3) has row+col=3, so (1,2), (2,1), (3,0) are blocked.
```

## Complexity Analysis

**Time:** O(n!)
- First row: n options
- Second row: at most n-2 (column + one diagonal blocked)
- Third row: at most n-4
- Upper bound: n * (n-2) * (n-4) * ... = O(n!)

**Space:** O(n)
- Queen positions array
- Three hash sets, each at most n entries
- Recursion depth = n

## Alternative: Bitmask Approach

For maximum speed, use bitmasks instead of hash sets:

```cpp
void backtrack(int row, int cols, int diag1, int diag2) {
    if (row == n) {
        saveSolution();
        return;
    }

    int available = ((1 << n) - 1) & ~(cols | diag1 | diag2);
    while (available) {
        int col = available & -available;  // Lowest set bit
        available -= col;
        backtrack(row + 1,
                  cols | col,
                  (diag1 | col) << 1,
                  (diag2 | col) >> 1);
    }
}
```

This eliminates hash set overhead entirely.

## N-Queens II Variant

If only counting solutions (not enumerating them):

```cpp
int count = 0;

void backtrack(int row) {
    if (row == n) {
        count++;  // Don't build board
        return;
    }
    // ... same logic
}
```

Avoid building n-length strings for each solution.

## Known Solution Counts

| n | Solutions |
|---|-----------|
| 1 | 1 |
| 2 | 0 |
| 3 | 0 |
| 4 | 2 |
| 5 | 10 |
| 6 | 4 |
| 7 | 40 |
| 8 | 92 |
| 9 | 352 |

## Edge Cases

1. **n = 1**: Single cell with queen
2. **n = 2, 3**: No solution exists
3. **n = 4+**: Solutions exist
