# Patterns to Recognize - Valid Parentheses

## Pattern Category
**Stack for Matching Pairs**

## Recognition Triggers

1. **"Valid parentheses/brackets"** - Matching pairs
2. **"Open and close"** - LIFO matching → Stack
3. **"Nested correctly"** - Inner must close before outer

## Key Insight

- Opening bracket: push to stack
- Closing bracket: must match top of stack
- Valid if stack empty at end

## The Template

```cpp
bool isValid(string s) {
    stack<char> stk;
    unordered_map<char, char> pairs = {
        {')', '('}, {'}', '{'}, {']', '['}
    };

    for (char c : s) {
        if (c == '(' || c == '{' || c == '[') {
            stk.push(c);
        } else {
            if (stk.empty() || stk.top() != pairs[c]) {
                return false;
            }
            stk.pop();
        }
    }

    return stk.empty();
}
```

## Time & Space Complexity

- Time: O(n)
- Space: O(n) worst case (all opening brackets)

## Why Stack Works

LIFO nature matches nesting:
```
"({[]})"

Push ( → [(]
Push { → [(, {]
Push [ → [(, {, []
Pop for ] → [(, {]
Pop for } → [(]
Pop for ) → []
Empty → Valid!
```

## Common Mistakes

1. **Forgetting empty stack check**: `stk.empty()` before `stk.top()`
2. **Not checking stack empty at end**: `"((("` is invalid
3. **Wrong mapping direction**: Closing maps to opening

## Variations

| Variation | Change |
|-----------|--------|
| Minimum removes | BFS or stack counting |
| Longest valid | DP or stack with indices |
| Score of parentheses | Stack with values |
| Generate all valid | Backtracking |

## Interview Discussion Points

1. **Why stack, not counter?**
   - Counter works for single bracket type
   - Multiple types require matching (not just counting)
   - Stack preserves order of opening brackets

2. **Why check empty before top?**
   - `stk.top()` on empty stack is undefined behavior
   - Always guard with `stk.empty()` check

3. **Time/space optimization possible?**
   - Time: Already O(n), can't do better
   - Space: Need O(n) for worst case "(((("
   - If only "()" pairs: can use counter O(1) space

4. **Follow-up questions:**
   - What if we need to balance (add minimum chars)?
   - What if we need longest valid substring?

## C++11 Specific Notes

```cpp
#include <stack>
#include <unordered_map>
#include <string>

// Initialize map with brace initializer (C++11)
std::unordered_map<char, char> pairs = {
    {')', '('}, {'}', '{'}, {']', '['}
};

// Range-based for loop (C++11)
for (char c : s) { }

// Stack operations (no changes from C++98, but clean syntax)
std::stack<char> stk;
stk.push(c);
stk.top();   // Returns reference, UB if empty!
stk.pop();   // Void return - C++ quirk
stk.empty(); // Always check before top()
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Stack** | `std::stack<char>` | LIFO for nesting |
| **Mapping** | `std::unordered_map<char, char>` | O(1) pair lookup |
| **Iteration** | Range-based for | Clean C++11 syntax |

**C++ Stack Quirk:** `pop()` returns void, unlike Java. Use `top()` first, then `pop()`.

## Related Problems

- Longest Valid Parentheses
- Remove Invalid Parentheses
- Minimum Add to Make Parentheses Valid
- Score of Parentheses
