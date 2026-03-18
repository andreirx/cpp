# Longest Palindromic Substring - Solution

## The Core Insight

A palindrome is symmetric around its center.
Every palindrome has either:
- Odd length: single character center ("aba" centered at 'b')
- Even length: empty center between two chars ("abba" centered between 'bb')

There are 2n-1 possible centers: n single-char centers + (n-1) between-char centers.

### Why 2n-1 Centers Covers All Palindromes

Every palindrome has exactly one center. The center is:
- For odd-length palindromes: the middle character (e.g., "abcba" → 'c' at index 2)
- For even-length palindromes: the gap between the two middle characters (e.g., "abba" →
  gap between indices 1 and 2)

**Proof that no palindrome is missed:**

A palindrome of length L starting at index i occupies positions i through i+L-1.
- If L is odd, the center is at position i + (L-1)/2 — one of the n character positions.
- If L is even, the center is the gap after position i + L/2 - 1 — one of the n-1 gaps.

Since every palindrome falls into exactly one of these two cases, and there are n + (n-1)
= 2n-1 possible centers, iterating over all centers and expanding guarantees we find every
palindrome in the string.

**Why expanding from the center is correct:**

If s[i..j] is a palindrome, then s[i] == s[j] and s[i+1..j-1] is also a palindrome. This
means every palindrome can be grown from its center by repeatedly checking that the outer
characters match. When they stop matching, we've found the maximal palindrome at that center.

This is the contrapositive of: if s[i] != s[j], then no palindrome centered here extends
past positions i and j. So we stop immediately — no valid extension was missed.

## Approach 1: Expand Around Center

For each possible center, expand outward while the characters match.

### Algorithm Steps

```
1. For i from 0 to n-1:
   a. Expand around i (odd-length palindrome)
   b. Expand around (i, i+1) (even-length palindrome)
   c. Track longest found

2. expand(left, right):
   while left >= 0 AND right < n AND s[left] == s[right]:
     update longest if current is longer
     left--
     right++
```

### Walkthrough Example

```
s = "babad"

i=0 ('b'):
  Odd:  expand(0,0) -> "b" (len 1)
  Even: expand(0,1) -> s[0]='b' != s[1]='a', stop

i=1 ('a'):
  Odd:  expand(1,1) -> "a"
        expand(0,2) -> s[0]='b' != s[2]='b'? No, 'b'=='b'!
        -> "bab" (len 3) NEW MAX
        expand(-1,3) -> stop (left < 0)
  Even: expand(1,2) -> s[1]='a' != s[2]='b', stop

i=2 ('b'):
  Odd:  expand(2,2) -> "b"
        expand(1,3) -> s[1]='a' != s[3]='a'? No, 'a'=='a'!
        -> "aba" (len 3), same as max
        expand(0,4) -> s[0]='b' != s[4]='d', stop
  Even: expand(2,3) -> s[2]='b' != s[3]='a', stop

i=3 ('a'):
  Odd:  expand(3,3) -> "a"
        expand(2,4) -> s[2]='b' != s[4]='d', stop
  Even: expand(3,4) -> s[3]='a' != s[4]='d', stop

i=4 ('d'):
  Odd:  expand(4,4) -> "d"
  Even: expand(4,5) -> stop (right >= n)

Result: "bab" (or "aba", both valid)
```

## Complexity Analysis

**Time: O(n^2)**
- 2n-1 centers
- Each expansion takes O(n) worst case
- Total: O(n) centers * O(n) expansion = O(n^2)

**Space: O(1)**
- Only store start index and max length
- No auxiliary data structures

## Approach 2: 2D DP

Build a table where dp[i][j] = true if s[i..j] is a palindrome.

### Recurrence

```
dp[i][j] = true if s[i..j] is palindrome

Base:
  dp[i][i] = true (single char)
  dp[i][i+1] = (s[i] == s[i+1]) (two chars)

Transition:
  dp[i][j] = (s[i] == s[j]) && dp[i+1][j-1]
```

### Fill Order

To compute dp[i][j], we need dp[i+1][j-1] (smaller substring).
Fill by increasing length, or from larger i to smaller i.

### Complexity

**Time: O(n^2)** - fill n^2/2 cells
**Space: O(n^2)** - store n^2 booleans

## Why Expand Around Center is Preferred

1. **O(1) vs O(n^2) space**: Major advantage
2. **Better cache locality**: Sequential expansion vs table jumps
3. **Simpler code**: No complex fill order
4. **Same time complexity**: Both O(n^2)

## Manacher's Algorithm (O(n))

Advanced algorithm achieving O(n) time by reusing palindrome information.

Key insight: If we know palindrome radius at each position, we can use symmetry to skip redundant checks.

Transforms string: "abc" -> "#a#b#c#" to handle odd/even uniformly.

Not typically expected in interviews but good to know exists.

## Edge Cases

1. **Empty string**: Return ""
2. **Single character**: Return that character
3. **All same characters**: "aaaa" -> entire string
4. **No palindrome > 1**: "abcd" -> any single char
5. **Palindrome at end**: "abacdc" -> "cdc"

## C++ Implementation

```cpp
string longestPalindrome(string s) {
    if (s.empty()) return "";

    int n = s.size();
    int start = 0, maxLen = 1;

    auto expand = [&](int left, int right) {
        while (left >= 0 && right < n && s[left] == s[right]) {
            int len = right - left + 1;
            if (len > maxLen) {
                start = left;
                maxLen = len;
            }
            --left;
            ++right;
        }
    };

    for (int i = 0; i < n; ++i) {
        expand(i, i);      // Odd length
        expand(i, i + 1);  // Even length
    }

    return s.substr(start, maxLen);
}
```

## Common Follow-ups

### Count of Palindromic Substrings

Same approach, but count instead of track max:

```cpp
int countSubstrings(string s) {
    int count = 0;

    auto expand = [&](int left, int right) {
        while (left >= 0 && right < s.size() && s[left] == s[right]) {
            ++count;
            --left;
            ++right;
        }
    };

    for (int i = 0; i < s.size(); ++i) {
        expand(i, i);
        expand(i, i + 1);
    }

    return count;
}
```

### Longest Palindromic Subsequence

Different problem! Subsequence doesn't require contiguous.
Use 2D DP on (i, j) = longest palindromic subsequence in s[i..j].

```
If s[i] == s[j]: dp[i][j] = 2 + dp[i+1][j-1]
Else: dp[i][j] = max(dp[i+1][j], dp[i][j-1])
```
