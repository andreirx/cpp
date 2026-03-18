# Patterns to Recognize - Decode Ways

## Pattern Category
**1D DP with Validity Constraints / Fibonacci Variant**

## Recognition Triggers

1. **"Number of ways to..."** - Counting problem
2. **"Decode/Encode"** - Character mapping problem
3. **"String of digits"** - Positional processing
4. **"Previous 1 or 2 characters"** - Limited lookback like Fibonacci

## Key Insight

This is Climbing Stairs with constraints:
- Climbing stairs: at each step, take 1 or 2 steps
- Decode ways: at each position, take 1 or 2 digits IF VALID

Validity constraints:
- Single digit: must be 1-9 (not '0')
- Two digits: must be 10-26

## The Template

```cpp
int numDecodings(string s) {
    if (s.empty() || s[0] == '0') return 0;

    int n = s.size();
    vector<int> dp(n + 1, 0);
    dp[0] = 1;  // Base: empty prefix
    dp[1] = 1;  // Base: first char (already checked)

    for (int i = 2; i <= n; ++i) {
        // Option 1: Use single digit s[i-1]
        if (s[i - 1] != '0') {
            dp[i] += dp[i - 1];
        }

        // Option 2: Use two digits s[i-2:i]
        int twoDigit = (s[i - 2] - '0') * 10 + (s[i - 1] - '0');
        if (twoDigit >= 10 && twoDigit <= 26) {
            dp[i] += dp[i - 2];
        }
    }

    return dp[n];
}
```

## State Definition

`dp[i]` = number of ways to decode s[0:i] (first i characters)

## Recurrence Relation

```
dp[i] = 0 initially
If s[i-1] is valid single digit (1-9):
    dp[i] += dp[i-1]
If s[i-2:i] is valid two-digit (10-26):
    dp[i] += dp[i-2]
```

## Space Optimization

Since dp[i] only depends on dp[i-1] and dp[i-2], use two variables:

```cpp
int numDecodings(string s) {
    if (s.empty() || s[0] == '0') return 0;

    int prev2 = 1;  // dp[i-2]
    int prev1 = 1;  // dp[i-1]

    for (int i = 2; i <= s.size(); ++i) {
        int curr = 0;

        if (s[i - 1] != '0') {
            curr += prev1;
        }

        int twoDigit = (s[i - 2] - '0') * 10 + (s[i - 1] - '0');
        if (twoDigit >= 10 && twoDigit <= 26) {
            curr += prev2;
        }

        prev2 = prev1;
        prev1 = curr;
    }

    return prev1;
}
```

## Time & Space Complexity

- Time: O(n) - single pass
- Space: O(n) with array, O(1) with variables

## Common Mistakes

1. **Leading zero**: "0..." has 0 ways
2. **Isolated zero**: "10" is valid (J), "100" has 0 ways (stuck on '0')
3. **Two-digit range**: Must be 10-26, not 1-26 (leading zero issue)
4. **dp[0] = 1**: Empty string convention for counting

## Edge Cases

```
"0"      -> 0 (no valid decoding)
"10"     -> 1 ("J")
"12"     -> 2 ("AB" or "L")
"226"    -> 3 ("BBF", "BZ", "VF")
"06"     -> 0 (leading zero invalid)
"27"     -> 1 (only "BG", not 27)
"2101"   -> 1 ("UAA" only)
```

## Why dp[0] = 1?

The empty string has exactly one decoding: the empty message.
This is the multiplicative identity for counting:
- Ways to decode "" + valid_single = 1 * (ways for single)
- Without dp[0] = 1, we'd have no base for the recurrence

## C++11 Specific Notes

```cpp
// String indexing
char c = s[i];          // O(1) access
int digit = c - '0';    // Convert char to int

// Two-digit extraction
int twoDigit = (s[i-2] - '0') * 10 + (s[i-1] - '0');

// Alternative with substr (less efficient)
int twoDigit = stoi(s.substr(i-2, 2));
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **DP Table** | `std::vector<int>` | Dynamic array |
| **Digit conversion** | `char - '0'` | ASCII arithmetic |
| **String parsing** | `std::stoi` | Alternative (slower) |

## Comparison: Fibonacci vs Decode Ways

| Aspect | Fibonacci | Decode Ways |
|--------|-----------|-------------|
| Transition | Always both options | Conditional on validity |
| dp[0] | 0 or 1 | 1 (empty string) |
| dp[1] | 1 | 1 if s[0] != '0' |
| Complexity | O(n) | O(n) |

## Related Problems

- Climbing Stairs (simpler, no constraints)
- Decode Ways II (with '*' wildcard)
- Number of Ways to Reach Position
