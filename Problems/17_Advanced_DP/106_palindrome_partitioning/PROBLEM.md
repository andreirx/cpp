# Palindrome Partitioning

**Difficulty:** Medium
**Frequency:** High
**Category:** Backtracking + DP Precomputation

## Problem Statement
Given a string `s`, partition it such that every substring is a palindrome. Return all possible palindrome partitions.

## Key Insight
Two-phase approach:
1. **Precompute**: Build 2D table `isPalin[i][j]` for all substrings
2. **Backtrack**: Enumerate all valid partitions using the precomputed table

```cpp
vector<vector<string>> partition(string s) {
    int n = s.size();

    // Phase 1: Precompute palindrome table
    vector<vector<bool>> isPalin(n, vector<bool>(n, false));
    for (int i = n - 1; i >= 0; --i) {
        for (int j = i; j < n; ++j) {
            if (s[i] == s[j] && (j - i <= 2 || isPalin[i+1][j-1])) {
                isPalin[i][j] = true;
            }
        }
    }

    // Phase 2: Backtrack to find all partitions
    vector<vector<string>> result;
    vector<string> path;

    function<void(int)> backtrack = [&](int start) {
        if (start == n) {
            result.push_back(path);
            return;
        }
        for (int end = start; end < n; ++end) {
            if (isPalin[start][end]) {
                path.push_back(s.substr(start, end - start + 1));
                backtrack(end + 1);
                path.pop_back();
            }
        }
    };

    backtrack(0);
    return result;
}
```

Time O(n * 2^n), Space O(n^2) for palindrome table.
