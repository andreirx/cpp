# Two Sum II - Input Array Is Sorted

**Difficulty:** Medium
**Frequency:** High
**Category:** Two Pointers, Array

## Problem Statement

Given a **1-indexed** array of integers `numbers` that is already **sorted in non-decreasing order**, find two numbers such that they add up to a specific `target` number.

Return the indices of the two numbers (1-indexed) as an integer array `[index1, index2]` where `1 <= index1 < index2 <= numbers.length`.

You may not use the same element twice. Your solution must use only **constant extra space**.

## Constraints

- `2 <= numbers.length <= 3 * 10^4`
- `-1000 <= numbers[i] <= 1000`
- `numbers` is sorted in **non-decreasing order**
- `-1000 <= target <= 1000`
- **Exactly one solution exists**

## Examples

### Example 1
```
Input: numbers = [2,7,11,15], target = 9
Output: [1,2]
Explanation: 2 + 7 = 9. So index1 = 1, index2 = 2. Return [1, 2].
```

### Example 2
```
Input: numbers = [2,3,4], target = 6
Output: [1,3]
```

### Example 3
```
Input: numbers = [-1,0], target = -1
Output: [1,2]
```

## Key Insight

The **sorted** property is the key differentiator from Two Sum I. With sorted input:
- We can use **two pointers** (O(1) space) instead of a hash map (O(n) space)
- Binary search is also possible but less efficient

## Interview Context

This tests whether you recognize that **sorted input enables two-pointer technique**. The O(1) space constraint explicitly forbids the hash map approach.
