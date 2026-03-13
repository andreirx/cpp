# Unique Paths

**Difficulty:** Medium
**Category:** DP, Math

## Problem Statement
Robot starts at top-left of m x n grid. Can only move right or down. Count unique paths to bottom-right.

## Solution
```cpp
int uniquePaths(int m, int n) {
    vector<int> dp(n, 1);  // First row all 1s

    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            dp[j] += dp[j-1];  // dp[j] = from above + from left
        }
    }
    return dp[n-1];
}
```

Math formula: C(m+n-2, m-1) = (m+n-2)! / ((m-1)! * (n-1)!)
