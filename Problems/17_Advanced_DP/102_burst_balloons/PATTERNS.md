# Patterns to Recognize - Burst Balloons

## Pattern Category
**Interval DP / Reverse Thinking**

## Recognition Triggers

1. **"Removing elements changes neighbors"** - Dependency on remaining elements
2. **"Maximize/minimize over all orderings"** - Interval DP candidate
3. **"Product of neighbors"** - Boundary-dependent computation

## Key Insight

**Think in reverse**: Which balloon to burst LAST, not first.

Why reverse?
- Forward: After bursting i, neighbors of remaining balloons change - hard to track
- Reverse: "If k is last in interval, its neighbors are the interval boundaries" - stable

`dp[i][j]` = max coins from bursting all balloons in interval (i, j) exclusive
(meaning we burst balloons i+1, i+2, ..., j-1)

## The Template

```cpp
int maxCoins(vector<int>& nums) {
    int n = nums.size();

    // Pad with 1 at boundaries
    vector<int> arr(n + 2, 1);
    for (int i = 0; i < n; i++) arr[i + 1] = nums[i];

    vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));

    // Iterate by interval length
    for (int len = 1; len <= n; len++) {
        for (int i = 1; i + len <= n + 1; i++) {
            int j = i + len - 1;

            // k = last balloon to burst in [i, j]
            for (int k = i; k <= j; k++) {
                int coins = arr[i-1] * arr[k] * arr[j+1];
                dp[i][j] = max(dp[i][j], dp[i][k-1] + coins + dp[k+1][j]);
            }
        }
    }

    return dp[1][n];
}
```

## Why "Last Balloon" Works

When k is the LAST balloon to burst in interval [i, j]:
- All balloons in [i, k-1] are already burst
- All balloons in [k+1, j] are already burst
- k's neighbors are now arr[i-1] and arr[j+1] (the interval boundaries)
- This is STABLE - doesn't depend on burst order of other balloons

## Interval DP Pattern

```
for (int len = 1; len <= n; len++) {           // Increasing length
    for (int i = start; i + len <= end; i++) {  // All intervals of this length
        int j = i + len - 1;
        for (int k = i; k <= j; k++) {          // All split points
            dp[i][j] = optimize(dp[i][j], f(dp[i][k-1], dp[k+1][j], k));
        }
    }
}
```

## Time & Space Complexity

- Time: O(n^3) - three nested loops
- Space: O(n^2) - 2D DP table

## Common Mistakes

1. **Not padding with 1s**: Out-of-bounds treated as 1, must add dummy elements
2. **Forward thinking**: Trying to track "which balloons remain" is exponential
3. **Wrong interval semantics**: Clarify if dp[i][j] is inclusive or exclusive
4. **Missing base case**: dp[i][j] where j < i = 0 (empty interval)

## Why Forward Thinking Fails

Forward approach: "First burst balloon i, then recursively solve remaining"
Problem: After bursting i, neighbors change for ALL remaining balloons.
State explosion: Need to track which balloons are still present.

Reverse approach: "Balloon k bursts last, so its neighbors are boundaries"
No state explosion: Subproblems are just intervals.

## Recurrence Visualization

```
Interval [i, j], k = last balloon to burst:

  i-1   i   ...   k   ...   j   j+1
   |    |_________|_________|    |
   |         |         |         |
   |    dp[i][k-1]  dp[k+1][j]   |
   |_______________|_____________|
         coins when k bursts:
       arr[i-1] * arr[k] * arr[j+1]
```

## C++11 Specific Notes

```cpp
// 2D vector initialization
vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));

// Padded array with boundaries
vector<int> arr(n + 2, 1);  // All 1s initially
for (int i = 0; i < n; i++) arr[i + 1] = nums[i];

// Alternative: use reference to avoid copy
for (int i = 0; i < n; ++i) arr[i + 1] = nums[i];
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **DP Table** | `vector<vector<int>>` | 2D interval storage |
| **Padded Array** | `vector<int>(n+2, 1)` | Boundary handling |
| **Max** | `std::max` | Optimization |

## Related Problems

- Matrix Chain Multiplication - classic interval DP
- Minimum Cost to Merge Stones (LC 1000)
- Palindrome Partitioning II (LC 132)
- Optimal BST Construction
- Stone Game variants
