# House Robber

**Difficulty:** Medium
**Category:** DP

## Problem Statement
Given array of house values, rob to maximize profit. Can't rob adjacent houses.

## Key Insight
`dp[i] = max(rob house i + dp[i-2], skip house i = dp[i-1])`

```cpp
int rob(vector<int>& nums) {
    if (nums.empty()) return 0;
    if (nums.size() == 1) return nums[0];

    int prev2 = nums[0];
    int prev1 = max(nums[0], nums[1]);

    for (int i = 2; i < nums.size(); i++) {
        int curr = max(prev1, prev2 + nums[i]);
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}
```
