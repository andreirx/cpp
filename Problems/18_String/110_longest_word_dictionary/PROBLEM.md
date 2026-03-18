# Longest Word in Dictionary

**Difficulty:** Medium
**LeetCode:** 720
**Category:** Trie, Hash Table, String

## Problem Statement

Given an array of strings `words` representing an English Dictionary, return the longest word in `words` that can be built one character at a time by other words in `words`.

If there is more than one possible answer, return the longest word with the smallest lexicographical order. If there is no answer, return the empty string.

## Constraints

- `1 <= words.length <= 1000`
- `1 <= words[i].length <= 30`
- `words[i]` consists of lowercase English letters.

## Examples

### Example 1
```
Input: words = ["w","wo","wor","worl","world"]
Output: "world"
Explanation: The word "world" can be built one character at a time by
"w", "wo", "wor", "worl".
```

### Example 2
```
Input: words = ["a","banana","app","appl","ap","apply","apple"]
Output: "apple"
Explanation: Both "apply" and "apple" can be built from other words.
However, "apple" is lexicographically smaller than "apply".
```

### Example 3
```
Input: words = ["abc","bc","ab","b"]
Output: ""
Explanation: No word can be built one character at a time.
"abc" requires "a" which doesn't exist.
```

## Key Interview Insight

The key insight is that a word can be "built" only if ALL its prefixes exist in the dictionary. This naturally maps to a Trie where we only explore paths where every node is marked as a complete word.
