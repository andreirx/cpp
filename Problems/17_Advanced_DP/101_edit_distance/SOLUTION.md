# Edit Distance - Solution

## The Core Insight

Think about the last characters of both strings:
- If they match: No operation needed for these, solve for rest
- If they don't match: Try all three operations, take minimum

`dp[i][j]` = minimum operations to convert `word1[0..i-1]` to `word2[0..j-1]`

## What is Two-String DP?

Edit distance belongs to a family of problems that operate on **two sequences** using a 2D
DP table where `dp[i][j]` represents the answer for prefixes `A[0..i-1]` and `B[0..j-1]`.

**The "last character" reasoning pattern:**

Every problem in this family has the same proof structure. To compute dp[i][j], examine what
happens with `A[i-1]` and `B[j-1]` (the last characters of the current prefixes):

1. They participate together somehow → depends on dp[i-1][j-1] (both consumed)
2. Only A's last character participates → depends on dp[i-1][j] (A shrinks)
3. Only B's last character participates → depends on dp[i][j-1] (B shrinks)

Each cell depends on at most 3 neighbors: diagonal, above, left. This is why space
optimization to O(min(m,n)) always works — you only need the previous row.

**Problems using this framework:**

| Problem | dp[i][j] meaning | Diagonal | Above | Left |
|---|---|---|---|---|
| Edit Distance | min ops A→B | match/replace | delete from A | insert into A |
| LCS | longest common subseq | match (extend) | skip A[i-1] | skip B[j-1] |
| Regex Matching | does A match pattern B | char match | — | — (special * logic) |
| Distinct Subsequences | ways B appears in A | match | skip A[i-1] | — |

The framework is always the same. Only the cell-level logic changes.

## Recurrence Relation

```
If word1[i-1] == word2[j-1]:
    dp[i][j] = dp[i-1][j-1]  // Match, no cost

Else:
    dp[i][j] = 1 + min(
        dp[i-1][j-1],  // Replace word1[i-1] with word2[j-1]
        dp[i-1][j],    // Delete word1[i-1]
        dp[i][j-1]     // Insert word2[j-1] into word1
    )
```

## Understanding the Operations

**Replace**: Change word1[i-1] to word2[j-1], then match remaining.
```
"hor" -> "ros": replace 'r' with 's' -> "hos" -> "ros"
Cost = 1 + dp["ho"]["ro"] = 1 + 1 = 2
```

**Delete**: Remove word1[i-1], match shorter word1 to same word2.
```
"hors" -> "ros": delete 'h' -> "ors" -> "ros"
Cost = 1 + dp["ors"]["ros"] = 1 + 2 = 3
```

**Insert**: Add word2[j-1] to word1, match word1 to shorter word2.
```
"" -> "ros": insert 'r' -> "r" -> "ros"
Cost = 1 + dp[""]["os"] = 1 + 2 = 3
```

## Base Cases

```
dp[i][0] = i  // Convert word1[0..i-1] to "": delete all i chars
dp[0][j] = j  // Convert "" to word2[0..j-1]: insert all j chars
```

## Walkthrough Example

```
word1 = "horse", word2 = "ros"

Build DP table:

      ""  r   o   s
  ""   0   1   2   3    <- insert all
  h    1   1   2   3
  o    2   2   1   2
  r    3   2   2   2
  s    4   3   3   2
  e    5   4   4   3    <- answer

dp[1][1]: 'h' vs 'r' -> 1 + min(dp[0][0], dp[0][1], dp[1][0])
                      = 1 + min(0, 1, 1) = 1 (replace)

dp[2][2]: 'o' vs 'o' -> match! dp[2][2] = dp[1][1] = 1

dp[5][3]: 'e' vs 's' -> 1 + min(dp[4][2], dp[4][3], dp[5][2])
                      = 1 + min(3, 2, 4) = 3

Answer: 3 operations
```

## Optimal Sequence

From dp[5][3] = 3, backtrack:
1. horse -> rorse (replace 'h' with 'r')
2. rorse -> rose (delete 'r')
3. rose -> ros (delete 'e')

## Complexity Analysis

**Time: O(m * n)** where m = len(word1), n = len(word2)

**Space: O(m * n)** for full DP table, or **O(min(m, n))** optimized

## Space-Optimized Implementation

Only need previous row:

```cpp
int minDistance(string word1, string word2) {
    int m = word1.size(), n = word2.size();

    // Ensure n is smaller for space optimization
    if (m < n) { swap(word1, word2); swap(m, n); }

    vector<int> prev(n + 1), curr(n + 1);

    // Base case: dp[0][j] = j
    for (int j = 0; j <= n; j++) prev[j] = j;

    for (int i = 1; i <= m; i++) {
        curr[0] = i;  // Base case: dp[i][0] = i

        for (int j = 1; j <= n; j++) {
            if (word1[i-1] == word2[j-1]) {
                curr[j] = prev[j-1];
            } else {
                curr[j] = 1 + min({prev[j-1], prev[j], curr[j-1]});
            }
        }
        swap(prev, curr);
    }

    return prev[n];
}
```

## Why Row-by-Row Works

Each cell dp[i][j] depends on:
- dp[i-1][j-1] (diagonal)
- dp[i-1][j] (above)
- dp[i][j-1] (left)

When computing row i:
- "above" = prev[j]
- "diagonal" = prev[j-1]
- "left" = curr[j-1] (already computed in this row)

## Edge Cases

1. **Empty word1**: Return len(word2) (insert all)
2. **Empty word2**: Return len(word1) (delete all)
3. **Equal strings**: Return 0 (no operations)
4. **Single character each**: Return 0 if equal, 1 if different

## Reconstructing the Operations

Add parent tracking to find actual operations:

```cpp
// During DP fill:
if (word1[i-1] == word2[j-1]) {
    parent[i][j] = MATCH;
} else {
    if (min_val == dp[i-1][j-1]) parent[i][j] = REPLACE;
    else if (min_val == dp[i-1][j]) parent[i][j] = DELETE;
    else parent[i][j] = INSERT;
}

// Backtrack from parent[m][n] to get operations
```

## C++ Implementation

```cpp
int minDistance(string word1, string word2) {
    int m = word1.size(), n = word2.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1));

    for (int i = 0; i <= m; i++) dp[i][0] = i;
    for (int j = 0; j <= n; j++) dp[0][j] = j;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (word1[i-1] == word2[j-1]) {
                dp[i][j] = dp[i-1][j-1];
            } else {
                dp[i][j] = 1 + min({dp[i-1][j-1], dp[i-1][j], dp[i][j-1]});
            }
        }
    }

    return dp[m][n];
}
```

## Variations

| Variant | Modification |
|---------|-------------|
| **Weighted operations** | Different costs for insert/delete/replace |
| **Only insert/delete** | Remove replace option (becomes LCS-based) |
| **Hamming distance** | No insert/delete, only replace, same length strings |
| **Damerau-Levenshtein** | Add transposition operation |
