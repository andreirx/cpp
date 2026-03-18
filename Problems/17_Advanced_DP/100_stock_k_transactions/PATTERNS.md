# Patterns to Recognize - Stock K Transactions

## Pattern Category
**State Machine DP with Transaction Counter**

## Recognition Triggers

1. **"At most k transactions"** - Transaction-limited optimization
2. **"Buy/sell stock"** - Hold state tracking
3. **"Maximum profit"** - Optimization DP

## Key Insight

State = (day, transactions_used, holding_stock)

Collapse to: `dp[j][holding]` where j = transactions completed

```
buy[j] = max profit using j transactions, currently holding
sell[j] = max profit using j transactions, not holding
```

## The Template

```cpp
int maxProfit(int k, vector<int>& prices) {
    int n = prices.size();
    if (n == 0 || k == 0) return 0;

    // Optimization: k >= n/2 means unlimited transactions
    if (k >= n / 2) {
        int profit = 0;
        for (int i = 1; i < n; i++)
            if (prices[i] > prices[i-1])
                profit += prices[i] - prices[i-1];
        return profit;
    }

    // buy[j] = max profit with j transactions, holding stock
    // sell[j] = max profit with j transactions, not holding
    vector<int> buy(k + 1, INT_MIN);
    vector<int> sell(k + 1, 0);

    for (int price : prices) {
        for (int j = 1; j <= k; j++) {
            // Buy: from sell[j-1] (use new transaction) or keep holding
            buy[j] = max(buy[j], sell[j-1] - price);
            // Sell: from buy[j] or keep not holding
            sell[j] = max(sell[j], buy[j] + price);
        }
    }

    return sell[k];
}
```

## State Transition Diagram

```
For each transaction j:

    sell[j-1] ----(-price)----> buy[j]
       |                          |
       | (wait)               (+price)
       v                          v
    sell[j-1]                  sell[j]
```

## When to Count Transaction?

Two conventions:
1. **Count on buy**: Decrement k when buying
2. **Count on sell**: Decrement k when selling

Both work. This solution counts on the buy side:
`buy[j] = sell[j-1] - price` (uses transaction j-1 to j)

## Time & Space Complexity

- Time: O(n * k)
- Space: O(k) - two arrays of size k+1

## The k >= n/2 Optimization

Maximum possible transactions = n/2 (buy-sell pairs).
If k >= n/2, problem reduces to "unlimited transactions" (LC 122).

```cpp
if (k >= n / 2) {
    // Greedy: take all profitable adjacent pairs
    int profit = 0;
    for (int i = 1; i < n; i++)
        if (prices[i] > prices[i-1])
            profit += prices[i] - prices[i-1];
    return profit;
}
```

This avoids O(n * k) when k is huge (MLE/TLE otherwise).

## Common Mistakes

1. **Missing k >= n/2 optimization**: TLE/MLE for large k
2. **Wrong initialization**: buy[j] = INT_MIN (not 0)
3. **Off-by-one in transaction count**: Carefully define when j increments
4. **Same-day sell/buy**: Update order matters

## Why buy[j] = INT_MIN?

Before any price, having bought (but not seeing any day yet) is impossible.
INT_MIN ensures we don't use this invalid state in max().

## 3D to 2D Space Optimization

Full 3D: `dp[day][transactions][holding]` = O(n * k * 2)
Observation: Each day only uses previous day's values.
Optimized: Just track current `buy[k+1]` and `sell[k+1]` = O(k)

## C++11 Specific Notes

```cpp
// Initialize with INT_MIN (represents "impossible")
vector<int> buy(k + 1, INT_MIN);

// Or use numeric_limits
#include <limits>
vector<int> buy(k + 1, numeric_limits<int>::min());

// Careful with INT_MIN arithmetic
// INT_MIN - price = overflow!
// Solution: check before subtracting, or use INT_MIN/2
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **State arrays** | `std::vector<int>` | Dynamic size for k |
| **Impossible** | `INT_MIN` | Represents invalid state |
| **Transition** | `std::max` | Optimal choice |

## Related Problems

- Best Time to Buy and Sell Stock (LC 121) - k = 1
- Best Time to Buy and Sell Stock II (LC 122) - k = infinity
- Best Time to Buy and Sell Stock III (LC 123) - k = 2
- Best Time to Buy and Sell Stock with Cooldown (LC 309)
- Best Time to Buy and Sell Stock with Transaction Fee (LC 714)
