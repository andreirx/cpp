# Patterns to Recognize - House Robber

## Pattern Category
**Linear DP with Exclusion Constraint**

## Recognition Triggers

1. **"Maximum amount"** - Optimization DP
2. **"Cannot rob adjacent"** - Exclusion constraint
3. **"Array of values"** - 1D DP

## Key Insight

At each house, choose:
1. Rob this house: prev2 + nums[i]
2. Skip this house: prev1

`dp[i] = max(dp[i-1], dp[i-2] + nums[i])`

## The Template

```cpp
int rob(vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;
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

## Visual Example

```
Houses: [2, 7, 9, 3, 1]

Index 0: prev2=2
Index 1: prev1=max(2,7)=7
Index 2: curr=max(7, 2+9)=11, prev2=7, prev1=11
Index 3: curr=max(11, 7+3)=11, prev2=11, prev1=11
Index 4: curr=max(11, 11+1)=12, prev2=11, prev1=12

Answer: 12 (rob houses 0, 2, 4)
```

## Time & Space Complexity

- Time: O(n)
- Space: O(1) with optimization

## Common Mistakes

1. **Base cases**: Handle n=0, n=1 separately
2. **Choosing vs skipping**: At index 1, choose max of first two houses
3. **Circular array**: House Robber II handles this differently

## Variation: Circular Houses (House Robber II)

Houses in a circle (first and last are adjacent):

```cpp
// Either skip first house OR skip last house
return max(rob(nums, 0, n-2), rob(nums, 1, n-1));
```

## Interview Discussion Points

1. **Why O(1) space is possible?**
   - Only need previous two states
   - Sliding window of states
   - Classic DP space optimization

2. **How to extend to House Robber II (circular)?**
   - Can't rob both first and last
   - Run twice: [0..n-2] and [1..n-1]
   - Take maximum

3. **How about House Robber III (tree)?**
   - DFS with state: rob this node or not
   - Return pair (rob, not_rob) from each subtree
   - Different pattern but same idea

4. **Why doesn't greedy work?**
   - Taking local max might block better global solution
   - [1, 100, 1] - greedy might miss 100

## C++11 Specific Notes

```cpp
#include <vector>
#include <algorithm>  // std::max

// Space-optimized solution
int rob(std::vector<int>& nums) {
    int prev2 = 0;  // dp[i-2]
    int prev1 = 0;  // dp[i-1]

    for (int num : nums) {  // Range-based for (C++11)
        int curr = std::max(prev1, prev2 + num);
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

// Full DP table (for understanding)
std::vector<int> dp(n);
dp[0] = nums[0];
dp[1] = std::max(nums[0], nums[1]);
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **DP Table** | `std::vector<int>` or two ints | O(n) vs O(1) space |
| **Max** | `std::max` | Transition function |
| **Iteration** | Range-based for | Clean C++11 syntax |

**From C++11 Deep Dive:** This is the canonical example of DP space optimization - reducing O(n) to O(1) by using only prev1 and prev2.

## Related Problems

- House Robber II (circular)
- House Robber III (binary tree)
- Delete and Earn
- Maximum Alternating Subsequence Sum
