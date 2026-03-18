# Burst Balloons - Solution

## The Core Insight

**Think in reverse**: Instead of deciding which balloon to burst FIRST, decide which balloon to burst LAST in each interval.

Why? When you burst balloon i, the neighbors of remaining balloons change. But if you think "k is the LAST balloon in interval [i,j]", then when k bursts, all other balloons in [i,j] are already gone. K's neighbors are simply the interval boundaries: arr[i-1] and arr[j+1].

## What is Interval DP?

Interval DP is a paradigm for problems where the answer for a range [i, j] depends on
answers for sub-ranges. The defining characteristics:

1. **State is a contiguous interval**: dp[i][j] represents the answer for elements i through j
2. **Split point enumeration**: For each interval, try every possible way to divide it
3. **Build small to large**: Solve length-1 intervals first, then length-2, up to full range
4. **O(n^3) time**: Three nested loops — length, start position, split point

**Why build small to large?**

dp[i][j] depends on dp[i][k-1] and dp[k+1][j] for some split point k. Both sub-intervals
are strictly shorter than [i,j]. By processing intervals in order of increasing length,
all dependencies are satisfied when we need them.

This is the same principle as bottom-up DP in general: compute smaller subproblems before
larger ones. The "length" dimension plays the role that "index" plays in 1D DP.

**Classic interval DP problems:**

| Problem | dp[i][j] meaning | Split semantics |
|---|---|---|
| Burst Balloons | max coins bursting [i,j] | k = last balloon burst |
| Matrix Chain Mult | min multiplications | k = where to split the chain |
| Optimal BST | min search cost | k = root of subtree |
| Merge Stones | min cost to merge | k = where to split |
| Palindrome Partitioning II | min cuts for [i,j] | k = first cut position |

**Why the "last element" trick works for Burst Balloons:**

The standard interval DP split is "divide at k." But for Burst Balloons, the forward
division ("burst k first") creates a problem: after bursting k, the neighbors of remaining
balloons change. The remaining elements are no longer a contiguous interval — they're a
set with a gap.

The reverse approach ("k is the LAST balloon burst") fixes this. When k is last, all other
balloons in [i,j] are already gone. K's neighbors are the interval boundaries arr[i-1] and
arr[j+1], which are stable regardless of burst order. The sub-intervals [i,k-1] and
[k+1,j] are independent and contiguous.

## State Definition

`dp[i][j]` = maximum coins from bursting all balloons in interval [i, j] inclusive.

When balloon k is the last to burst in [i, j]:
- Left subproblem: burst all in [i, k-1], getting dp[i][k-1] coins
- Right subproblem: burst all in [k+1, j], getting dp[k+1][j] coins
- Finally burst k: get arr[i-1] * arr[k] * arr[j+1] coins

## Recurrence Relation

```
dp[i][j] = max over all k in [i, j] of:
    dp[i][k-1] + arr[i-1] * arr[k] * arr[j+1] + dp[k+1][j]
```

## Base Case

```
dp[i][j] = 0  when j < i  (empty interval, no balloons)
```

## Boundary Padding

Add dummy balloons with value 1 at both ends:
```
Original: [3, 1, 5, 8]
Padded:   [1, 3, 1, 5, 8, 1]  (indices 0 to n+1)
```

Now arr[0] = 1 and arr[n+1] = 1 handle out-of-bounds.

## Algorithm Steps

```
1. Create padded array: arr = [1, nums[0], nums[1], ..., nums[n-1], 1]
2. Initialize dp[n+2][n+2] = 0
3. For interval length len from 1 to n:
   For starting index i from 1 to n-len+1:
     j = i + len - 1
     For last balloon k from i to j:
       coins = arr[i-1] * arr[k] * arr[j+1]
       dp[i][j] = max(dp[i][j], dp[i][k-1] + coins + dp[k+1][j])
4. Return dp[1][n]
```

## Walkthrough Example

