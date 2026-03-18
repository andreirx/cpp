# Generate Parentheses - Solution

## The Core Insight

Two counters track validity:
- `open`: number of '(' used so far
- `close`: number of ')' used so far

Constraints:
- `open <= n`: can't exceed n open parens
- `close <= open`: can't have more close than open at any point

These constraints guarantee every generated string is valid.

## Algorithm Steps

```
Call backtrack("", 0, 0, n)

backtrack(current, open, close, n):
  If current.length == 2*n:
    - Add current to result
    - Return

  If open < n:
    - current.push('(')
    - backtrack(current, open+1, close, n)
    - current.pop()

  If close < open:
    - current.push(')')
    - backtrack(current, open, close+1, n)
    - current.pop()
```

## Walkthrough Example (n = 2)

```
backtrack("", 0, 0, 2)
  open(0) < n(2): add '('
    backtrack("(", 1, 0, 2)
      open(1) < n(2): add '('
        backtrack("((", 2, 0, 2)
          open(2) == n(2): can't add '('
          close(0) < open(2): add ')'
            backtrack("(()", 2, 1, 2)
              open(2) == n(2): can't add '('
              close(1) < open(2): add ')'
                backtrack("(())", 2, 2, 2)
                  length(4) == 2*n(4): ADD "(())"
      close(0) < open(1): add ')'
        backtrack("()", 1, 1, 2)
          open(1) < n(2): add '('
            backtrack("()(", 2, 1, 2)
              close(1) < open(2): add ')'
                backtrack("()()", 2, 2, 2)
                  length(4) == 2*n(4): ADD "()()"
          close(1) == open(1): can't add ')'

Result: ["(())", "()()"]
```

## Why Constraints Guarantee Validity

### Constraint: close < open

At any prefix of the string:
- Number of '(' >= number of ')'
- This is the definition of a valid prefix

Invalid: "())" has close(2) > open(1) at position 3
- Our constraint prevents this: when open=1, close=1, we can't add ')'

### Constraint: open <= n

Ensures we use exactly n '(' in total.
Combined with close < open, ensures exactly n ')'.

## Complexity Analysis

**Time:** O(4^n / sqrt(n))
- Number of valid strings is the n-th Catalan number
- C(n) ~ 4^n / (sqrt(pi * n) * (n + 1))
- Each string takes O(n) to construct

**Space:** O(n)
- Recursion depth = 2n
- Current string length = 2n

## Alternative: Iterative BFS

```cpp
vector<string> result;
queue<tuple<string, int, int>> q;
q.push({"", 0, 0});

while (!q.empty()) {
    auto [s, open, close] = q.front();
    q.pop();

    if (s.length() == 2 * n) {
        result.push_back(s);
        continue;
    }

    if (open < n) q.push({s + "(", open + 1, close});
    if (close < open) q.push({s + ")", open, close + 1});
}
```

BFS generates strings in length order, but uses more memory.

## Catalan Number Connection

The count of valid parentheses strings equals Catalan numbers:

```
C(n) = C(2n, n) / (n + 1)
     = (2n)! / (n! * (n + 1)!)

n | C(n)
--|------
1 | 1
2 | 2
3 | 5
4 | 14
5 | 42
6 | 132
7 | 429
8 | 1430
```

### Why Catalan Numbers Count Valid Parentheses

The connection becomes clear through the **lattice path interpretation**.

Map each valid parenthesis string to a path on a grid:
- `(` = move right (add 1 to x)
- `)` = move up (add 1 to y)

A string with n pairs has n right moves and n up moves, ending at point (n, n).

The constraint `close <= open` at every prefix means: at every point along the path,
the number of up-moves never exceeds the number of right-moves. Geometrically, this
means the path **never crosses above the diagonal** y = x.

```
y
3 |       /--*
  |      /
2 |   /--
  |  /
1 | /
  |/
0 *-----------
  0  1  2  3   x

Path for "(())" = right, right, up, up: stays below diagonal.
Path for "())(" = right, up, up, right: crosses diagonal at step 3 → INVALID.
```

The total number of paths from (0,0) to (n,n) without crossing the diagonal is:

```
C(n) = C(2n, n) - C(2n, n-1) = C(2n, n) / (n+1)
```

The subtraction `C(2n, n) - C(2n, n-1)` comes from the **reflection principle**: paths
that DO cross the diagonal can be reflected across y = x+1 to create a bijection with
paths from (0,0) to (n-1, n+1). There are C(2n, n-1) such paths. Subtracting them from
the total C(2n, n) unrestricted paths gives exactly the Catalan number.

Catalan numbers also count:
- Binary trees with n internal nodes
- Full binary trees with n+1 leaves
- Paths from (0,0) to (n,n) staying below diagonal

## Extension: Multiple Bracket Types

For `()`, `[]`, `{}`:

```cpp
void backtrack(string& s, stack<char>& stk, int remaining) {
    if (remaining == 0 && stk.empty()) {
        result.push_back(s);
        return;
    }

    // Try opening any bracket
    for (char open : {'(', '[', '{'}) {
        if (remaining > 0) {
            s.push_back(open);
            stk.push(open);
            backtrack(s, stk, remaining - 1);
            stk.pop();
            s.pop_back();
        }
    }

    // Try closing if matching
    if (!stk.empty()) {
        char close = matchingClose(stk.top());
        s.push_back(close);
        char top = stk.top();
        stk.pop();
        backtrack(s, stk, remaining);
        stk.push(top);
        s.pop_back();
    }
}
```

## Edge Cases

1. **n = 0**: Return empty array (no pairs means no parentheses)
2. **n = 1**: Return ["()"]
3. **Large n (8)**: 1430 strings, still fast
