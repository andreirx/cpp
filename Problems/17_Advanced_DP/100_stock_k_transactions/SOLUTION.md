# Stock K Transactions - Solution

## The Core Insight

Track state as (transactions_completed, currently_holding).

For each transaction level j:
- `buy[j]` = max profit having completed j-1 full transactions and now holding stock
- `sell[j]` = max profit having completed j full transactions

## State Transitions

```
To reach buy[j] (holding stock, j-1 completed):
  - Stay holding: buy[j] (from previous day)
  - Buy: sell[j-1] - price (from not-holding, start new transaction)

To reach sell[j] (not holding, j completed):
  - Stay not-holding: sell[j] (from previous day)
  - Sell: buy[j] + price (complete transaction j)
```

## Recurrence Relations

```
buy[j] = max(buy[j], sell[j-1] - price)
sell[j] = max(sell[j], buy[j] + price)
```

## Base Cases

```
buy[0..k] = INT_MIN  // Cannot be holding before any day
sell[0..k] = 0       // Zero profit with no actions
```

## Critical Optimization: k >= n/2

Maximum transactions = floor(n/2) (each transaction needs 2 days).

If k >= n/2, we have unlimited transactions -> use greedy:
```cpp
for (int i = 1; i < n; i++)
    if (prices[i] > prices[i-1])
        profit += prices[i] - prices[i-1];
```

Without this optimization: k = 10^9 causes MLE/TLE.

## Algorithm Steps

```
1. If k >= n/2: use greedy, return sum of all positive deltas
2. Initialize buy[0..k] = INT_MIN, sell[0..k] = 0
3. For each price:
   For j from 1 to k:
     buy[j] = max(buy[j], sell[j-1] - price)
     sell[j] = max(sell[j], buy[j] + price)
4. Return sell[k]
```

## Walkthrough Example

```
prices = [3, 2, 6, 5, 0, 3], k = 2

Initial: buy = [INT_MIN, INT_MIN, INT_MIN]
         sell = [0, 0, 0]

Day 0: price = 3
  j=1: buy[1] = max(INT_MIN, 0 - 3) = -3
       sell[1] = max(0, -3 + 3) = 0
  j=2: buy[2] = max(INT_MIN, 0 - 3) = -3
       sell[2] = max(0, -3 + 3) = 0

Day 1: price = 2
  j=1: buy[1] = max(-3, 0 - 2) = -2  (better to buy at 2)
       sell[1] = max(0, -2 + 2) = 0
  j=2: buy[2] = max(-3, 0 - 2) = -2
       sell[2] = max(0, -2 + 2) = 0

Day 2: price = 6
  j=1: buy[1] = max(-2, 0 - 6) = -2
       sell[1] = max(0, -2 + 6) = 4  (sell at 6, bought at 2)
  j=2: buy[2] = max(-2, 0 - 6) = -2
       sell[2] = max(0, -2 + 6) = 4

Day 3: price = 5
  j=1: buy[1] = max(-2, 0 - 5) = -2
       sell[1] = max(4, -2 + 5) = 4
  j=2: buy[2] = max(-2, 4 - 5) = -1  (use sell[1]=4!)
       sell[2] = max(4, -1 + 5) = 4

Day 4: price = 0
  j=1: buy[1] = max(-2, 0 - 0) = 0  (free stock!)
       sell[1] = max(4, 0 + 0) = 4
  j=2: buy[2] = max(-1, 4 - 0) = 4  (buy at 0 after first profit of 4)
       sell[2] = max(4, 4 + 0) = 4

Day 5: price = 3
  j=1: buy[1] = max(0, 0 - 3) = 0
       sell[1] = max(4, 0 + 3) = 4
  j=2: buy[2] = max(4, 4 - 3) = 4
       sell[2] = max(4, 4 + 3) = 7  (sell at 3, total profit 7)

Result: sell[2] = 7
Optimal: Buy at 2, sell at 6 (+4), buy at 0, sell at 3 (+3) = 7
```

## Complexity Analysis

**Time: O(n * k)** - but O(n) if k >= n/2 (greedy path)

**Space: O(k)** - two arrays of size k+1

## Why Update Order Works

Within same day, updating buy[j] then sell[j]:
- sell[j] uses updated buy[j] - is this correct?
- Yes! Buying and selling on same day is allowed (cancels out).
- If buy[j] improved today, sell[j] = buy[j] + price = sell[j-1] - price + price = sell[j-1], which is still valid.

## Alternative: 3D DP (Clearer but More Space)

```cpp
// dp[day][transactions][holding]
int dp[n][k+1][2];

dp[0][0][0] = 0;
dp[0][1][1] = -prices[0];  // First buy

for (int i = 1; i < n; i++) {
    for (int j = 0; j <= k; j++) {
        dp[i][j][0] = max(dp[i-1][j][0], dp[i-1][j][1] + prices[i]);
        if (j > 0) {
            dp[i][j][1] = max(dp[i-1][j][1], dp[i-1][j-1][0] - prices[i]);
        }
    }
}

return dp[n-1][k][0];
```

Space: O(n * k * 2). Can reduce to O(k) by noting only previous day matters.

## Edge Cases

1. **k = 0**: Return 0 (no transactions allowed)
2. **n = 0 or n = 1**: Return 0 (cannot complete transaction)
3. **Decreasing prices**: Return 0 (never profitable)
4. **k >= n/2**: Use greedy

## C++ Implementation

```cpp
int maxProfit(int k, vector<int>& prices) {
    int n = prices.size();
    if (n == 0 || k == 0) return 0;

    if (k >= n / 2) {
        int profit = 0;
        for (int i = 1; i < n; i++)
            if (prices[i] > prices[i-1])
                profit += prices[i] - prices[i-1];
        return profit;
    }

    vector<int> buy(k + 1, INT_MIN);
    vector<int> sell(k + 1, 0);

    for (int price : prices) {
        for (int j = 1; j <= k; j++) {
            buy[j] = max(buy[j], sell[j-1] - price);
            sell[j] = max(sell[j], buy[j] + price);
        }
    }

    return sell[k];
}
```
