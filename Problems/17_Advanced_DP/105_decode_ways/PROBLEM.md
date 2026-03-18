# Decode Ways

**Difficulty:** Medium
**Frequency:** High
**Category:** 1D DP

## Problem Statement
A message containing letters A-Z is encoded to numbers using: 'A' -> "1", 'B' -> "2", ..., 'Z' -> "26".

Given a string `s` containing only digits, return the number of ways to decode it.

## Key Insight
Classic 1D DP similar to climbing stairs, but with validity constraints.
Each position can use 1 or 2 digits, but must form a valid letter (1-26).

```cpp
int numDecodings(string s) {
    if (s.empty() || s[0] == '0') return 0;

    int n = s.size();
    vector<int> dp(n + 1, 0);
    dp[0] = 1;  // Empty string has one way
    dp[1] = 1;  // First char (already checked non-zero)

    for (int i = 2; i <= n; ++i) {
        // Single digit: s[i-1] must be 1-9
        if (s[i-1] != '0') {
            dp[i] += dp[i-1];
        }

        // Two digits: s[i-2:i] must be 10-26
        int twoDigit = (s[i-2] - '0') * 10 + (s[i-1] - '0');
        if (twoDigit >= 10 && twoDigit <= 26) {
            dp[i] += dp[i-2];
        }
    }

    return dp[n];
}
```

Time O(n), Space O(n) or O(1) with space optimization.
