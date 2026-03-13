# Climbing Stairs

**Difficulty:** Easy
**Category:** DP

## Problem Statement
You can climb 1 or 2 steps at a time. How many distinct ways to climb n steps?

## Key Insight
Fibonacci! `dp[i] = dp[i-1] + dp[i-2]`
- To reach step i: come from i-1 (1 step) or i-2 (2 steps)

```cpp
int climbStairs(int n) {
    if (n <= 2) return n;
    int prev2 = 1, prev1 = 2;
    for (int i = 3; i <= n; i++) {
        int curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}
```

Time O(n), Space O(1).
