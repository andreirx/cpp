# Patterns to Recognize - Longest Palindromic Substring

## Pattern Category
**Expand Around Center / 2D DP**

## Recognition Triggers

1. **"Longest palindrome"** - Optimization problem
2. **"Substring"** - Contiguous (vs subsequence)
3. **"Palindrome"** - Symmetry property

## Key Insight

A palindrome mirrors around its center.
- Odd length "aba": center at 'b'
- Even length "abba": center between two 'b's

There are 2n-1 possible centers in a string of length n.
For each center, expand outward while characters match.

## Approach 1: Expand Around Center

```cpp
string longestPalindrome(string s) {
    int n = s.size();
    if (n == 0) return "";

    int start = 0, maxLen = 1;

    // Helper: expand from center(s)
    auto expand = [&](int left, int right) {
        while (left >= 0 && right < n && s[left] == s[right]) {
            if (right - left + 1 > maxLen) {
                start = left;
                maxLen = right - left + 1;
            }
            --left;
            ++right;
        }
    };

    for (int i = 0; i < n; ++i) {
        expand(i, i);      // Odd length palindrome
        expand(i, i + 1);  // Even length palindrome
    }

    return s.substr(start, maxLen);
}
```

## Approach 2: 2D DP

```cpp
string longestPalindrome(string s) {
    int n = s.size();
    if (n == 0) return "";

    vector<vector<bool>> dp(n, vector<bool>(n, false));
    int start = 0, maxLen = 1;

    // All single chars are palindromes
    for (int i = 0; i < n; ++i) dp[i][i] = true;

    // Check length 2
    for (int i = 0; i < n - 1; ++i) {
        if (s[i] == s[i + 1]) {
            dp[i][i + 1] = true;
            start = i;
            maxLen = 2;
        }
    }

    // Check lengths 3 to n
    for (int len = 3; len <= n; ++len) {
        for (int i = 0; i <= n - len; ++i) {
            int j = i + len - 1;
            if (s[i] == s[j] && dp[i + 1][j - 1]) {
                dp[i][j] = true;
                start = i;
                maxLen = len;
            }
        }
    }

    return s.substr(start, maxLen);
}
```

## Why Expand Around Center is Preferred

| Aspect | Expand | 2D DP |
|--------|--------|-------|
| Time | O(n^2) | O(n^2) |
| Space | O(1) | O(n^2) |
| Cache behavior | Sequential access | Table jumps |
| Code complexity | Simpler | More complex |

## 2D DP Recurrence

```
dp[i][j] = true if s[i..j] is palindrome

Base cases:
  dp[i][i] = true (single char)
  dp[i][i+1] = (s[i] == s[i+1]) (two chars)

Recurrence:
  dp[i][j] = (s[i] == s[j]) && dp[i+1][j-1]
```

## Time & Space Complexity

**Expand Around Center:**
- Time: O(n^2) - n centers, O(n) expansion each
- Space: O(1) - just tracking start and length

**2D DP:**
- Time: O(n^2) - fill n^2/2 cells
- Space: O(n^2) - store n^2/2 booleans

## Manacher's Algorithm (Advanced)

O(n) time algorithm exploiting palindrome symmetry.
Complex but optimal for this specific problem.

Key idea: Reuse information from previously computed palindromes.

## Common Mistakes

1. **Forgetting even-length palindromes**: Must check both odd and even centers
2. **Off-by-one in substr**: substr(start, LENGTH) not end index
3. **Empty string**: Handle edge case
4. **Single char**: Always a palindrome

## Edge Cases

```
"" -> ""
"a" -> "a"
"ab" -> "a" or "b"
"aa" -> "aa"
"aba" -> "aba"
"abba" -> "abba"
"cbbd" -> "bb"
```

## C++11 Specific Notes

```cpp
// Lambda with capture for expand helper
auto expand = [&](int left, int right) {
    // Captures s, start, maxLen by reference
};

// Range check with size_t
while (left >= 0 && right < (int)s.size() && s[left] == s[right])

// String extraction
return s.substr(start, maxLen);
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **DP Table** | `vector<vector<bool>>` | 2D palindrome cache |
| **Substring** | `string::substr` | Extract result |
| **Lambda** | Closure | Expand helper |

## Related Problems

- Palindromic Substrings (count all)
- Longest Palindromic Subsequence (not substring)
- Palindrome Partitioning
