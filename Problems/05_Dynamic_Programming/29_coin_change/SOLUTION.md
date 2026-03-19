# Coin Change - Solution

## The Core Insight

To make amount `a`, we can use any coin `c` if `c ≤ a`. The minimum coins for `a` is 1 + minimum of all `dp[a - c]`.

## Recurrence Relation

```
dp[amount] = min over all coins c where c <= amount of (1 + dp[amount - c])
```

## Base Case

```
dp[0] = 0  // Zero coins needed for amount 0
```

## Approach 1: Bottom-Up DP

### Algorithm Steps

```
1. dp[amount + 1] initialized to infinity (impossible)
2. dp[0] = 0
3. For amount from 1 to target:
   For each coin:
     If coin <= amount AND dp[amount - coin] != infinity:
       dp[amount] = min(dp[amount], 1 + dp[amount - coin])
4. Return dp[target] if != infinity, else -1
```

### Walkthrough Example

```
coins = [1, 2, 5], amount = 11

dp[0] = 0
dp[1] = min(∞, 1+dp[0]) = 1          using coin 1
dp[2] = min(1+dp[1], 1+dp[0]) = 1    using coin 2
dp[3] = min(1+dp[2], 1+dp[1]) = 2    using coin 2+1
dp[4] = min(1+dp[3], 1+dp[2]) = 2    using coin 2+2
dp[5] = min(1+dp[4], 1+dp[3], 1+dp[0]) = 1  using coin 5
dp[6] = min(1+dp[5], 1+dp[4], 1+dp[1]) = 2  using coin 5+1
dp[7] = min(1+dp[6], 1+dp[5], 1+dp[2]) = 2  using coin 5+2
dp[8] = min(...) = 3    (5+2+1)
dp[9] = min(...) = 3    (5+2+2)
dp[10] = min(...) = 2   (5+5)
dp[11] = min(...) = 3   (5+5+1)

Answer: 3
```

## Complexity Analysis

**Time: O(amount × n)** where n = number of coin types

**Space: O(amount)** for dp array

## Approach 2: BFS (Shortest Path)

Think of amounts as nodes, coins as edges. Find shortest path from 0 to target.

```cpp
int coinChange(vector<int>& coins, int amount) {
    if (amount == 0) return 0;

    queue<int> q;
    vector<bool> visited(amount + 1, false);

    q.push(0);
    visited[0] = true;
    int steps = 0;

    while (!q.empty()) {
        steps++;
        int size = q.size();

        for (int i = 0; i < size; i++) {
            int curr = q.front(); q.pop();

            for (int coin : coins) {
                int next = curr + coin;
                if (next == amount) return steps;
                if (next < amount && !visited[next]) {
                    visited[next] = true;
                    q.push(next);
                }
            }
        }
    }

    return -1;
}
```

Same complexity but explores in BFS order.

## Why Greedy Fails

Greedy (always take largest coin) doesn't work:

```
coins = [1, 3, 4], amount = 6

Greedy: 4 + 1 + 1 = 3 coins
Optimal: 3 + 3 = 2 coins
```

## Edge Cases

1. **amount = 0**: Return 0 (no coins needed)
2. **No solution**: Return -1 (e.g., coins=[2], amount=3)
3. **Single coin**: Return amount/coin if divisible, else -1
4. **Coin equals amount**: Return 1

## C++ Implementation

```cpp
int coinChange(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, amount + 1);  // amount+1 as "infinity"
    dp[0] = 0;

    for (int a = 1; a <= amount; a++) {
        for (int coin : coins) {
            if (coin <= a) {
                dp[a] = min(dp[a], 1 + dp[a - coin]);
            }
        }
    }

    return dp[amount] > amount ? -1 : dp[amount];
}
```

## Why `amount + 1` as Infinity?

Maximum coins needed = amount (using all 1-coin if available). So `amount + 1` is safely unreachable.

## Variant: Count Number of Ways

If asked for number of **combinations** (not minimum):

```cpp
dp[0] = 1;  // One way to make 0
for (int coin : coins) {
    for (int a = coin; a <= amount; a++) {
        dp[a] += dp[a - coin];
    }
}
```

### Why Loop Order Controls Combinations vs Permutations

With the coin loop OUTSIDE and the amount loop INSIDE:

```cpp
for (int coin : coins) {          // For each coin denomination
    for (int a = coin; a <= amount; a++) {
        dp[a] += dp[a - coin];
    }
}
```

Each coin is considered in sequence. When processing coin `c`, we only add
ways that use coin `c` on top of solutions that used coins from earlier
iterations. Coin 5 is never revisited after we move to coin 10. This
produces combinations: {1,5} and {5,1} are the same combination, counted once.

With the amount loop OUTSIDE and the coin loop INSIDE:

```cpp
for (int a = 1; a <= amount; a++) {
    for (int coin : coins) {
        if (coin <= a) dp[a] += dp[a - coin];
    }
}
```

For each amount, we try ALL coins. Building amount 6 with coins {1,5}: we
count dp[5]+coin1 AND dp[1]+coin5 as separate entries. The order in which
coins are used matters — {1,5} and {5,1} are counted as two distinct ways.
This produces permutations.

**Concrete example** with coins = {1, 2}, amount = 3:

```
Outer-coin (combinations):
  Process coin 1: dp = [1, 1, 1, 1]   (only using 1s)
  Process coin 2: dp = [1, 1, 2, 2]   (add ways using 2)
  Result: 2 ways → {1,1,1} and {1,2}

Outer-amount (permutations):
  a=1: dp[1] += dp[0]=1  → dp = [1, 1, 0, 0]
  a=2: dp[2] += dp[1]=1, dp[2] += dp[0]=1  → dp = [1, 1, 2, 0]
  a=3: dp[3] += dp[2]=2, dp[3] += dp[1]=1  → dp = [1, 1, 2, 3]
  Result: 3 ways → {1,1,1}, {1,2}, {2,1}
```

The outer-coin order enforces a canonical ordering on coin usage (use all of
coin 1, then all of coin 2, etc.), which is what makes each combination
counted exactly once.

## Unbounded Knapsack Connection

Coin Change is a variant of **Unbounded Knapsack**:
- Coins = items with unlimited supply
- Amount = knapsack capacity
- Minimize count instead of maximize value
