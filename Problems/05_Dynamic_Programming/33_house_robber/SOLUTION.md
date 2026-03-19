# House Robber - Solution

## The Core Insight

At each house, choose: rob it (+ money, skip previous house) or skip it (keep previous best). The decision at house i depends only on houses i-1 and i-2.

## Recurrence Relation

```
dp[i] = max(dp[i-1], dp[i-2] + nums[i])
```

- `dp[i-1]`: Skip current house, keep best from previous
- `dp[i-2] + nums[i]`: Rob current house, add to best from two houses back

## Base Cases

```
dp[0] = nums[0]           // Rob first house
dp[1] = max(nums[0], nums[1])  // Best of first two
```

## Approach 1: DP Array

```cpp
int rob(vector<int>& nums) {
    int n = nums.size();
    if (n == 1) return nums[0];

    vector<int> dp(n);
    dp[0] = nums[0];
    dp[1] = max(nums[0], nums[1]);

    for (int i = 2; i < n; i++) {
        dp[i] = max(dp[i-1], dp[i-2] + nums[i]);
    }

    return dp[n-1];
}
```

**Time: O(n)**, **Space: O(n)**

## Approach 2: Space Optimized

Only need previous two values:

```cpp
int rob(vector<int>& nums) {
    int n = nums.size();
    if (n == 1) return nums[0];

    int prev2 = nums[0];
    int prev1 = max(nums[0], nums[1]);

    for (int i = 2; i < n; i++) {
        int curr = max(prev1, prev2 + nums[i]);
        prev2 = prev1;
        prev1 = curr;
    }

    return prev1;
}
```

**Time: O(n)**, **Space: O(1)**

## Walkthrough Example

```
nums = [2, 7, 9, 3, 1]

dp[0] = 2
dp[1] = max(2, 7) = 7
dp[2] = max(7, 2+9) = 11    // Rob houses 0 and 2
dp[3] = max(11, 7+3) = 11   // Skip house 3
dp[4] = max(11, 11+1) = 12  // Rob house 4

Answer: 12 (rob houses 0, 2, 4 → 2+9+1=12)
```

## Why Adjacent Constraint Matters

Without constraint: just sum all positive values.
With constraint: must make trade-offs between adjacent high-value houses.

```
nums = [100, 1, 100]
Without: 201
With: 200 (can't take middle house anyway, same)

nums = [100, 99, 100]
Without: 299
With: 200 (must skip one end)
```

## Edge Cases

1. **Single house**: Return nums[0]
2. **Two houses**: Return max of both
3. **All zeros**: Return 0
4. **All same values**: Rob every other house

## Variant: House Robber II (Circular)

Houses in a circle — first and last are adjacent.

**Solution**: Run House Robber I twice:
1. Houses 0 to n-2 (exclude last)
2. Houses 1 to n-1 (exclude first)

Return max of both.

### Why This Reduction Is Correct

The circular constraint adds one rule to the linear problem: houses 0 and n-1
cannot BOTH be robbed. Every valid circular solution falls into exactly one of
three cases:

1. **House 0 is robbed, house n-1 is not.** This is a valid solution within
   range [0, n-2] (where house n-1 is excluded from consideration).
2. **House n-1 is robbed, house 0 is not.** This is a valid solution within
   range [1, n-1] (where house 0 is excluded).
3. **Neither house 0 nor house n-1 is robbed.** This is a valid solution in
   BOTH ranges [0, n-2] and [1, n-1].

Running House Robber I on [0, n-2] finds the best among cases 1 and 3.
Running it on [1, n-1] finds the best among cases 2 and 3. The max of both
covers all three cases. No valid solution is missed, and no invalid solution
(robbing both 0 and n-1) is considered, because neither range includes both
endpoints.

```cpp
int rob(vector<int>& nums) {
    int n = nums.size();
    if (n == 1) return nums[0];

    return max(robRange(nums, 0, n-2), robRange(nums, 1, n-1));
}

int robRange(vector<int>& nums, int start, int end) {
    int prev2 = 0, prev1 = 0;
    for (int i = start; i <= end; i++) {
        int curr = max(prev1, prev2 + nums[i]);
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}
```

## Variant: House Robber III (Binary Tree)

Houses form a tree. Can't rob directly connected nodes.

```cpp
pair<int, int> robTree(TreeNode* node) {
    if (!node) return {0, 0};

    auto [leftRob, leftSkip] = robTree(node->left);
    auto [rightRob, rightSkip] = robTree(node->right);

    int rob = node->val + leftSkip + rightSkip;
    int skip = max(leftRob, leftSkip) + max(rightRob, rightSkip);

    return {rob, skip};
}
```

Return `{max money if we rob this node, max money if we skip this node}`.

## Mental Model

Think of it as a **state machine**:
- State A: Last action was "rob"
- State B: Last action was "skip"

From A: Must go to B (can't rob twice in a row)
From B: Can go to A or B

dp tracks the best value achievable in each state.
