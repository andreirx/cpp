# Patterns to Recognize - Regular Expression Matching

## Pattern Category
**2D DP / String Matching with Wildcards**

## Recognition Triggers

1. **"Pattern matching"** - Two-string comparison
2. **"'.' matches any"** - Single wildcard
3. **"'*' matches zero or more"** - Kleene star
4. **"Cover entire string"** - Full match required

## Key Insight

This is 2D DP on (string position, pattern position).
The complexity comes from '*' which can match 0, 1, 2, ... characters.

Key observation: '*' always follows another character. We handle "c*" as a unit.

## State Definition

`dp[i][j]` = true if s[0:i] matches p[0:j]
- i = number of characters from s consumed
- j = number of characters from p consumed

## Recurrence

```cpp
// Case 1: p[j-1] is '*'
if (p[j-1] == '*') {
    // Zero occurrences of p[j-2]: skip "c*" entirely
    dp[i][j] = dp[i][j-2];

    // One or more occurrences: if p[j-2] matches s[i-1]
    if (p[j-2] == '.' || p[j-2] == s[i-1]) {
        dp[i][j] = dp[i][j] || dp[i-1][j];
    }
}

// Case 2: p[j-1] is '.' or exact match
else if (p[j-1] == '.' || p[j-1] == s[i-1]) {
    dp[i][j] = dp[i-1][j-1];
}

// Case 3: No match
else {
    dp[i][j] = false;
}
```

## Base Cases

```cpp
dp[0][0] = true;  // Empty string matches empty pattern

// Empty string can match patterns like "a*", "a*b*", etc.
for (int j = 2; j <= n; j += 2) {
    if (p[j-1] == '*') {
        dp[0][j] = dp[0][j-2];
    }
}
```

## The Template

```cpp
bool isMatch(string s, string p) {
    int m = s.size(), n = p.size();
    vector<vector<bool>> dp(m + 1, vector<bool>(n + 1, false));

    // Base case: empty string matches empty pattern
    dp[0][0] = true;

    // Base case: patterns like a*, a*b* can match empty string
    for (int j = 2; j <= n; j += 2) {
        if (p[j-1] == '*') {
            dp[0][j] = dp[0][j-2];
        }
    }

    // Fill DP table
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (p[j-1] == '*') {
                // Use zero occurrences OR one-plus occurrences
                dp[i][j] = dp[i][j-2];
                if (p[j-2] == '.' || p[j-2] == s[i-1]) {
                    dp[i][j] = dp[i][j] || dp[i-1][j];
                }
            } else if (p[j-1] == '.' || p[j-1] == s[i-1]) {
                dp[i][j] = dp[i-1][j-1];
            }
        }
    }

    return dp[m][n];
}
```

## Understanding the '*' Transitions

```
Pattern: "a*" matching against string "aaa"

dp[i][j] where p[j-1]='*':

Zero occurrences: dp[i][j] = dp[i][j-2]
  "aaa" vs "a*" same as "aaa" vs "" (skip the "a*")

One or more: dp[i][j] = dp[i-1][j]
  "aaa" vs "a*" = does "aa" vs "a*" work? (consume one 'a' from s)
  This handles arbitrary repetition because:
  - dp[3]["a*"] checks dp[2]["a*"]
  - dp[2]["a*"] checks dp[1]["a*"]
  - dp[1]["a*"] checks dp[0]["a*"] = dp[0][""] = true
```

## Time & Space Complexity

- Time: O(m * n) where m = |s|, n = |p|
- Space: O(m * n) for DP table

Space can be optimized to O(n) using rolling array since each row only depends on previous row.

## Common Mistakes

1. **Off-by-one**: dp indices are 1-based, string indices are 0-based
2. **Missing base case**: Patterns like "a*b*" match empty string
3. **'*' handling**: Must check BOTH zero and one-or-more cases
4. **Precedence**: '.' before checking '*' (but '*' follows previous char)

## Edge Cases

```
s = "", p = ""        -> true
s = "", p = "a*"      -> true (zero occurrences)
s = "", p = "a*b*c*"  -> true (all zero occurrences)
s = "a", p = ".*"     -> true (. matches a, * repeats)
s = "ab", p = ".*"    -> true (.* can match anything)
s = "aab", p = "c*a*b" -> true (c* matches zero, a* matches aa)
```

## C++11 Specific Notes

```cpp
// 2D vector initialization (C++11)
vector<vector<bool>> dp(m + 1, vector<bool>(n + 1, false));

// String indexing (0-based)
char sc = s[i - 1];  // i is 1-based in DP
char pc = p[j - 1];  // j is 1-based in DP

// Logical OR shortcut
dp[i][j] = dp[i][j] || dp[i-1][j];
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **DP Table** | `vector<vector<bool>>` | 2D match state |
| **String access** | `string::operator[]` | Character comparison |
| **Size** | `string::size()` | Get lengths |

## Related Problems

- Wildcard Matching (simpler: * matches any sequence)
- Edit Distance (similar 2D DP structure)
- Distinct Subsequences
