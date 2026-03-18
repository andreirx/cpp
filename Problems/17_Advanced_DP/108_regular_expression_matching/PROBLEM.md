# Regular Expression Matching

**Difficulty:** Hard
**Frequency:** High
**Category:** 2D DP

## Problem Statement
Given a string `s` and a pattern `p`, implement regular expression matching with support for '.' and '*'.

- '.' Matches any single character.
- '*' Matches zero or more of the preceding element.

The matching should cover the entire input string (not partial).

## Key Insight
2D DP where `dp[i][j]` = true if s[0:i] matches p[0:j].

The '*' case is complex:
- Zero occurrences: ignore pattern char and '*', check dp[i][j-2]
- One or more: if current char matches, check dp[i-1][j]

```cpp
bool isMatch(string s, string p) {
    int m = s.size(), n = p.size();
    vector<vector<bool>> dp(m + 1, vector<bool>(n + 1, false));
    dp[0][0] = true;

    // Handle patterns like a*, a*b*, a*b*c* that match empty string
    for (int j = 2; j <= n; j += 2) {
        if (p[j-1] == '*') dp[0][j] = dp[0][j-2];
    }

    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (p[j-1] == '*') {
                // Zero occurrences: skip char+*
                dp[i][j] = dp[i][j-2];
                // One or more: if matches, check without current s char
                if (p[j-2] == '.' || p[j-2] == s[i-1]) {
                    dp[i][j] = dp[i][j] || dp[i-1][j];
                }
            } else if (p[j-1] == '.' || p[j-1] == s[i-1]) {
                // Direct match or wildcard
                dp[i][j] = dp[i-1][j-1];
            }
        }
    }

    return dp[m][n];
}
```

Time O(m*n), Space O(m*n).
