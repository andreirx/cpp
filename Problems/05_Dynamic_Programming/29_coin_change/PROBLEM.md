# Coin Change

**Difficulty:** Medium
**Frequency:** High
**Category:** DP

## Problem Statement
Given coins and an amount, return minimum number of coins to make that amount. Return -1 if impossible.

## Key Insight
Classic unbounded knapsack DP.
`dp[amount] = min coins needed for that amount`

```cpp
int coinChange(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, amount + 1);  // amount+1 is "infinity"
    dp[0] = 0;

    for (int i = 1; i <= amount; i++) {
        for (int coin : coins) {
            if (coin <= i) {
                dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
    }
    return dp[amount] > amount ? -1 : dp[amount];
}
```

Time O(amount * coins), Space O(amount).
