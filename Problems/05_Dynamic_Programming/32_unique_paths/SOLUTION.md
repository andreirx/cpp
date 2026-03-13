# Unique Paths - Solution

## The Core Insight

To reach cell (i, j), you must come from (i-1, j) or (i, j-1). The number of paths is the **sum of paths to those cells**.

## Recurrence Relation

```
dp[i][j] = dp[i-1][j] + dp[i][j-1]
```

## Base Cases

```
dp[0][j] = 1  // First row: only one way (all right moves)
dp[i][0] = 1  // First column: only one way (all down moves)
```

## Approach 1: 2D DP Table

### Algorithm Steps

```
1. dp[m][n] matrix
2. Fill first row and column with 1
3. For i from 1 to m-1:
   For j from 1 to n-1:
     dp[i][j] = dp[i-1][j] + dp[i][j-1]
4. Return dp[m-1][n-1]
```

### Walkthrough Example

```
m = 3, n = 3

dp:
  1  1  1
  1  2  3
  1  3  6

Answer: 6

Paths: RRDD, RDRD, RDDR, DRRD, DRDR, DDRR
       (R=right, D=down)
```

### Complexity
- Time: O(m × n)
- Space: O(m × n)

## Approach 2: Space Optimized (1D Array)

### Why It Works

Each row only depends on the previous row. Store only current row, update in-place.

```cpp
int uniquePaths(int m, int n) {
    vector<int> dp(n, 1);  // First row is all 1s

    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            dp[j] += dp[j-1];  // dp[j] = old dp[j] (from above) + dp[j-1] (from left)
        }
    }

    return dp[n-1];
}
```

### Complexity
- Time: O(m × n)
- Space: O(n)

## Approach 3: Mathematical (Combinatorics)

### Why It Works

Total moves: (m-1) downs + (n-1) rights = (m+n-2) moves
We choose which (m-1) of them are downs (or which (n-1) are rights).

```
C(m+n-2, m-1) = (m+n-2)! / ((m-1)! × (n-1)!)
```

### Implementation

```cpp
int uniquePaths(int m, int n) {
    // Calculate C(m+n-2, min(m-1, n-1))
    long long result = 1;
    int k = min(m-1, n-1);

    for (int i = 0; i < k; i++) {
        result = result * (m + n - 2 - i) / (i + 1);
    }

    return result;
}
```

### Complexity
- Time: O(min(m, n))
- Space: O(1)

## Visual Understanding

```
3x3 grid:

S → → F      From S to F:
↓           - Need 2 right moves
            - Need 2 down moves
            - Total: C(4,2) = 6 arrangements
```

## Edge Cases

1. **m=1 or n=1**: Only one path (all one direction)
2. **m=n=1**: Already at destination, return 1
3. **Large m, n**: Use `long long` to avoid overflow

## Variant: Unique Paths II (With Obstacles)

```cpp
int uniquePathsWithObstacles(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size();
    if (grid[0][0] == 1 || grid[m-1][n-1] == 1) return 0;

    vector<long long> dp(n, 0);
    dp[0] = 1;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == 1) {
                dp[j] = 0;
            } else if (j > 0) {
                dp[j] += dp[j-1];
            }
        }
    }

    return dp[n-1];
}
```

Obstacles block paths; set those cells to 0.

## Why DP is Natural Here

### Optimal Substructure
Path to (i,j) = path to (i-1,j) + last down move, OR path to (i,j-1) + last right move.

### Overlapping Subproblems
Many paths share the same intermediate cells.

```
Paths to (2,2) go through (1,2) or (2,1)
Paths to (1,2) and (2,1) both go through (1,1)
```

Without memoization, we'd recount paths to shared cells.
