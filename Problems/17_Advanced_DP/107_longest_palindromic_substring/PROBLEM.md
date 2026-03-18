# Longest Palindromic Substring

**Difficulty:** Medium
**Frequency:** Very High
**Category:** 2D DP or Expand Around Center

## Problem Statement
Given a string `s`, return the longest palindromic substring in `s`.

## Key Insight
Two main approaches:

1. **Expand Around Center**: For each possible center (2n-1 centers), expand outward while palindrome. O(n^2) time, O(1) space.

2. **2D DP**: Build table where `dp[i][j]` = true if s[i..j] is palindrome. Track longest. O(n^2) time and space.

```cpp
// Approach 1: Expand Around Center (Preferred)
string longestPalindrome(string s) {
    int start = 0, maxLen = 1;

    auto expand = [&](int left, int right) {
        while (left >= 0 && right < s.size() && s[left] == s[right]) {
            if (right - left + 1 > maxLen) {
                start = left;
                maxLen = right - left + 1;
            }
            --left;
            ++right;
        }
    };

    for (int i = 0; i < s.size(); ++i) {
        expand(i, i);      // Odd length
        expand(i, i + 1);  // Even length
    }

    return s.substr(start, maxLen);
}
```

Time O(n^2), Space O(1).
