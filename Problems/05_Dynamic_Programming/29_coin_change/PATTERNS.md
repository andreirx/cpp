# Patterns to Recognize - Coin Change

## Pattern Category
**Unbounded Knapsack / Minimum DP**

## Recognition Triggers

1. **"Minimum number of coins"** - Optimization DP
2. **"Make up amount"** - Target sum problem
3. **"Unlimited coins"** - Unbounded knapsack variant

## Key Insight

`dp[amount]` = minimum coins to make that amount

For each amount, try each coin:
```
dp[i] = min(dp[i], dp[i - coin] + 1)
```

## The Template

```cpp
int coinChange(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, INT_MAX);
    dp[0] = 0;

    for (int i = 1; i <= amount; i++) {
        for (int coin : coins) {
            if (coin <= i && dp[i - coin] != INT_MAX) {
                dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
    }

    return dp[amount] == INT_MAX ? -1 : dp[amount];
}
```

## Order of Loops

Two valid orderings:

```cpp
// 1. Amount first, then coins
for (int i = 1; i <= amount; i++)
    for (int coin : coins)

// 2. Coins first, then amount
for (int coin : coins)
    for (int i = coin; i <= amount; i++)
```

Both work because we want minimum, not counting permutations.

## Time & Space Complexity

- Time: O(amount × coins)
- Space: O(amount)

## Common Mistakes

1. **Not handling impossible case**: Return -1 if dp[amount] == INT_MAX
2. **Integer overflow**: Check `dp[i-coin] != INT_MAX` before adding
3. **Greedy doesn't work**: [1, 3, 4], amount=6 → greedy gives 4+1+1=3, optimal is 3+3=2

## Why Greedy Fails

```
Coins = [1, 3, 4], Amount = 6
Greedy: 4 + 1 + 1 = 3 coins
Optimal: 3 + 3 = 2 coins
```

## Variation: Number of Ways

Change `min` to `sum` for counting combinations:
```cpp
dp[i] += dp[i - coin]
```

## Interview Discussion Points

1. **Why not greedy?**
   - Counterexample: coins=[1,3,4], amount=6
   - Greedy picks 4+1+1=3 coins, optimal is 3+3=2 coins
   - DP explores all possibilities

2. **Why use amount+1 as "infinity" instead of INT_MAX?**
   - Safer: avoids integer overflow when adding +1
   - Semantic: impossible states need > amount coins
   - Alternative: check `dp[i-coin] != INT_MAX` before adding

3. **Top-down vs bottom-up?**
   - Bottom-up: iterative, better cache locality
   - Top-down: recursive with memoization, more intuitive
   - Both O(amount × coins) time

4. **Can we track which coins were used?**
   - Add `parent[i]` array storing which coin led to dp[i]
   - Backtrack from parent[amount] to reconstruct solution

## C++11 Specific Notes

```cpp
// STL Tools for DP
#include <vector>      // Dynamic 1D table
#include <algorithm>   // std::min
#include <climits>     // INT_MAX (or use amount+1)

// Initialize DP table (C++11 brace init)
std::vector<int> dp(amount + 1, amount + 1);
dp[0] = 0;

// Range-based for loop (C++11)
for (int coin : coins) {
    // Process each coin
}

// Using std::min for transition
dp[i] = std::min(dp[i], dp[i - coin] + 1);
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **DP Table** | `std::vector<int>` | Dynamic size, contiguous memory |
| **Initialization** | Constructor fill `(n, val)` | O(n) fill with default value |
| **Transition** | `std::min` | Optimized, may use branchless assembly |
| **Infinity** | `amount + 1` or `INT_MAX` | Safe "impossible" marker |

## Related Problems

- Coin Change II (count ways)
- Perfect Squares (coins are 1, 4, 9, 16, ...)
- Minimum Cost for Tickets
