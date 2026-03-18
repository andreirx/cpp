# Word Break

**Difficulty:** Medium
**Frequency:** High
**Category:** DP with HashSet

## Problem Statement
Given a string `s` and a dictionary `wordDict` of strings, return `true` if `s` can be segmented into a space-separated sequence of one or more dictionary words.

The same word in the dictionary may be reused multiple times.

## Key Insight
`dp[i]` = true if `s[0..i-1]` can be segmented using dictionary words.
For each position, check all possible last words.

```cpp
bool wordBreak(string s, vector<string>& wordDict) {
    unordered_set<string> dict(wordDict.begin(), wordDict.end());
    int n = s.size();
    vector<bool> dp(n + 1, false);
    dp[0] = true;  // Empty string is valid

    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            if (dp[j] && dict.count(s.substr(j, i - j))) {
                dp[i] = true;
                break;
            }
        }
    }
    return dp[n];
}
```

Time O(n^2 * m) where m is average word length for substr, Space O(n + total dict size).
