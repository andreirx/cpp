# Patterns to Recognize - Unique Paths

## Pattern Category
**2D Grid DP / Combinatorics**

## Recognition Triggers

1. **"Unique paths"** - Counting problem
2. **"Only move right or down"** - Constrained movement
3. **"m x n grid"** - 2D DP

## Key Insight

To reach cell (i, j):
- Come from above: (i-1, j)
- Come from left: (i, j-1)

`dp[i][j] = dp[i-1][j] + dp[i][j-1]`

## The Template

```cpp
int uniquePaths(int m, int n) {
    vector<vector<int>> dp(m, vector<int>(n, 1));

    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            dp[i][j] = dp[i-1][j] + dp[i][j-1];
        }
    }

    return dp[m-1][n-1];
}
```

## Space Optimization

Only need previous row:
```cpp
int uniquePaths(int m, int n) {
    vector<int> dp(n, 1);

    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            dp[j] += dp[j-1];
        }
    }

    return dp[n-1];
}
```

## Mathematical Solution

Total moves: (m-1) down + (n-1) right = (m+n-2) moves
Choose which (m-1) are down (or which (n-1) are right):

```cpp
C(m+n-2, m-1) = (m+n-2)! / ((m-1)! × (n-1)!)
```

```cpp
int uniquePaths(int m, int n) {
    long result = 1;
    for (int i = 1; i <= m - 1; i++) {
        result = result * (n - 1 + i) / i;
    }
    return result;
}
```

## Time & Space Complexity

| Approach | Time | Space |
|----------|------|-------|
| 2D DP | O(m×n) | O(m×n) |
| 1D DP | O(m×n) | O(n) |
| Math | O(min(m,n)) | O(1) |

## Common Mistakes

1. **Boundary conditions**: First row and column are all 1s
2. **Integer overflow**: Use long for math approach
3. **0-indexed vs 1-indexed**: Be consistent

## Variations

| Variation | Change |
|-----------|--------|
| Unique Paths II (obstacles) | dp[i][j] = 0 if obstacle |
| Minimum Path Sum | dp[i][j] = min(...) + grid[i][j] |
| Count paths with specific sum | Add sum as DP dimension |

## Interview Discussion Points

1. **Three approaches - know tradeoffs:**
   - 2D DP: O(m×n) time and space
   - 1D DP: O(m×n) time, O(n) space
   - Math: O(min(m,n)) time, O(1) space

2. **Why can we optimize to 1D?**
   - Only need previous row
   - dp[j] += dp[j-1] updates in-place
   - From C++11 Deep Dive on DP space optimization

3. **Math approach overflow risk?**
   - Use long long for intermediate results
   - Compute C(m+n-2, min(m,n)-1) to minimize multiplications
   - Divide as we go to prevent overflow

4. **Follow-up: obstacles?**
   - Set dp[i][j] = 0 for obstacle cells
   - Initialize first row/column carefully

## C++11 Specific Notes

```cpp
#include <vector>

// Space-optimized 1D DP (from Deep Dive)
int uniquePaths(int m, int n) {
    std::vector<int> dp(n, 1);  // First row is all 1s

    for (int i = 1; i < m; ++i) {
        for (int j = 1; j < n; ++j) {
            dp[j] += dp[j-1];  // dp[j] was "above", dp[j-1] is "left"
        }
    }
    return dp[n-1];
}

// 2D DP with brace initialization (C++11)
std::vector<std::vector<int>> dp(m, std::vector<int>(n, 1));
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **1D Table** | `std::vector<int>` | Space-optimized DP |
| **2D Table** | `std::vector<std::vector<int>>` | Full DP table |
| **Initialization** | Constructor fill `(n, val)` | Initialize with 1s |
| **Math** | `long long` | Prevent overflow |

**From Deep Dive:** This problem demonstrates the classic DP space optimization from O(m×n) to O(n).

## Related Problems

- Unique Paths II (with obstacles)
- Minimum Path Sum
- Dungeon Game
- Triangle
