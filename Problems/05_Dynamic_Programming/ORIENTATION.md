# Dynamic Programming

## Relevance

Dynamic Programming (DP) solves problems by **breaking them into overlapping subproblems** and storing solutions to avoid recomputation. It's the key to solving optimization problems efficiently.

**In practice**: Resource optimization, scheduling, compression algorithms, diff algorithms (LCS), and any problem where you need to find "best" or "count all ways."

---

## C++ STL Tools

```cpp
#include <vector>          // DP tables
#include <algorithm>       // min, max
#include <climits>         // INT_MAX, INT_MIN
#include <string>          // String DP

// 1D DP table
std::vector<int> dp(n + 1, 0);

// 2D DP table
std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));

// Common initial values
dp[0] = 0;                  // Base case
dp[i] = INT_MAX;            // Minimization problems
dp[i] = INT_MIN;            // Maximization problems
dp[i] = -1;                 // Memoization (not computed)
```

---

## Detection Patterns

### DP Problem Signals
| Signal | Example |
|--------|---------|
| "**Count** the number of ways" | Climbing Stairs, Unique Paths |
| "**Minimum/Maximum** of something" | Coin Change, House Robber |
| "Can it be done?" (Yes/No) | Word Break, Partition Equal |
| "Longest/Shortest sequence" | LIS, LCS |
| "All possibilities, pick best" | Knapsack variants |
| **Optimal substructure** mentioned | Any optimization |
| **Overlapping subproblems** visible | Fibonacci-like recurrence |

### Keywords That Scream DP
- "ways", "paths", "combinations"
- "minimum cost", "maximum profit"
- "longest", "shortest"
- "subsequence" (not substring—that might be sliding window)
- "partition", "split"
- "can you achieve", "is it possible"

---

## How to Think About These Problems

### The DP Mental Model

```
1. IDENTIFY: What is a "state"? What information fully describes a subproblem?
2. RECURRENCE: How does the solution to a state depend on other states?
3. BASE CASE: What are the trivial cases?
4. ORDER: In what order should I fill the DP table?
5. ANSWER: Which cell contains the final answer?
```

### State Definition Patterns

```
1D State:
- dp[i] = answer for first i elements
- dp[i] = answer using elements up to index i
- dp[i] = answer for value/amount i

2D State:
- dp[i][j] = answer for first i of X and first j of Y
- dp[i][j] = answer from index i to index j
- dp[i][j] = answer with i items and capacity j
```

### Recurrence Pattern Examples

```
Fibonacci-like:       dp[i] = dp[i-1] + dp[i-2]
Unbounded choice:     dp[i] = min/max over all choices affecting i
String matching:      dp[i][j] = f(dp[i-1][j], dp[i][j-1], dp[i-1][j-1])
Interval DP:          dp[i][j] = f(dp[i][k], dp[k][j]) for all k
```

### Top-Down vs Bottom-Up

```
Top-Down (Memoization):
- Start from the final answer
- Recursively solve subproblems
- Cache results in a map/array
- More intuitive, handles sparse states well

Bottom-Up (Tabulation):
- Start from base cases
- Fill table in dependency order
- Usually faster (no recursion overhead)
- Easier to optimize space
```

---

## Solution Templates

### 1D DP: Climbing Stairs (Fibonacci Pattern)
```cpp
int climbStairs(int n) {
    if (n <= 2) return n;

    int prev2 = 1, prev1 = 2;  // dp[1] and dp[2]

    for (int i = 3; i <= n; i++) {
        int current = prev1 + prev2;
        prev2 = prev1;
        prev1 = current;
    }

    return prev1;
}
```

### 1D DP: Coin Change (Unbounded Knapsack)
```cpp
int coinChange(std::vector<int>& coins, int amount) {
    std::vector<int> dp(amount + 1, amount + 1);  // "infinity"
    dp[0] = 0;

    for (int i = 1; i <= amount; i++) {
        for (int coin : coins) {
            if (coin <= i) {
                dp[i] = std::min(dp[i], dp[i - coin] + 1);
            }
        }
    }

    return dp[amount] > amount ? -1 : dp[amount];
}
```

### 1D DP: House Robber (Non-adjacent Selection)
```cpp
int rob(std::vector<int>& nums) {
    if (nums.empty()) return 0;
    if (nums.size() == 1) return nums[0];

    int prev2 = nums[0];                    // dp[i-2]
    int prev1 = std::max(nums[0], nums[1]); // dp[i-1]

    for (int i = 2; i < nums.size(); i++) {
        int current = std::max(prev1, prev2 + nums[i]);
        prev2 = prev1;
        prev1 = current;
    }

    return prev1;
}
```

### 1D DP: Longest Increasing Subsequence
```cpp
int lengthOfLIS(std::vector<int>& nums) {
    int n = nums.size();
    std::vector<int> dp(n, 1);  // Each element is a subsequence of length 1

    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (nums[j] < nums[i]) {
                dp[i] = std::max(dp[i], dp[j] + 1);
            }
        }
    }

    return *std::max_element(dp.begin(), dp.end());
}

// O(n log n) version using binary search
int lengthOfLIS_fast(std::vector<int>& nums) {
    std::vector<int> tails;
    for (int num : nums) {
        auto it = std::lower_bound(tails.begin(), tails.end(), num);
        if (it == tails.end()) {
            tails.push_back(num);
        } else {
            *it = num;
        }
    }
    return tails.size();
}
```

