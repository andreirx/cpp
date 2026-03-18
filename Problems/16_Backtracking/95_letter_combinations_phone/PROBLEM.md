# Letter Combinations of a Phone Number

**Difficulty:** Medium
**Frequency:** High
**Category:** Backtracking, String, Hash Map
**LeetCode:** 17

## Problem Statement

Given a string containing digits from `2-9` inclusive, return all possible letter combinations that the number could represent. Return the answer in **any order**.

A mapping of digits to letters (just like on the telephone buttons):

```
2 -> abc
3 -> def
4 -> ghi
5 -> jkl
6 -> mno
7 -> pqrs
8 -> tuv
9 -> wxyz
```

Note: 1 does not map to any letters.

## Constraints

- `0 <= digits.length <= 4`
- `digits[i]` is a digit in the range `['2', '9']`

## Examples

### Example 1
```
Input: digits = "23"
Output: ["ad","ae","af","bd","be","bf","cd","ce","cf"]
```

### Example 2
```
Input: digits = ""
Output: []
```

### Example 3
```
Input: digits = "2"
Output: ["a","b","c"]
```

## Key Insight

This is **Cartesian product via backtracking**:
- Each digit represents a set of possible letters
- We need all combinations: one letter from each digit's set
- Total combinations = product of set sizes (e.g., 3 * 3 = 9 for "23")

The backtracking structure:
1. At each level, pick one letter from current digit's mapping
2. Move to next digit
3. When all digits processed, save combination

## Interview Context

Classic interview question testing:
- Backtracking fundamentals
- String manipulation
- Mapping data structures
- Understanding of Cartesian products
