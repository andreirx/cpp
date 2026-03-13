# Longest Repeating Character Replacement

**Difficulty:** Medium
**Frequency:** High
**Category:** Sliding Window, HashMap

## Problem Statement

You are given a string `s` and an integer `k`. You can choose any character of the string and change it to any other uppercase English character. You can perform this operation at most `k` times.

Return the length of the longest substring containing the same letter you can get after performing the above operations.

## Constraints

- `1 <= s.length <= 10^5`
- `s` consists of only uppercase English letters
- `0 <= k <= s.length`

## Examples

### Example 1
```
Input: s = "ABAB", k = 2
Output: 4
Explanation: Replace the two 'A's with two 'B's or vice versa.
```

### Example 2
```
Input: s = "AABABBA", k = 1
Output: 4
Explanation: Replace the one 'A' in the middle with 'B' and form "AABBBBA".
The substring "BBBB" has length 4.
```

## Key Insight

For a valid window of size `window_size`:
- We keep the most frequent character unchanged
- We need to change `window_size - max_freq` characters
- Valid if: `window_size - max_freq <= k`

The window is valid when we can convert all non-majority characters using at most k changes.
