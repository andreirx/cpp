# Best Time to Buy and Sell Stock

**Difficulty:** Easy
**Frequency:** High
**Category:** Array, DP

## Problem Statement
Given an array `prices` where `prices[i]` is the price on day i, find max profit from buying on one day and selling on a later day. Return 0 if no profit possible.

## Key Insight
Track minimum price seen so far. At each day, max profit is current price - min price.

```cpp
int maxProfit(vector<int>& prices) {
    int minPrice = INT_MAX;
    int maxProfit = 0;

    for (int price : prices) {
        minPrice = min(minPrice, price);
        maxProfit = max(maxProfit, price - minPrice);
    }
    return maxProfit;
}
```

This is DP where `dp[i] = max profit selling on day i` = `prices[i] - min(prices[0..i-1])`.
