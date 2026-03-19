# Best Time to Buy and Sell Stock - Solution

## The Core Insight

To maximize profit selling on day i, we need to know the **minimum price before day i**. Track minimum as we scan, compute profit at each point.

## Why Not DP Table?

This is often labeled DP, but a simple single-pass tracking suffices. We only need one state: minimum price so far.

## Approach: Single Pass with Running Minimum

### Algorithm Steps

```
minPrice = infinity
maxProfit = 0

For each price:
  If price < minPrice:
    minPrice = price
  Else:
    profit = price - minPrice
    maxProfit = max(maxProfit, profit)

Return maxProfit
```

### Walkthrough Example

```
prices = [7, 1, 5, 3, 6, 4]

Day 0: price=7, minPrice=7, profit=0, maxProfit=0
Day 1: price=1, minPrice=1, profit=0, maxProfit=0
Day 2: price=5, profit=5-1=4, maxProfit=4
Day 3: price=3, profit=3-1=2, maxProfit=4
Day 4: price=6, profit=6-1=5, maxProfit=5
Day 5: price=4, profit=4-1=3, maxProfit=5

Return 5 (buy at 1, sell at 6)
```

## Complexity Analysis

**Time: O(n)** - single pass

**Space: O(1)** - only tracking minPrice and maxProfit

## Why This Works

For any selling day i, the best buying day is the day with minimum price in [0, i-1]. By maintaining running minimum, we have this information instantly.

```
maxProfit = max over all i of (prices[i] - min(prices[0..i-1]))
```

## Alternative: Kadane's Algorithm Perspective

Transform into **maximum subarray** problem:
- Compute daily changes: `changes[i] = prices[i] - prices[i-1]`
- Maximum sum subarray of changes = maximum profit

```
prices:  [7, 1, 5, 3, 6, 4]
changes: [   -6, 4, -2, 3, -2]

Kadane on changes:
  max ending here: -6, 4, 2, 5, 3
  max overall: 5

Subarray [4, -2, 3] = buy at day 1, sell at day 4.
```

### What Is Kadane's Algorithm?

Kadane's algorithm finds the maximum-sum contiguous subarray in O(n) time. It
maintains one state: the maximum sum of any subarray ENDING at the current
position.

```
maxEndingHere = max(nums[i], maxEndingHere + nums[i])
maxSoFar      = max(maxSoFar, maxEndingHere)
```

At each position, the decision is: extend the current subarray by including
`nums[i]`, or start a new subarray at `nums[i]`. If the accumulated sum is
negative, starting fresh is better — a negative prefix can only reduce a
future sum.

**Why it works:** Every maximum-sum subarray ends somewhere. By computing the
best subarray ending at EACH index and taking the overall maximum, we
exhaustively consider all candidates. The key is that `maxEndingHere` at
index `i` depends only on `maxEndingHere` at index `i-1` — this is the DP
substructure.

**Formal invariant:** After processing index `i`, `maxEndingHere` equals
`max over all j <= i of sum(nums[j..i])`, and `maxSoFar` equals
`max over all j <= k <= i of sum(nums[j..k])`.

**Connection to this problem:** Each daily change `prices[i] - prices[i-1]`
represents the profit or loss of holding the stock for one day. The sum of
changes from day `j` to day `k` telescopes:

```
(prices[j+1] - prices[j]) + (prices[j+2] - prices[j+1]) + ... + (prices[k] - prices[k-1])
= prices[k] - prices[j]
```

This is exactly the profit of buying on day `j` and selling on day `k`.
Finding the maximum contiguous subarray of changes is therefore equivalent to
finding the maximum single-transaction profit. The running-minimum approach
and Kadane's approach compute the same answer through different lenses.

This perspective shows why the problem is related to DP/Kadane's.

## Edge Cases

1. **Decreasing prices**: [7,6,4,3,1] → return 0 (no profitable trade)
2. **Single price**: [5] → return 0 (need two days)
3. **All same**: [3,3,3] → return 0
4. **Two prices**: [1,5] → return 4

## Common Mistakes

1. **Selling before buying**: The minimum must be before current day
2. **Returning negative profit**: If no profit possible, return 0

## C++ Implementation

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

## Variants

| Variant | Rule | Approach |
|---------|------|----------|
| Single transaction | This problem | Running min |
| Multiple transactions | Buy/sell any times | Sum all positive changes |
| k transactions | At most k buys | DP with k states |
| Cooldown | Wait 1 day after sell | State machine DP |
| Transaction fee | Fee per transaction | DP with fee deduction |
