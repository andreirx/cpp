# Patterns to Recognize - Letter Combinations of Phone Number

## Pattern Category
**Cartesian Product Backtracking**

## Recognition Triggers

1. **"All combinations"** - Enumeration problem
2. **"Each position has multiple choices"** - Cartesian product
3. **"Digit to letter mapping"** - Lookup table pattern
4. **"Order matters across positions"** - Not a subset problem

## Core Backtracking Template

```cpp
void backtrack(int index, string& current) {
    if (index == digits.length()) {
        result.push_back(current);
        return;
    }

    string letters = mapping[digits[index]];
    for (char c : letters) {
        current.push_back(c);
        backtrack(index + 1, current);
        current.pop_back();
    }
}
```

## Cartesian Product Structure

```
digits = "23"
mapping: 2 -> "abc", 3 -> "def"

                 ""
        /        |        \
       a         b         c         <- choices for digit '2'
     / | \     / | \     / | \
    d  e  f   d  e  f   d  e  f      <- choices for digit '3'

Output: ad, ae, af, bd, be, bf, cd, ce, cf
```

## Why Backtracking (Not Nested Loops)?

Variable depth: Number of digits is not fixed at compile time.

```cpp
// This works only for KNOWN depth:
for (char c1 : map['2']) {
    for (char c2 : map['3']) {
        result.push_back({c1, c2});
    }
}

// Backtracking handles ANY depth
```

## Iterative Alternative

Build combinations level by level:

```cpp
vector<string> result = {""};
for (char digit : digits) {
    vector<string> newResult;
    for (string& s : result) {
        for (char c : mapping[digit]) {
            newResult.push_back(s + c);
        }
    }
    result = newResult;
}
```

## Time & Space Complexity

| Aspect | Value |
|--------|-------|
| Time | O(4^n * n) where n = digits.length |
| Space | O(n) recursion depth |

Why 4^n? Some digits map to 4 letters (7, 9).

## Common Mistakes

1. **Empty input**: Return empty array, not [""]
2. **Digit '1' or '0'**: No letters, should skip or handle
3. **String vs char**: Push back char, not string
4. **Not using reference**: Passing string by value is O(n) per call

## Related Problems

- Generate Parentheses (constrained choices)
- Combination Sum (variable depth selection)
- Word Search (grid-based letter selection)
