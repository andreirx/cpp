# Subsets

**Difficulty:** Medium
**Frequency:** High
**Category:** Backtracking, Bit Manipulation
**LeetCode:** 78

## Problem Statement

Given an integer array `nums` of **unique** elements, return all possible subsets (the power set).

The solution set **must not** contain duplicate subsets. Return the solution in any order.

A subset is a selection of elements where:
- Order does NOT matter: {1,2} = {2,1}
- Each element can be included at most once

## Constraints

- `1 <= nums.length <= 10`
- `-10 <= nums[i] <= 10`
- All numbers in `nums` are **unique**

## Examples

### Example 1
```
Input: nums = [1,2,3]
Output: [[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]
```

### Example 2
```
Input: nums = [0]
Output: [[],[0]]
```

## Key Interview Insight

Subsets introduces the **Include/Exclude** pattern, fundamentally different from permutations:

```
For each element, make a binary decision:
  - INCLUDE it in current subset, OR
  - EXCLUDE it (skip to next element)
```

This creates a binary decision tree with 2^n leaf nodes (subsets).

The pattern difference:
- **Permutations**: "Which element goes in position i?" (n choices, then n-1, ...)
- **Subsets**: "Is element i included?" (2 choices per element)

This is also the basis for the **bit manipulation** approach: each subset maps to an n-bit binary number.
