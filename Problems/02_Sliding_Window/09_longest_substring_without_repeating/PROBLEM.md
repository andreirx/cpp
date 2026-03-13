# Longest Substring Without Repeating Characters

**Difficulty:** Medium
**Frequency:** High
**Category:** Sliding Window, HashMap, String

## Problem Statement

Given a string `s`, find the length of the **longest substring** without repeating characters.

## Constraints

- `0 <= s.length <= 5 * 10^4`
- `s` consists of English letters, digits, symbols and spaces

## Examples

### Example 1
```
Input: s = "abcabcbb"
Output: 3
Explanation: The answer is "abc", with the length of 3.
```

### Example 2
```
Input: s = "bbbbb"
Output: 1
Explanation: The answer is "b", with the length of 1.
```

### Example 3
```
Input: s = "pwwkew"
Output: 3
Explanation: The answer is "wke", with the length of 3.
Note: "pwke" is a subsequence, not a substring.
```

## Key Insight

Use a **sliding window** that expands when characters are unique and contracts when duplicates are found. Track character positions to enable O(1) window adjustments.

## Interview Context

This is a classic interview question. The key is explaining the invariant: **the window always contains unique characters**.
