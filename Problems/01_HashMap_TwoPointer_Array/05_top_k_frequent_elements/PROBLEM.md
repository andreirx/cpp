# Top K Frequent Elements

**Difficulty:** Medium
**Frequency:** High
**Category:** HashMap, Heap, Bucket Sort

## Problem Statement

Given an integer array `nums` and an integer `k`, return the `k` most frequent elements. You may return the answer in **any order**.

## Constraints

- `1 <= nums.length <= 10^5`
- `-10^4 <= nums[i] <= 10^4`
- `k` is in the range `[1, the number of unique elements in the array]`
- It is **guaranteed** that the answer is unique

## Examples

### Example 1
```
Input: nums = [1,1,1,2,2,3], k = 2
Output: [1,2]
```

### Example 2
```
Input: nums = [1], k = 1
Output: [1]
```

## Follow-up

Your algorithm's time complexity must be better than `O(n log n)`, where n is the array's size.

## Key Insight

Three approaches exist:
1. **Sort by frequency**: O(n log n) - doesn't meet follow-up
2. **Min-heap of size k**: O(n log k) - meets follow-up if k << n
3. **Bucket sort**: O(n) - optimal, uses frequencies as bucket indices

## Interview Context

Interviewers often ask about the **min-heap variant**. Know why we use a MIN-heap for TOP-k (we want to remove the smallest, keeping largest k).
