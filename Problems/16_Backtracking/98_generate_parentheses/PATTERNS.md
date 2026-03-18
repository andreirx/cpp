# Patterns to Recognize - Generate Parentheses

## Pattern Category
**Constrained Backtracking with Counters**

## Recognition Triggers

1. **"Generate all valid"** - Constrained enumeration
2. **"Well-formed/balanced"** - Validity constraints
3. **"n pairs"** - Fixed total count
4. **"Parentheses/brackets"** - Stack-based validity

## Core Backtracking Template

```cpp
void backtrack(string& current, int open, int close, int n) {
    if (current.length() == 2 * n) {
        result.push_back(current);
        return;
    }

    if (open < n) {
        current.push_back('(');
        backtrack(current, open + 1, close, n);
        current.pop_back();
    }

    if (close < open) {
        current.push_back(')');
        backtrack(current, open, close + 1, n);
        current.pop_back();
    }
}
```

## The Two Constraints

### Constraint 1: open <= n
Cannot use more than n open parentheses.
```
n = 2
"(((" is invalid - can't add 3rd '('
```

### Constraint 2: close <= open
Cannot close more than we've opened (would create invalid prefix).
```
"())" is invalid - 2 close, 1 open
"(()" is valid - 1 close, 2 open
```

## Decision Tree Visualization

```
n = 2
                        ""
                        |
                       "("  (open=1, close=0)
                      /   \
                   "(("    "()"
                   /         \
                "(()"       "()()"
                /              |
              "(())"       DONE!
                |
              DONE!

Valid: "(())", "()()"
```

## Why Not Generate-and-Filter?

### Generate-and-Filter (Naive)
```cpp
// Generate all 2^(2n) strings
// Filter valid ones using stack
// For n=4: 256 strings, only 14 valid = 95% waste
```

### Constrained Backtracking
```cpp
// Only generate valid strings
// Never create invalid prefix
// For n=4: exactly 14 recursive paths
```

## Catalan Numbers

The number of valid parentheses strings for n pairs is the n-th Catalan number:
```
C(n) = (2n)! / ((n+1)! * n!)

n=1: 1
n=2: 2
n=3: 5
n=4: 14
n=5: 42
n=6: 132
n=7: 429
n=8: 1430
```

## Time Complexity

O(4^n / sqrt(n)) - bounded by Catalan number growth
- Each valid string has length 2n
- Number of strings is C(n)
- Total work: O(C(n) * n)

## Alternative: Iterative with Stack

```cpp
stack<tuple<string, int, int>> stk;
stk.push({"", 0, 0});

while (!stk.empty()) {
    auto [s, open, close] = stk.top();
    stk.pop();

    if (s.length() == 2 * n) {
        result.push_back(s);
        continue;
    }

    if (close < open) stk.push({s + ")", open, close + 1});
    if (open < n) stk.push({s + "(", open + 1, close});
}
```

## Common Mistakes

1. **Wrong constraint order**: Check `open < n` before `close < open`
2. **Using `close <= open`**: Should be strictly `<` for close
3. **Forgetting to backtrack**: Must pop_back after recursion
4. **Length check off by one**: Total length is 2*n, not n

## Related Problems

- Valid Parentheses (validate, not generate)
- Longest Valid Parentheses (DP)
- Different Ways to Add Parentheses (expression parsing)
- Remove Invalid Parentheses (BFS)
