# Valid Parentheses - Solution

## The Core Insight

Opening brackets must be closed in **reverse order** of opening. This is exactly what a stack provides - LIFO (Last In, First Out).

## Approach: Stack Matching

### Algorithm Steps

```
1. For each character:
   a. If opening bracket: push to stack
   b. If closing bracket:
      - If stack empty: return false (nothing to match)
      - If top doesn't match: return false
      - Pop matching opening bracket
2. Return stack.empty() (all brackets matched)
```

### Walkthrough Example

```
s = "{[]}"

'{': push → stack = ['{']
'[': push → stack = ['{', '[']
']': top='[' matches ']' → pop → stack = ['{']
'}': top='{' matches '}' → pop → stack = []

Stack empty at end → return true
```

```
s = "([)]"

'(': push → stack = ['(']
'[': push → stack = ['(', '[']
')': top='[' doesn't match ')' → return false
```

## C++ Implementation

```cpp
bool isValid(string s) {
    stack<char> st;
    unordered_map<char, char> pairs = {
        {')', '('},
        {']', '['},
        {'}', '{'}
    };

    for (char c : s) {
        if (pairs.count(c)) {  // Closing bracket
            if (st.empty() || st.top() != pairs[c]) {
                return false;
            }
            st.pop();
        } else {  // Opening bracket
            st.push(c);
        }
    }

    return st.empty();
}
```

## Complexity Analysis

**Time: O(n)** - single pass through string

**Space: O(n)** - worst case all opening brackets

## Edge Cases

1. **Empty string**: Return true (vacuously valid)
2. **Single bracket**: Return false
3. **All opening**: Return false (stack not empty)
4. **All closing**: Return false (stack empty when matching)
5. **Nested**: "(([]))" → true

## Common Mistakes

1. **Not checking stack empty before top()**: Causes undefined behavior
2. **Forgetting to check stack empty at end**: "(()" should be false
3. **Wrong pairing logic**: Ensure correct bracket pairs

## Alternative: Counter for Single Type

If only one bracket type (e.g., only parentheses):

```cpp
bool isValid(string s) {
    int count = 0;
    for (char c : s) {
        if (c == '(') count++;
        else {
            if (count == 0) return false;
            count--;
        }
    }
    return count == 0;
}
```

But this doesn't work for multiple types - need stack for proper nesting.

## Why Stack is Perfect

Consider "([])" vs "([)]":
- "([])" - [ opened after (, must close before )
- "([)]" - [ opened after (, but ) closes before ]

Stack enforces this ordering naturally - most recent opening must close first.

## Variant: Generate All Valid Combinations

Given n pairs, generate all valid combinations:

```cpp
void generate(int open, int close, string current, vector<string>& result) {
    if (open == 0 && close == 0) {
        result.push_back(current);
        return;
    }
    if (open > 0) generate(open-1, close, current+'(', result);
    if (close > open) generate(open, close-1, current+')', result);
}
```
