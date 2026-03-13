# Contains Duplicate

**Difficulty:** Easy
**Frequency:** High
**Category:** Array, HashMap, Sorting

## Problem Statement

Given an integer array `nums`, return `true` if any value appears **at least twice** in the array, and return `false` if every element is distinct.

## Constraints

- `1 <= nums.length <= 10^5`
- `-10^9 <= nums[i] <= 10^9`

## Examples

### Example 1
```
Input: nums = [1,2,3,1]
Output: true
```

### Example 2
```
Input: nums = [1,2,3,4]
Output: false
```

### Example 3
```
Input: nums = [1,1,1,3,3,4,3,2,4,2]
Output: true
```

## Key Insight

This is the simplest duplicate detection problem. Use a hash set to track seen elements.

## Variations to Know

- Contains Duplicate II: duplicate within distance k
- Contains Duplicate III: difference at most t within distance k