### 2D DP: Longest Common Subsequence
```cpp
int longestCommonSubsequence(std::string& text1, std::string& text2) {
    int m = text1.size(), n = text2.size();
    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (text1[i-1] == text2[j-1]) {
                dp[i][j] = dp[i-1][j-1] + 1;
            } else {
                dp[i][j] = std::max(dp[i-1][j], dp[i][j-1]);
            }
        }
    }

    return dp[m][n];
}
```

### 2D DP: Unique Paths
```cpp
int uniquePaths(int m, int n) {
    std::vector<std::vector<int>> dp(m, std::vector<int>(n, 1));

    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            dp[i][j] = dp[i-1][j] + dp[i][j-1];
        }
    }

    return dp[m-1][n-1];
}

// Space-optimized to O(n)
int uniquePaths_optimized(int m, int n) {
    std::vector<int> dp(n, 1);

    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            dp[j] += dp[j-1];  // dp[j] already has value from previous row
        }
    }

    return dp[n-1];
}
```

### Top-Down (Memoization) Template
```cpp
std::unordered_map<int, int> memo;

int solve(int state) {
    // Base case
    if (state == BASE) return BASE_VALUE;

    // Check memo
    if (memo.count(state)) return memo[state];

    // Compute
    int result = /* combine subproblems */;

    // Store and return
    return memo[state] = result;
}
```

---

## Space Optimization

Many 2D DP problems can be reduced to 1D:

```cpp
// If dp[i][j] only depends on dp[i-1][...] and dp[i][j-1]:
// - Use single row
// - Process left-to-right or right-to-left based on dependency

// Example: 2D to 1D
// Before: dp[i][j] = dp[i-1][j] + dp[i][j-1]
// After:  dp[j] += dp[j-1]  (dp[j] already has "previous row" value)
```

---

## Common Mistakes

1. **Wrong base case**
   ```cpp
   // Coin change: dp[0] = 0, NOT 1 (0 coins to make amount 0)
   // Climbing stairs: dp[1] = 1, dp[2] = 2
   ```

2. **Off-by-one in table size**
   ```cpp
   // For amount 5, need dp[0] to dp[5] → size 6
   std::vector<int> dp(amount + 1);
   ```

3. **Wrong "infinity" value**
   ```cpp
   // INT_MAX is dangerous (adding to it overflows)
   dp[i] = std::min(dp[i], dp[i-coin] + 1);  // If dp[i-coin] = INT_MAX, overflow!

   // Use amount+1 or similar safe "infinity"
   std::vector<int> dp(amount + 1, amount + 1);
   ```

4. **Not handling impossible cases**
   ```cpp
   // After DP, check if result is valid
   return dp[amount] > amount ? -1 : dp[amount];
   ```

5. **Wrong iteration order**
   ```cpp
   // For unbounded knapsack: iterate amount outer, items inner
   // For 0/1 knapsack: iterate items outer, amount inner (right to left)
   ```

---

## Complexity Analysis

| Problem Type | Time | Space (optimized) |
|--------------|------|-------------------|
| Fibonacci-like | O(n) | O(1) |
| Coin Change | O(n × amount) | O(amount) |
| LCS | O(m × n) | O(min(m, n)) |
| LIS | O(n²) or O(n log n) | O(n) |
| Knapsack | O(n × W) | O(W) |

---

## DP Problem Categories

### 1D Linear DP
- Climbing Stairs, House Robber, Jump Game
- State: Position or accumulated value

### Knapsack Variants
- **0/1 Knapsack**: Each item once
- **Unbounded**: Each item unlimited (Coin Change)
- **Bounded**: Each item limited times

### String DP
- LCS, Edit Distance, Palindrome problems
- Usually 2D: dp[i][j] for prefixes

### Interval DP
- Matrix Chain Multiplication, Burst Balloons
- dp[i][j] = answer for interval [i, j]

### Grid DP
- Unique Paths, Min Path Sum
- dp[i][j] = answer to reach cell (i, j)

---

## Interview Tips

1. **Start with recurrence**: Write the mathematical relationship first
2. **Identify state clearly**: "dp[i] represents..."
3. **Trace through small example**: Verify your recurrence works
4. **Consider space optimization**: Mention it even if not implementing
5. **Handle edge cases**: Empty input, single element, impossible cases

---

## Problems in This Category

| # | Problem | DP Type | State |
|---|---------|---------|-------|
| 27 | Best Time Buy/Sell Stock | 1D | Min price so far |
| 28 | Climbing Stairs | 1D Fibonacci | Position |
| 29 | Coin Change | Unbounded Knapsack | Amount |
| 30 | Longest Increasing Subsequence | 1D + optimization | Position |
| 31 | Jump Game | 1D/Greedy | Position |
| 32 | Unique Paths | 2D Grid | Position |
| 33 | House Robber | 1D Non-adjacent | Position |
| 34 | Longest Common Subsequence | 2D String | Prefixes |
