# Combination Sum

**Difficulty:** Medium
**Frequency:** High
**Category:** Backtracking, Unbounded Selection
**LeetCode:** 39

## Problem Statement

Given an array of **distinct** integers `candidates` and a target integer `target`, return a list of all **unique combinations** of `candidates` where the chosen numbers sum to `target`. You may return the combinations in any order.

The **same** number may be chosen from `candidates` an **unlimited number of times**. Two combinations are unique if the frequency of at least one of the chosen numbers is different.

## Constraints

- `1 <= candidates.length <= 30`
- `2 <= candidates[i] <= 40`
- All elements of `candidates` are **distinct**
- `1 <= target <= 40`

## Examples

### Example 1
```
Input: candidates = [2,3,6,7], target = 7
Output: [[2,2,3],[7]]
Explanation:
2 + 2 + 3 = 7
7 = 7
These are the only two combinations.
```

### Example 2
```
Input: candidates = [2,3,5], target = 8
Output: [[2,2,2,2],[2,3,3],[3,5]]
```

### Example 3
```
Input: candidates = [2], target = 1
Output: []
```

## Key Interview Insight

This problem introduces **unbounded selection** (same element can be reused). The key modification to the backtracking template:

```cpp
// In standard subsets:
backtrack(i + 1, ...);  // Move to NEXT element

// In combination sum (unbounded):
backtrack(i, ...);      // STAY at current element (can reuse)
```

This single change allows repeated use of the same candidate. Combined with `start` parameter (prevents [3,2,2] when [2,2,3] exists), this generates all unique combinations.

The problem is closely related to the **Unbounded Knapsack** problem in dynamic programming.
