# Patterns to Recognize - Edit Distance

## Pattern Category
**2D String DP / Sequence Alignment**

## Recognition Triggers

1. **"Transform one string to another"** - String conversion problem
2. **"Insert, delete, replace operations"** - Edit operations
3. **"Minimum operations"** - Optimization DP

## Key Insight

`dp[i][j]` = minimum operations to convert `word1[0..i-1]` to `word2[0..j-1]`

Three choices at each position:
- Characters match: dp[i-1][j-1] (no cost)
- Replace: dp[i-1][j-1] + 1
- Delete from word1: dp[i-1][j] + 1
- Insert into word1: dp[i][j-1] + 1

## The Template

```cpp
int minDistance(string word1, string word2) {
    int m = word1.size(), n = word2.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1));

    // Base cases: transforming empty string
    for (int i = 0; i <= m; i++) dp[i][0] = i;  // Delete all
    for (int j = 0; j <= n; j++) dp[0][j] = j;  // Insert all

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (word1[i-1] == word2[j-1]) {
                dp[i][j] = dp[i-1][j-1];  // Match
            } else {
                dp[i][j] = 1 + min({
                    dp[i-1][j],    // Delete word1[i-1]
                    dp[i][j-1],    // Insert word2[j-1]
                    dp[i-1][j-1]   // Replace word1[i-1] with word2[j-1]
                });
            }
        }
    }
    return dp[m][n];
}
```

## DP Table Visualization

```
      ""  r  o  s
  ""   0  1  2  3
  h    1  1  2  3
  o    2  2  1  2
  r    3  2  2  2
  s    4  3  3  2
  e    5  4  4  3

word1 = "horse", word2 = "ros"
Answer: dp[5][3] = 3
```

## Operation Meaning

| Operation | DP Transition | Meaning |
|-----------|--------------|---------|
| Match | dp[i-1][j-1] | Characters equal, move diagonally, cost 0 |
| Replace | dp[i-1][j-1] + 1 | Change word1[i-1] to word2[j-1] |
| Delete | dp[i-1][j] + 1 | Remove word1[i-1], keep working on word2 |
| Insert | dp[i][j-1] + 1 | Add word2[j-1] to word1 |

## Time & Space Complexity

- Time: O(m * n)
- Space: O(m * n) or O(min(m, n)) with optimization

## Space-Optimized Version

Only need previous row:

```cpp
int minDistance(string word1, string word2) {
    int m = word1.size(), n = word2.size();
    if (m < n) { swap(word1, word2); swap(m, n); }  // Optimize space

    vector<int> prev(n + 1), curr(n + 1);
    for (int j = 0; j <= n; j++) prev[j] = j;

    for (int i = 1; i <= m; i++) {
        curr[0] = i;
        for (int j = 1; j <= n; j++) {
            if (word1[i-1] == word2[j-1]) {
                curr[j] = prev[j-1];
            } else {
                curr[j] = 1 + min({prev[j], curr[j-1], prev[j-1]});
            }
        }
        swap(prev, curr);
    }
    return prev[n];
}
```

## Common Mistakes

1. **Off-by-one indexing**: dp[i][j] uses word1[i-1] and word2[j-1]
2. **Missing base cases**: dp[i][0] = i, dp[0][j] = j
3. **Wrong min()**: C++11 min({a,b,c}) needs <algorithm> and initializer_list

## Why This Works

Edit distance has:
- **Optimal substructure**: Optimal alignment of X[1..i], Y[1..j] uses optimal alignments of prefixes
- **Overlapping subproblems**: Many prefix pairs computed repeatedly in naive recursion

## C++11 Specific Notes

```cpp
// min of 3 values with initializer list (C++11)
#include <algorithm>
int minVal = std::min({a, b, c});

// 2D vector initialization
vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

// Range-based iteration (if needed)
for (char c : word1) { ... }
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **DP Table** | `vector<vector<int>>` | 2D dynamic array |
| **Min of 3** | `std::min({a, b, c})` | C++11 initializer_list |
| **String access** | `word[i]` or `.at(i)` | Character lookup |

## Related Problems

- Longest Common Subsequence (LC 1143)
- Delete Operation for Two Strings (LC 583)
- Minimum ASCII Delete Sum for Two Strings (LC 712)
- Distinct Subsequences (LC 115)
- Wildcard Matching (LC 44)
