# Minimum Window Substring

**Difficulty:** Hard
**Frequency:** High
**Category:** Sliding Window, HashMap

## Problem Statement

Given two strings `s` and `t` of lengths `m` and `n` respectively, return the **minimum window substring** of `s` such that every character in `t` (including duplicates) is included in the window.

If there is no such substring, return the empty string `""`.

The testcases will be generated such that the answer is **unique**.

## Constraints

- `m == s.length`
- `n == t.length`
- `1 <= m, n <= 10^5`
- `s` and `t` consist of uppercase and lowercase English letters

## Examples

### Example 1
```
Input: s = "ADOBECODEBANC", t = "ABC"
Output: "BANC"
Explanation: The minimum window substring "BANC" includes 'A', 'B', and 'C' from t.
```

### Example 2
```
Input: s = "a", t = "a"
Output: "a"
```

### Example 3
```
Input: s = "a", t = "aa"
Output: ""
Explanation: Both 'a's from t must be in the window.
```

## Follow-up

Could you find an algorithm that runs in O(m + n) time?

## Key Insight

This is the **canonical sliding window problem** with a constraint. Use two pointers:
- Expand `right` to satisfy the constraint
- Contract `left` while constraint is still satisfied
- Track minimum valid window

## Interview Context

This is a frequently asked question. Be ready to:
1. Explain the two-pointer/sliding window approach
2. Handle character frequencies (duplicates in t)
3. Optimize window validity checking
