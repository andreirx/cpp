# Permutation in String

**Difficulty:** Medium
**Frequency:** High
**Category:** Sliding Window, HashMap

## Problem Statement

Given two strings `s1` and `s2`, return `true` if `s2` contains a permutation of `s1`, or `false` otherwise.

In other words, return `true` if one of `s1`'s permutations is the substring of `s2`.

## Constraints

- `1 <= s1.length, s2.length <= 10^4`
- `s1` and `s2` consist of lowercase English letters

## Examples

### Example 1
```
Input: s1 = "ab", s2 = "eidbaooo"
Output: true
Explanation: s2 contains one permutation of s1 ("ba").
```

### Example 2
```
Input: s1 = "ab", s2 = "eidboaoo"
Output: false
```

## Key Insight

A permutation of s1 in s2 is a substring of s2 with:
1. Same length as s1
2. Same character frequencies as s1

Use a **fixed-size sliding window** of size `len(s1)` and compare character frequencies.