```
nums = [3, 1, 5, 8]
arr = [1, 3, 1, 5, 8, 1]  (padded)

Length 1 intervals (single balloons):
dp[1][1]: k=1, coins = arr[0]*arr[1]*arr[2] = 1*3*1 = 3
dp[2][2]: k=2, coins = arr[1]*arr[2]*arr[3] = 3*1*5 = 15
dp[3][3]: k=3, coins = arr[2]*arr[3]*arr[4] = 1*5*8 = 40
dp[4][4]: k=4, coins = arr[3]*arr[4]*arr[5] = 5*8*1 = 40

Length 2 intervals:
dp[1][2]:
  k=1: dp[0][0] + 1*3*5 + dp[2][2] = 0 + 15 + 15 = 30
  k=2: dp[1][1] + 1*1*5 + dp[3][2] = 3 + 5 + 0 = 8
  dp[1][2] = max(30, 8) = 30

dp[2][3]:
  k=2: 0 + 3*1*8 + 40 = 64
  k=3: 15 + 3*5*8 + 0 = 135
  dp[2][3] = 135

dp[3][4]:
  k=3: 0 + 1*5*1 + 40 = 45
  k=4: 40 + 1*8*1 + 0 = 48
  dp[3][4] = 48

Length 3 intervals:
dp[1][3]:
  k=1: 0 + 1*3*8 + 135 = 159
  k=2: 3 + 1*1*8 + 40 = 51
  k=3: 30 + 1*5*8 + 0 = 70
  dp[1][3] = 159

dp[2][4]:
  k=2: 0 + 3*1*1 + 48 = 51
  k=3: 15 + 3*5*1 + 40 = 70
  k=4: 135 + 3*8*1 + 0 = 159
  dp[2][4] = 159

Length 4 (full interval):
dp[1][4]:
  k=1: 0 + 1*3*1 + 159 = 162
  k=2: 3 + 1*1*1 + 48 = 52
  k=3: 30 + 1*5*1 + 40 = 75
  k=4: 159 + 1*8*1 + 0 = 167
  dp[1][4] = 167

Answer: 167
```

## Optimal Burst Order

From dp[1][4] = 167 with k=4:
- Burst [1,3] first (getting 159), then burst 4 (8*1*1=8)
- From dp[1][3] = 159 with k=1:
  - Burst [2,3] first (getting 135), then burst 1 (1*3*8=24)
- From dp[2][3] = 135 with k=3:
  - Burst [2,2] first (getting 15), then burst 3 (3*5*8=120)

Order: burst 2, then 3, then 1, then 4
Coins: 15 + 120 + 24 + 8 = 167

## Complexity Analysis

**Time: O(n^3)** - three nested loops

**Space: O(n^2)** - 2D DP table

## Why Forward Approach Fails

Forward: "Burst balloon i first"
- After bursting i, nums[i-1] and nums[i+1] become adjacent
- Need to track exactly which balloons remain - exponential states

Reverse: "Balloon k bursts last"
- All others already gone when k bursts
- K's neighbors are interval boundaries - no extra state needed

## C++ Implementation

```cpp
int maxCoins(vector<int>& nums) {
    int n = nums.size();

    // Pad with 1 at boundaries
    vector<int> arr(n + 2, 1);
    for (int i = 0; i < n; i++) arr[i + 1] = nums[i];

    // dp[i][j] = max coins for interval [i, j]
    vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));

    for (int len = 1; len <= n; len++) {
        for (int i = 1; i + len <= n + 1; i++) {
            int j = i + len - 1;

            for (int k = i; k <= j; k++) {
                int coins = arr[i-1] * arr[k] * arr[j+1];
                dp[i][j] = max(dp[i][j], dp[i][k-1] + coins + dp[k+1][j]);
            }
        }
    }

    return dp[1][n];
}
```

## Alternative: Top-Down with Memoization

```cpp
int burst(vector<int>& arr, vector<vector<int>>& memo, int i, int j) {
    if (i > j) return 0;
    if (memo[i][j] != -1) return memo[i][j];

    int result = 0;
    for (int k = i; k <= j; k++) {
        int coins = arr[i-1] * arr[k] * arr[j+1];
        int total = burst(arr, memo, i, k-1) + coins + burst(arr, memo, k+1, j);
        result = max(result, total);
    }

    return memo[i][j] = result;
}
```

## Edge Cases

1. **Single balloon**: Return nums[0] (neighbors are both 1)
2. **Two balloons**: Try both orders, take max
3. **All same values**: Any order gives same result
4. **Contains zeros**: Zero balloon gives 0 coins when burst
