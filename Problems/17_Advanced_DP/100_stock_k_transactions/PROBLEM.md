# Best Time to Buy and Sell Stock IV (K Transactions)

**Difficulty:** Hard
**Frequency:** High
**Category:** State Machine DP / 3D to 2D Optimization

## Problem Statement
Given an array `prices` and an integer `k`, find the maximum profit you can achieve with **at most k transactions**. A transaction is a buy followed by a sell. You cannot hold multiple shares.

## Key Insight
Track two states per transaction count: holding stock vs not holding.
`dp[k][0]` = max profit with k transactions, not holding
`dp[k][1]` = max profit with k transactions, currently holding

```cpp
int maxProfit(int k, vector<int>& prices) {
    int n = prices.size();
    if (n == 0 || k == 0) return 0;

    // Optimization: if k >= n/2, unlimited transactions
    if (k >= n / 2) {
        int profit = 0;
        for (int i = 1; i < n; i++)
            if (prices[i] > prices[i-1])
                profit += prices[i] - prices[i-1];
        return profit;
    }

    vector<int> buy(k + 1, INT_MIN), sell(k + 1, 0);

    for (int price : prices) {
        for (int j = 1; j <= k; j++) {
            buy[j] = max(buy[j], sell[j-1] - price);
            sell[j] = max(sell[j], buy[j] + price);
        }
    }
    return sell[k];
}
```

Time O(nk), Space O(k).
