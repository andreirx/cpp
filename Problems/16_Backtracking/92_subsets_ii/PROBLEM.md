# Subsets II

**Difficulty:** Medium
**Frequency:** High
**Category:** Backtracking, Duplicate Handling
**LeetCode:** 90

## Problem Statement

Given an integer array `nums` that may contain **duplicates**, return all possible subsets (the power set).

The solution set **must not** contain duplicate subsets. Return the solution in any order.

## Constraints

- `1 <= nums.length <= 10`
- `-10 <= nums[i] <= 10`

## Examples

### Example 1
```
Input: nums = [1,2,2]
Output: [[],[1],[1,2],[1,2,2],[2],[2,2]]
```

### Example 2
```
Input: nums = [0]
Output: [[],[0]]
```

### Example 3
```
Input: nums = [1,1,1]
Output: [[],[1],[1,1],[1,1,1]]
```

## Key Interview Insight

This problem combines two patterns:
1. **Subsets** (include/exclude, use `start` parameter)
2. **Duplicate handling** (sort + skip same-level duplicates)

The skip condition is slightly different from Permutations II:

```cpp
// Skip duplicate at SAME recursion level
if (i > start && nums[i] == nums[i-1]) continue;
```

Note: `i > start` (not `i > 0`). This checks if we're trying a duplicate after already trying the same value at this branch level. The first occurrence at each level is allowed; subsequent duplicates are skipped.
