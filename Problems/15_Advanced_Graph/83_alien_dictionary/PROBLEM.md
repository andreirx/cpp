# Alien Dictionary (LeetCode 269)

## Problem Statement

There is a new alien language that uses the English alphabet. However, the order of the letters is unknown to you.

You are given a list of strings `words` from the alien language's dictionary, where the strings in `words` are **sorted lexicographically** by the rules of this new language.

Derive the order of letters in this language. If the order is invalid, return an empty string. If there are multiple valid orderings, return any of them.

## Examples

### Example 1:
```
Input: words = ["wrt", "wrf", "er", "ett", "rftt"]

Output: "wertf"

Explanation:
Comparing adjacent words:
- "wrt" vs "wrf": t < f
- "wrf" vs "er": w < e
- "er" vs "ett": r < t
- "ett" vs "rftt": e < r

Order: w < e < r < t < f
One valid output: "wertf"
```

### Example 2:
```
Input: words = ["z", "x"]

Output: "zx"

Explanation:
- "z" vs "x": z < x
```

### Example 3:
```
Input: words = ["z", "x", "z"]

Output: "" (empty string)

Explanation:
- "z" < "x" (from words 1,2)
- "x" < "z" (from words 2,3)
This is a contradiction (cycle), so no valid ordering exists.
```

## Constraints

- 1 <= words.length <= 100
- 1 <= words[i].length <= 100
- words[i] consists of only lowercase English letters

## Key Observations

1. Each pair of adjacent words gives us ordering information
2. Compare character by character until first difference
3. The problem is building a directed graph and finding topological order
4. Cycle in graph = invalid ordering
5. Edge case: if word[i] is prefix of word[i+1], no information gained
6. Edge case: if word[i+1] is prefix of word[i], this is INVALID (e.g., ["abc", "ab"])

## Follow-up

1. What if you need to return ALL valid orderings?
2. How would you handle if some letters never appear? (They can go anywhere)
3. What is the time complexity in terms of total characters?
