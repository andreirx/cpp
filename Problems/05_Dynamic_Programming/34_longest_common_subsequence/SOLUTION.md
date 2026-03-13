# Longest Common Subsequence - Solution

## The Core Insight

Compare characters at current positions. If they match, extend the LCS from both previous positions. If not, take the better of excluding either character.

## Recurrence Relation

```
If text1[i-1] == text2[j-1]:
  dp[i][j] = dp[i-1][j-1] + 1
Else:
  dp[i][j] = max(dp[i-1][j], dp[i][j-1])
```

## Base Cases

```
dp[0][j] = 0  // Empty text1 has no common subsequence
dp[i][0] = 0  // Empty text2 has no common subsequence
```

## Approach 1: 2D DP Table

### Algorithm Steps

```
1. dp[m+1][n+1] initialized to 0
2. For i from 1 to m:
   For j from 1 to n:
     If text1[i-1] == text2[j-1]:
       dp[i][j] = dp[i-1][j-1] + 1
     Else:
       dp[i][j] = max(dp[i-1][j], dp[i][j-1])
3. Return dp[m][n]
```

### Walkthrough Example

```
text1 = "abcde", text2 = "ace"

    ""  a  c  e
""   0  0  0  0
a    0  1  1  1
b    0  1  1  1
c    0  1  2  2
d    0  1  2  2
e    0  1  2  3

Answer: 3 (subsequence "ace")
```

### How to Read the Table

- dp[i][j] = LCS of text1[0..i-1] and text2[0..j-1]
- Diagonal increase: characters matched
- Copy from left or above: character didn't match

## Approach 2: Space Optimized (1D Array)

```cpp
int longestCommonSubsequence(string text1, string text2) {
    int m = text1.size(), n = text2.size();
    vector<int> dp(n + 1, 0);

    for (int i = 1; i <= m; i++) {
        int prev = 0;  // dp[i-1][j-1]
        for (int j = 1; j <= n; j++) {
            int temp = dp[j];  // Save before overwriting
            if (text1[i-1] == text2[j-1]) {
                dp[j] = prev + 1;
            } else {
                dp[j] = max(dp[j], dp[j-1]);
            }
            prev = temp;
        }
    }

    return dp[n];
}
```

**Time: O(m × n)**, **Space: O(min(m, n))**

## Recovering the Actual LCS

Backtrack from dp[m][n]:

```cpp
string lcs = "";
int i = m, j = n;
while (i > 0 && j > 0) {
    if (text1[i-1] == text2[j-1]) {
        lcs = text1[i-1] + lcs;
        i--; j--;
    } else if (dp[i-1][j] > dp[i][j-1]) {
        i--;
    } else {
        j--;
    }
}
```

## Complexity Analysis

**Time: O(m × n)**
- Fill each cell once

**Space:**
- 2D: O(m × n)
- 1D: O(min(m, n))

## Edge Cases

1. **One empty string**: Return 0
2. **Identical strings**: Return length of string
3. **No common characters**: Return 0
4. **One string is subsequence of other**: Return shorter length

## Related Problems

| Problem | Relation |
|---------|----------|
| Edit Distance | Similar recurrence, different operations |
| Longest Palindromic Subsequence | LCS(s, reverse(s)) |
| Shortest Common Supersequence | m + n - LCS(s1, s2) |
| Diff Algorithm | Track LCS to show differences |

## Why the Recurrence Works

### Match Case: `text1[i-1] == text2[j-1]`
This character is part of LCS. Best we can do is 1 + LCS without these characters.

### No Match Case
Either:
- Character text1[i-1] is not in LCS → use dp[i-1][j]
- Character text2[j-1] is not in LCS → use dp[i][j-1]

Take the better option.

## Visual Intuition

```
text1: a b c d e
text2: a c e

Alignment showing LCS:
a - c - e    (text2)
|   |   |
a b c d e    (text1)

LCS = "ace", length 3
```

## Interview Tips

1. Start with recurrence relation before coding
2. Draw small example table to verify logic
3. Mention space optimization possibility
4. If asked to print LCS, explain backtracking
