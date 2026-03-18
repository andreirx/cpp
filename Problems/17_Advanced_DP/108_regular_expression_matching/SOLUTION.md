# Regular Expression Matching - Solution

## The Core Insight

We need to determine if string `s` fully matches pattern `p` where:
- '.' matches any single character
- '*' matches zero or more of the preceding element

The key is handling '*': it always comes after another character, forming a "unit" like "a*" that matches zero or more 'a's.

## State Definition

`dp[i][j]` = true if s[0:i] matches p[0:j]

Think of it as: "Can the first i characters of s be matched by the first j characters of p?"

## Case Analysis

### Case 1: Current pattern is '*'

The '*' affects the previous character. Consider "a*":
- **Zero occurrences**: Skip "a*" entirely -> check dp[i][j-2]
- **One or more**: If previous pattern char matches current string char, consume one from string -> check dp[i-1][j]

```cpp
if (p[j-1] == '*') {
    // Zero occurrences: skip c*
    dp[i][j] = dp[i][j-2];

    // One or more: if char matches, consume from string
    if (p[j-2] == '.' || p[j-2] == s[i-1]) {
        dp[i][j] = dp[i][j] || dp[i-1][j];
    }
}
```

### Case 2: Direct match or '.'

```cpp
if (p[j-1] == '.' || p[j-1] == s[i-1]) {
    dp[i][j] = dp[i-1][j-1];  // Both advance by one
}
```

### Case 3: No match

```cpp
// dp[i][j] stays false
```

## Base Cases

```cpp
dp[0][0] = true;  // Empty matches empty

// Patterns like "a*", "a*b*" can match empty string
for (int j = 2; j <= n; j += 2) {
    if (p[j-1] == '*') {
        dp[0][j] = dp[0][j-2];  // Propagate: can skip this "c*"
    }
}
```

## Walkthrough Example

```
s = "aab", p = "c*a*b"

       ""   c    *    a    *    b
  ""   T    F    T    F    T    F
  a    F    F    F    T    T    F
  a    F    F    F    F    T    F
  b    F    F    F    F    F    T

dp[0][0] = true (empty matches empty)
dp[0][2] = dp[0][0] = true (c* matches zero c's)
dp[0][4] = dp[0][2] = true (a* matches zero a's)

dp[1][3] = p[2]='a' matches s[0]='a', dp[0][2]=true -> true
dp[1][4] = dp[1][2]=false OR (a matches a, dp[0][4]=true) -> true

dp[2][4] = dp[2][2]=false OR (a matches a, dp[1][4]=true) -> true

dp[3][5] = p[4]='b' matches s[2]='b', dp[2][4]=true -> true

Answer: dp[3][5] = true
```

## Complexity Analysis

**Time: O(m * n)** where m = |s|, n = |p|
- Fill m*n cells, O(1) per cell

**Space: O(m * n)** for DP table
- Can optimize to O(n) using rolling array

## Space Optimization

Since each row only depends on the previous row:

```cpp
bool isMatch(string s, string p) {
    int m = s.size(), n = p.size();
    vector<bool> prev(n + 1, false), curr(n + 1, false);

    prev[0] = true;
    for (int j = 2; j <= n; j += 2) {
        if (p[j-1] == '*') prev[j] = prev[j-2];
    }

    for (int i = 1; i <= m; ++i) {
        curr[0] = false;
        for (int j = 1; j <= n; ++j) {
            if (p[j-1] == '*') {
                curr[j] = curr[j-2];
                if (p[j-2] == '.' || p[j-2] == s[i-1]) {
                    curr[j] = curr[j] || prev[j];
                }
            } else if (p[j-1] == '.' || p[j-1] == s[i-1]) {
                curr[j] = prev[j-1];
            } else {
                curr[j] = false;
            }
        }
        swap(prev, curr);
    }

    return prev[n];
}
```

## Alternative: Top-Down Memoization

```cpp
unordered_map<int, bool> memo;

bool dp(string& s, string& p, int i, int j) {
    int key = i * 1001 + j;  // Encode (i,j) as single int
    if (memo.count(key)) return memo[key];

    if (j == p.size()) return i == s.size();

    bool firstMatch = (i < s.size()) && (p[j] == '.' || p[j] == s[i]);

    bool result;
    if (j + 1 < p.size() && p[j + 1] == '*') {
        // Zero occurrences OR one-plus (if matches)
        result = dp(s, p, i, j + 2) || (firstMatch && dp(s, p, i + 1, j));
    } else {
        result = firstMatch && dp(s, p, i + 1, j + 1);
    }

    memo[key] = result;
    return result;
}
```

## Edge Cases

1. **Empty string, empty pattern**: true
2. **Empty string, "a*"**: true (zero occurrences)
3. **Empty string, "a"**: false
4. **"a", ".*"**: true (.* matches any string)
5. **"aaa", "a*a"**: true (a* matches "aa", then "a")

## Why dp[i-1][j] for One-or-More '*'

When pattern is at "a*" and we want to match one or more 'a':
- We "use" the a* to match one 'a' from string
- But a* can still match MORE 'a's
- So we stay at pattern position j (still "a*")
- But advance string position to i-1

This elegantly handles arbitrary repetition:
- dp[3]["a*"] uses dp[2]["a*"]
- dp[2]["a*"] uses dp[1]["a*"]
- dp[1]["a*"] uses dp[0]["a*"] = dp[0][""] = true (zero occurrences)

## Wildcard Matching (Simpler Variant)

In Wildcard Matching (LeetCode 44):
- '*' matches any sequence (not just preceding char)
- '?' matches single char

```cpp
if (p[j-1] == '*') {
    dp[i][j] = dp[i-1][j] || dp[i][j-1];  // Simpler!
}
```

Regex matching is harder because '*' is tied to its preceding character.
