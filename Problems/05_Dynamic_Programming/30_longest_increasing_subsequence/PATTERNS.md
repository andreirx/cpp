# Patterns to Recognize - Longest Increasing Subsequence

## Pattern Category
**Classic DP / Binary Search Optimization**

## Recognition Triggers

1. **"Longest subsequence"** - DP on sequences
2. **"Increasing"** - Order constraint
3. **"Not necessarily contiguous"** - Subsequence, not subarray

## Two Approaches

### 1. DP O(n²)

```cpp
int lengthOfLIS(vector<int>& nums) {
    int n = nums.size();
    vector<int> dp(n, 1);  // Each element is LIS of length 1

    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (nums[j] < nums[i]) {
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
    }

    return *max_element(dp.begin(), dp.end());
}
```

### 2. Binary Search O(n log n)

```cpp
int lengthOfLIS(vector<int>& nums) {
    vector<int> tails;  // tails[i] = smallest tail of LIS of length i+1

    for (int num : nums) {
        auto it = lower_bound(tails.begin(), tails.end(), num);
        if (it == tails.end()) {
            tails.push_back(num);
        } else {
            *it = num;
        }
    }

    return tails.size();
}
```

## Key Insight: Patience Sorting

The `tails` array represents tops of piles in patience solitaire.
- Each pile is sorted (descending from bottom)
- Number of piles = LIS length

## Time & Space Complexity

| Approach | Time | Space |
|----------|------|-------|
| DP | O(n²) | O(n) |
| Binary Search | O(n log n) | O(n) |

## Why Binary Search Works

`tails[i]` = smallest ending value of all LIS of length i+1

Property: `tails` is always sorted!
- If new number > all tails → extend LIS
- Otherwise → replace to allow potential longer sequence

## Common Mistakes

1. **DP: forgetting max over all dp[i]**: Answer isn't always dp[n-1]
2. **Binary Search: tails gives length, not actual sequence**
3. **Strictly increasing**: Use `<`, not `<=`

## Reconstructing the Actual Sequence

Need to track predecessors:
```cpp
vector<int> parent(n, -1);
// When updating dp[i] = dp[j] + 1, set parent[i] = j
// Backtrack from max index to reconstruct
```

## Interview Discussion Points

1. **When to use which approach?**
   - O(n²) DP: Clearer, good for explaining logic
   - O(n log n): Better for large inputs, show optimization skills
   - Know both implementations

2. **How does lower_bound help?**
   - `tails` is always sorted
   - `lower_bound` finds insertion point in O(log n)
   - Replace maintains sorted property

3. **What if we need the actual sequence?**
   - O(n²): Track parent pointers
   - O(n log n): Track indices more carefully
   - Backtrack to reconstruct

4. **Non-strictly increasing (LCS variant)?**
   - Use `upper_bound` instead of `lower_bound`
   - Or change `<` to `<=` in DP

## C++11 Specific Notes

```cpp
#include <vector>
#include <algorithm>  // lower_bound, max_element

// Binary search version - the STL trick
std::vector<int> tails;
for (int num : nums) {
    // lower_bound: first element >= num
    auto it = std::lower_bound(tails.begin(), tails.end(), num);
    if (it == tails.end()) {
        tails.push_back(num);
    } else {
        *it = num;  // Replace (iterator dereference)
    }
}
return tails.size();  // size_t, cast if needed

// DP version - max over all
return *std::max_element(dp.begin(), dp.end());
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Binary Search** | `std::lower_bound` | O(log n) find insertion point |
| **Result** | `std::max_element` | O(n) find max in DP table |
| **Container** | `std::vector<int>` | Dynamic size for tails |
| **Iterators** | Random access | Binary search requirement |

**Key insight from C++11 Deep Dive:** This is the canonical example of using `std::lower_bound` for O(n log n) optimization in DP.

## Related Problems

- Number of Longest Increasing Subsequence
- Increasing Triplet Subsequence
- Longest Increasing Subsequence II
- Russian Doll Envelopes (2D LIS)
