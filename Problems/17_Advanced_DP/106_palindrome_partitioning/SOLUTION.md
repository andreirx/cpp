# Palindrome Partitioning - Solution

## The Core Insight

We need to enumerate all ways to partition a string where each part is a palindrome.

Two observations:
1. Checking if substring is palindrome = O(n) naively
2. There can be O(2^n) partitions

Optimization: Precompute all palindrome substrings in O(n^2), then enumerate with O(1) checks.

## Two-Phase Algorithm

### Phase 1: Palindrome Precomputation

Build table `isPalin[i][j]` = true if s[i..j] is palindrome.

**Recurrence:**
```
isPalin[i][j] = (s[i] == s[j]) && (j - i <= 2 || isPalin[i+1][j-1])
```

**Fill order:** From larger i to smaller (or by length).

### Phase 2: Backtracking

At each position, try all possible first palindrome, then recurse.

```
backtrack(start):
    if start == n: add current partition to result
    for end from start to n-1:
        if isPalin[start][end]:
            add s[start..end] to partition
            backtrack(end + 1)
            remove s[start..end]
```

## Palindrome DP Walkthrough

```
s = "aab"

Fill from i = 2 down to 0:

i=2: isPalin[2][2] = true  ("b")

i=1: isPalin[1][1] = true  ("a")
     isPalin[1][2] = (s[1]=='a' == s[2]=='b') = false

i=0: isPalin[0][0] = true  ("a")
     isPalin[0][1] = (s[0]=='a' == s[1]=='a') = true  ("aa")
     isPalin[0][2] = (s[0]=='a' == s[2]=='b') = false

Table:
     0    1    2
0    T    T    F
1    -    T    F
2    -    -    T
```

## Backtracking Walkthrough

```
s = "aab", isPalin as above

backtrack(0):
  end=0: isPalin[0][0]=true
    path = ["a"]
    backtrack(1):
      end=1: isPalin[1][1]=true
        path = ["a","a"]
        backtrack(2):
          end=2: isPalin[2][2]=true
            path = ["a","a","b"]
            backtrack(3): start==n, ADD ["a","a","b"]
            path = ["a","a"]
          path = ["a"]
      end=2: isPalin[1][2]=false, skip
      path = []

  end=1: isPalin[0][1]=true
    path = ["aa"]
    backtrack(2):
      end=2: isPalin[2][2]=true
        path = ["aa","b"]
        backtrack(3): start==n, ADD ["aa","b"]
        path = ["aa"]
      path = []

  end=2: isPalin[0][2]=false, skip

Result: [["a","a","b"], ["aa","b"]]
```

## Complexity Analysis

**Phase 1 (DP):**
- Time: O(n^2) - fill n^2/2 cells
- Space: O(n^2) - store n^2/2 booleans

**Phase 2 (Backtracking):**
- Time: O(n * 2^n) worst case
  - 2^n possible partitions
  - O(n) to build each partition string
- Space: O(n) for recursion stack + O(n) for current path

**Total:**
- Time: O(n * 2^n)
- Space: O(n^2)

## Alternative: No Precomputation

Check palindrome inline during backtracking:

```cpp
bool isPalindrome(const string& s, int i, int j) {
    while (i < j) {
        if (s[i++] != s[j--]) return false;
    }
    return true;
}

void backtrack(const string& s, int start) {
    if (start == s.size()) {
        result.push_back(path);
        return;
    }
    for (int end = start; end < s.size(); ++end) {
        if (isPalindrome(s, start, end)) {
            path.push_back(s.substr(start, end - start + 1));
            backtrack(s, end + 1);
            path.pop_back();
        }
    }
}
```

Trade-off:
- No O(n^2) preprocessing space
- But O(n) per palindrome check during backtracking
- Overall time still O(n * 2^n) but with worse constant factor

## Edge Cases

1. **Empty string**: Return [[]] or [] depending on interpretation
2. **Single character**: Return [[s]] - single char is always palindrome
3. **All same characters**: "aaa" has most partitions (2^(n-1))
4. **No palindromes except single chars**: Each char is its own partition

## C++ Implementation

```cpp
class Solution {
    vector<vector<bool>> isPalin;
    vector<vector<string>> result;
    vector<string> path;

    void precompute(const string& s) {
        int n = s.size();
        isPalin.assign(n, vector<bool>(n, false));

        for (int i = n - 1; i >= 0; --i) {
            for (int j = i; j < n; ++j) {
                if (s[i] == s[j] && (j - i <= 2 || isPalin[i+1][j-1])) {
                    isPalin[i][j] = true;
                }
            }
        }
    }

    void backtrack(const string& s, int start) {
        if (start == (int)s.size()) {
            result.push_back(path);
            return;
        }

        for (int end = start; end < (int)s.size(); ++end) {
            if (isPalin[start][end]) {
                path.push_back(s.substr(start, end - start + 1));
                backtrack(s, end + 1);
                path.pop_back();
            }
        }
    }

public:
    vector<vector<string>> partition(string s) {
        precompute(s);
        backtrack(s, 0);
        return result;
    }
};
```

## Palindrome Partitioning II (Follow-up)

If asked for MINIMUM cuts:

```cpp
int minCut(string s) {
    int n = s.size();
    vector<vector<bool>> isPalin(n, vector<bool>(n, false));

    // Same precomputation
    for (int i = n - 1; i >= 0; --i) {
        for (int j = i; j < n; ++j) {
            if (s[i] == s[j] && (j - i <= 2 || isPalin[i+1][j-1])) {
                isPalin[i][j] = true;
            }
        }
    }

    // dp[i] = min cuts for s[0:i]
    vector<int> dp(n + 1, 0);
    for (int i = 0; i <= n; ++i) dp[i] = i - 1;  // Max cuts

    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < i; ++j) {
            if (isPalin[j][i-1]) {
                dp[i] = min(dp[i], dp[j] + 1);
            }
        }
    }

    return dp[n];
}
```
