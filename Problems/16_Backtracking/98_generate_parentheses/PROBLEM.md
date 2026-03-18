# Generate Parentheses

**Difficulty:** Medium
**Frequency:** High
**Category:** Backtracking, String, Dynamic Programming
**LeetCode:** 22

## Problem Statement

Given `n` pairs of parentheses, write a function to generate all combinations of well-formed parentheses.

## Constraints

- `1 <= n <= 8`

## Examples

### Example 1
```
Input: n = 3
Output: ["((()))","(()())","(())()","()(())","()()()"]
```

### Example 2
```
Input: n = 1
Output: ["()"]
```

## Key Insight

This is **constrained backtracking** with open/close counters:

Invariants that must hold:
1. `open <= n` (can't have more than n open parens)
2. `close <= open` (can't close more than we've opened)

At each position, we have two choices:
- Add '(' if open < n
- Add ')' if close < open

The constraints ensure every generated string is valid.

## Why Backtracking?

Naive approach: Generate all 2^(2n) strings of '(' and ')', filter valid ones.

Backtracking: Only generate valid strings by enforcing constraints at each step.
- Never build invalid partial strings
- Pruning is built into the generation logic

## Interview Context

Classic problem testing:
- Constrained generation (not just enumeration)
- Understanding of parentheses validity
- Backtracking with multiple choice branches
- State management via counters
