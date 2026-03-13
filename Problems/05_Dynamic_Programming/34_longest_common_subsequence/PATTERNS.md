# Patterns to Recognize - Longest Common Subsequence

## Pattern Category
**Classic 2D String DP**

## Recognition Triggers

1. **"Common subsequence"** - Matching characters, not contiguous
2. **"Two strings"** - 2D DP
3. **"Longest"** - Maximization

## Key Insight

If characters match: extend from diagonal
If not: take max of excluding either character

```
if text1[i] == text2[j]:
    dp[i][j] = dp[i-1][j-1] + 1
else:
    dp[i][j] = max(dp[i-1][j], dp[i][j-1])
```

## The Template

```cpp
int longestCommonSubsequence(string text1, string text2) {
    int m = text1.length(), n = text2.length();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (text1[i-1] == text2[j-1]) {
                dp[i][j] = dp[i-1][j-1] + 1;
            } else {
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
            }
        }
    }

    return dp[m][n];
}
```

## Visual Example

```
text1 = "abcde", text2 = "ace"

    ""  a  c  e
""   0  0  0  0
a    0  1  1  1
b    0  1  1  1
c    0  1  2  2
d    0  1  2  2
e    0  1  2  3

LCS = "ace", length = 3
```

## Space Optimization

Only need previous row:
```cpp
vector<int> dp(n + 1, 0);
for (int i = 1; i <= m; i++) {
    int prev = 0;
    for (int j = 1; j <= n; j++) {
        int temp = dp[j];
        if (text1[i-1] == text2[j-1])
            dp[j] = prev + 1;
        else
            dp[j] = max(dp[j], dp[j-1]);
        prev = temp;
    }
}
```

## Time & Space Complexity

| Approach | Time | Space |
|----------|------|-------|
| 2D DP | O(m×n) | O(m×n) |
| 1D DP | O(m×n) | O(min(m,n)) |

## Reconstructing the LCS

Backtrack from dp[m][n]:
```cpp
if (text1[i-1] == text2[j-1]) → add to result, go diagonal
else → go to larger of up/left
```

## Common Mistakes

1. **0-indexed vs 1-indexed**: dp is 1-indexed, strings are 0-indexed
2. **Empty string handling**: First row and column are 0s
3. **Subsequence vs substring**: Substring must be contiguous

## Interview Discussion Points

1. **Classic 2D string DP**
   - Foundation for Edit Distance, SCS, etc.
   - Understand the recurrence relation deeply
   - Practice reconstructing the actual subsequence

2. **Why 1-indexed DP with 0-indexed strings?**
   - dp[0][...] and dp[...][0] are base cases (empty string)
   - Access string with text1[i-1] when dp index is i
   - Avoids boundary checking

3. **Space optimization tradeoff:**
   - 1D DP: Can't reconstruct the sequence easily
   - 2D DP: Can backtrack to get actual LCS
   - Mention both in interview

4. **Subsequence vs substring:**
   - Subsequence: characters don't need to be contiguous
   - Substring: must be contiguous
   - LCS = subsequence, different algorithm for substring

## C++11 Specific Notes

```cpp
#include <vector>
#include <string>
#include <algorithm>  // std::max

// Standard 2D DP (from Deep Dive)
int longestCommonSubsequence(std::string text1, std::string text2) {
    int m = text1.length(), n = text2.length();
    // Note: size() returns size_t, cast or use length() for int

    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));

    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (text1[i-1] == text2[j-1]) {
                dp[i][j] = dp[i-1][j-1] + 1;
            } else {
                dp[i][j] = std::max(dp[i-1][j], dp[i][j-1]);
            }
        }
    }
    return dp[m][n];
}
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **2D Table** | `std::vector<std::vector<int>>` | DP table |
| **String Length** | `.length()` or `.size()` | Get string size |
| **Max** | `std::max` | Transition function |
| **Char Access** | `text1[i-1]` | 0-indexed string vs 1-indexed DP |

**Classic DP:** LCS is foundational - understand it deeply before tackling Edit Distance.

## Related Problems

- Longest Common Substring (contiguous)
- Edit Distance
- Shortest Common Supersequence
- Minimum ASCII Delete Sum
