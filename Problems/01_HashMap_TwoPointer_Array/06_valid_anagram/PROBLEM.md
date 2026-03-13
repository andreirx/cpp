# Valid Anagram

**Difficulty:** Easy
**Frequency:** High
**Category:** HashMap, String, Sorting

## Problem Statement

Given two strings `s` and `t`, return `true` if `t` is an anagram of `s`, and `false` otherwise.

An **anagram** is a word or phrase formed by rearranging the letters of a different word or phrase, typically using all the original letters exactly once.

## Constraints

- `1 <= s.length, t.length <= 5 * 10^4`
- `s` and `t` consist of lowercase English letters

## Examples

### Example 1
```
Input: s = "anagram", t = "nagaram"
Output: true
```

### Example 2
```
Input: s = "rat", t = "car"
Output: false
```

## Follow-up

What if the inputs contain Unicode characters? How would you adapt your solution to such a case?

## Key Insight

Two strings are anagrams if and only if they have the same character frequencies.

For lowercase English only: use array[26]
For Unicode: use hash map
