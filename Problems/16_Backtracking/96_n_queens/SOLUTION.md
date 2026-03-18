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

## What is Constraint Propagation?

The N-Queens solution maintains three sets (cols, diag1, diag2) that track which columns and
diagonals are blocked. This is **constraint propagation** — a general technique where placing
an element immediately updates the set of valid placements for all future elements.

The idea: instead of checking all previously placed queens each time (O(queens_so_far)), we
precompute the effect of each placement on future choices. The sets represent the
**accumulated constraints** from all queens placed so far.

**How it works step by step:**

```
Place queen at (row=0, col=2):
  Before: cols={}, diag1={}, diag2={}         → all 4 columns available
  After:  cols={2}, diag1={-2}, diag2={2}     → 3 columns available for row 1

Place queen at (row=1, col=0):
  Before: cols={2}, diag1={-2}, diag2={2}
  After:  cols={0,2}, diag1={-2,1}, diag2={1,2}

  Row 2 check: col=0 blocked (cols), col=1 blocked (diag2: 2+1=3? No. diag1: 2-1=1? YES)
```

**Why propagation beats brute-force checking:**
- Without propagation: each placement checks against all k previous queens → O(k) per check
- With propagation: each placement checks three hash sets → O(1) per check
- The constraint sets are updated incrementally (O(1) to add/remove) during choose/unchoose

This principle appears in Sudoku solvers (track which digits are available per row/col/box),
graph coloring (track which colors are available per vertex), and scheduling problems.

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

### How the Bitmask Operations Work

Each integer represents a set of columns. Bit i = 1 means column i is blocked/occupied.

**`(1 << n) - 1`**: Creates a mask with the lowest n bits set. For n=4: `0b1111`. This
represents "all columns exist."

**`cols | diag1 | diag2`**: Union of all blocked columns (from direct column conflict,
main diagonal conflict, and anti-diagonal conflict).

**`~(cols | diag1 | diag2) & mask`**: The complement gives available columns. The `& mask`
clears bits above position n (since we only have n columns).

**`available & -available`**: Isolates the lowest set bit. This works because `-available`
in two's complement is `~available + 1`. The AND preserves only the lowest 1-bit.
Example: `available = 0b1010`, `-available = 0b0110`, AND = `0b0010`.

**Why diagonal shifts: `(diag1 | col) << 1` and `(diag2 | col) >> 1`:**

A queen at column c on row r blocks:
- Main diagonal: column c-1 on row r+1, column c-2 on row r+2, etc.
- Anti-diagonal: column c+1 on row r+1, column c+2 on row r+2, etc.

Left-shifting the diagonal mask by 1 moves each blocked column one position left — exactly
matching how the main diagonal progresses to the next row. Right-shifting does the same for
anti-diagonals.

```
Row 0: Queen at col 2.  diag1 = 0b0100
Row 1: diag1 << 1     = 0b1000  (blocks col 3 on row 1)
Row 2: diag1 << 1     = 0b10000 (blocks col 4 — off board for n=4)

Row 0: Queen at col 2.  diag2 = 0b0100
Row 1: diag2 >> 1     = 0b0010  (blocks col 1 on row 1)
Row 2: diag2 >> 1     = 0b0001  (blocks col 0 on row 2)
```

The bitmask approach eliminates hash set overhead entirely — all constraint checking becomes
bitwise operations (single CPU cycle each).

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
