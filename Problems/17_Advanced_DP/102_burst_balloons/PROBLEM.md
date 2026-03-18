# Burst Balloons

**Difficulty:** Hard
**Frequency:** Medium
**Category:** Interval DP / Reverse Thinking

## Problem Statement
Given `n` balloons with numbers `nums[0..n-1]`, burst all balloons to maximize coins. When you burst balloon `i`, you get `nums[i-1] * nums[i] * nums[i+1]` coins. After bursting, `i-1` and `i+1` become adjacent. Out-of-bounds treated as value 1.

## Key Insight
**Think in reverse**: Instead of "which balloon to burst first", think "which balloon to burst LAST in this interval". This avoids dependency issues.

`dp[i][j]` = max coins from bursting all balloons in interval (i, j) exclusive.

```cpp
int maxCoins(vector<int>& nums) {
    int n = nums.size();
    vector<int> arr(n + 2, 1);  // Add 1 at boundaries
    for (int i = 0; i < n; i++) arr[i + 1] = nums[i];

    vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));

    // Interval length from 1 to n
    for (int len = 1; len <= n; len++) {
        for (int i = 1; i + len <= n + 1; i++) {
            int j = i + len - 1;
            for (int k = i; k <= j; k++) {
                // k is the LAST balloon to burst in interval [i, j]
                dp[i][j] = max(dp[i][j],
                    dp[i][k-1] + arr[i-1] * arr[k] * arr[j+1] + dp[k+1][j]);
            }
        }
    }
    return dp[1][n];
}
```

Time O(n^3), Space O(n^2).
