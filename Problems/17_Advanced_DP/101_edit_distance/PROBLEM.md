# Edit Distance (Levenshtein Distance)

**Difficulty:** Medium
**Frequency:** High
**Category:** 2D DP / String Transformation

## Problem Statement
Given two strings `word1` and `word2`, return the minimum number of operations required to convert `word1` to `word2`. Operations allowed:
- Insert a character
- Delete a character
- Replace a character

## Key Insight
Classic 2D DP. `dp[i][j]` = min operations to convert `word1[0..i-1]` to `word2[0..j-1]`.

```cpp
int minDistance(string word1, string word2) {
    int m = word1.size(), n = word2.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1));

    // Base cases
    for (int i = 0; i <= m; i++) dp[i][0] = i;  // Delete all
    for (int j = 0; j <= n; j++) dp[0][j] = j;  // Insert all

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (word1[i-1] == word2[j-1]) {
                dp[i][j] = dp[i-1][j-1];  // Match, no cost
            } else {
                dp[i][j] = 1 + min({
                    dp[i-1][j],    // Delete
                    dp[i][j-1],    // Insert
                    dp[i-1][j-1]   // Replace
                });
            }
        }
    }
    return dp[m][n];
}
```

Time O(mn), Space O(mn) or O(min(m,n)) optimized.
