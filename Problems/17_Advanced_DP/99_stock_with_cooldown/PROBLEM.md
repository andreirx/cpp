# Best Time to Buy and Sell Stock with Cooldown

**Difficulty:** Medium
**Frequency:** High
**Category:** State Machine DP

## Problem Statement
Given an array `prices` where `prices[i]` is the price of a stock on day `i`, find the maximum profit with the following constraints:
- You may complete as many transactions as you like
- After selling, you cannot buy on the next day (one-day cooldown)
- You may not hold multiple shares at once

## Key Insight
Model as a state machine with three states: HOLD, SOLD, COOLDOWN.
Track maximum profit at each state per day.

```cpp
int maxProfit(vector<int>& prices) {
    int n = prices.size();
    if (n <= 1) return 0;

    int hold = -prices[0];  // Holding stock
    int sold = 0;           // Just sold (cooldown tomorrow)
    int cooldown = 0;       // Ready to buy

    for (int i = 1; i < n; i++) {
        int prevHold = hold;
        hold = max(hold, cooldown - prices[i]);
        cooldown = max(cooldown, sold);
        sold = prevHold + prices[i];
    }
    return max(sold, cooldown);
}
```

Time O(n), Space O(1).
