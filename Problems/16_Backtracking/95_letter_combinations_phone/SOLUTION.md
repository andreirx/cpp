# Letter Combinations of a Phone Number - Solution

## The Core Insight

This is **Cartesian product generation**.

### What is a Cartesian Product?

The Cartesian product of sets A1, A2, ..., An is the set of ALL ordered tuples where the
i-th element comes from set Ai:

```
A1 × A2 × ... × An = { (a1, a2, ..., an) | a1 ∈ A1, a2 ∈ A2, ..., an ∈ An }
```

For this problem:
- Each digit maps to a set of letters (e.g., '2' → {a, b, c})
- The output is the Cartesian product of these sets
- Total combinations = |A1| * |A2| * ... * |An|

Why the product formula? At position 1, there are |A1| choices. For EACH of those, there
are |A2| choices at position 2. For EACH of those, |A3| choices at position 3. The total is
the product, not the sum — because choices at each position are independent.

Backtracking generates the Cartesian product because each recursion level corresponds to one
set (one digit), and the loop at that level iterates over all elements of that set. The
tree has depth = number of digits, and every root-to-leaf path is one tuple in the product.

## Approach 1: Backtracking (Recursive)

### Algorithm Steps

```
1. Create digit-to-letters mapping
2. Call backtrack(0, "")

backtrack(index, current):
  If index == digits.length():
    - Add current to result
    - Return

  For each letter in mapping[digits[index]]:
    - current.push(letter)
    - backtrack(index + 1, current)
    - current.pop()
```

### Walkthrough Example

```
digits = "23"
mapping: 2 -> "abc", 3 -> "def"

backtrack(0, "")
  letter='a': backtrack(1, "a")
    letter='d': backtrack(2, "ad") -> ADD "ad"
    letter='e': backtrack(2, "ae") -> ADD "ae"
    letter='f': backtrack(2, "af") -> ADD "af"
  letter='b': backtrack(1, "b")
    letter='d': backtrack(2, "bd") -> ADD "bd"
    letter='e': backtrack(2, "be") -> ADD "be"
    letter='f': backtrack(2, "bf") -> ADD "bf"
  letter='c': backtrack(1, "c")
    letter='d': backtrack(2, "cd") -> ADD "cd"
    letter='e': backtrack(2, "ce") -> ADD "ce"
    letter='f': backtrack(2, "cf") -> ADD "cf"

Result: ["ad","ae","af","bd","be","bf","cd","ce","cf"]
```

## Approach 2: Iterative (BFS-style)

Build combinations level by level:

```
Initial: [""]
After '2': ["a", "b", "c"]
After '3': ["ad","ae","af","bd","be","bf","cd","ce","cf"]
```

### Algorithm Steps

```
result = [""]
For each digit:
  newResult = []
  For each existing string s in result:
    For each letter in mapping[digit]:
      newResult.push(s + letter)
  result = newResult

Return result
```

## Comparison

| Aspect | Recursive | Iterative |
|--------|-----------|-----------|
| Space | O(n) stack | O(4^n) intermediate storage |
| Style | Natural for backtracking | BFS-like expansion |
| Control | Easy to add pruning | Harder to prune mid-way |

## Complexity Analysis

**Time:** O(4^n * n)
- 4^n combinations (worst case: digits 7 and 9 have 4 letters)
- n to build each string

**Space:**
- Recursive: O(n) call stack
- Iterative: O(4^n) for result storage (required regardless)

## Why No Pruning?

Unlike Combination Sum, there's no "invalid" partial path:
- Every path leads to a valid result
- No early termination opportunity
- Pure enumeration problem

## Mapping Implementation Options

### Array (Fastest)
```cpp
string mapping[] = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
string letters = mapping[digit - '0'];
```

### Hash Map (Flexible)
```cpp
unordered_map<char, string> mapping = {
    {'2', "abc"}, {'3', "def"}, ...
};
string letters = mapping[digit];
```

Array is faster (direct index), map is more readable.

## Edge Cases

1. **Empty input**: Return empty array `[]`, not `[""]`
2. **Single digit**: Return individual letters
3. **Digits 0 or 1**: Traditionally no letters (handle or ignore)
4. **Long input**: 4^4 = 256 combinations for 4 digits

## Variant: With Dictionary Filter

If asked to return only valid words:

```cpp
set<string> dictionary;  // Load from file

void backtrack(int index, string& current) {
    if (index == digits.length()) {
        if (dictionary.count(current)) {
            result.push_back(current);
        }
        return;
    }
    // ... same as before
}
```

This is the essence of T9 predictive text.
