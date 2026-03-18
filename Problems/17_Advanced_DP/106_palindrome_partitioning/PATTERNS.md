# Patterns to Recognize - Palindrome Partitioning

## Pattern Category
**Backtracking + DP Precomputation / Partition Enumeration**

## Recognition Triggers

1. **"Return all partitions"** - Enumeration, not optimization
2. **"Every substring is palindrome"** - Palindrome validation needed
3. **"Partition"** - String decomposition problem

## Key Insight

Naive approach: Check palindrome at each backtrack step = O(n) per check.
Optimized: Precompute all palindrome substrings in O(n^2), then O(1) lookup.

Two distinct phases:
1. **DP Phase**: Build `isPalin[i][j]` table
2. **Backtrack Phase**: Enumerate partitions with O(1) palindrome checks

## The Template

```cpp
class Solution {
    vector<vector<bool>> isPalin;
    vector<vector<string>> result;
    vector<string> path;

    void precompute(const string& s) {
        int n = s.size();
        isPalin.assign(n, vector<bool>(n, false));

        // Fill diagonally: length 1, 2, 3, ...
        // Or fill by starting position from end
        for (int i = n - 1; i >= 0; --i) {
            for (int j = i; j < n; ++j) {
                // s[i:j] is palindrome if:
                // 1. Endpoints match: s[i] == s[j]
                // 2. Interior is palindrome: isPalin[i+1][j-1]
                //    (or interior is empty/single char: j-i <= 2)
                if (s[i] == s[j] && (j - i <= 2 || isPalin[i+1][j-1])) {
                    isPalin[i][j] = true;
                }
            }
        }
    }

    void backtrack(const string& s, int start) {
        if (start == s.size()) {
            result.push_back(path);
            return;
        }

        for (int end = start; end < s.size(); ++end) {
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

## Palindrome DP Recurrence

```
isPalin[i][j] = true if s[i..j] is a palindrome

Base cases:
  isPalin[i][i] = true           // Single char
  isPalin[i][i+1] = (s[i] == s[i+1])  // Two chars

Recurrence:
  isPalin[i][j] = (s[i] == s[j]) && isPalin[i+1][j-1]
```

## Why Fill Order Matters

To compute `isPalin[i][j]`, we need `isPalin[i+1][j-1]`.
- `i+1 > i`: need larger start index first
- `j-1 < j`: need smaller end index first

Fill order options:
1. Start from largest i (bottom-up on i)
2. Fill by length (shortest first)

## Time & Space Complexity

- Precomputation: O(n^2) time, O(n^2) space
- Backtracking: O(2^n) paths, O(n) per path = O(n * 2^n)
- Total: O(n * 2^n) time, O(n^2) space

## Why 2^n Partitions?

String of length n has n-1 "gaps" between characters.
Each gap can either have a partition or not.
Maximum: 2^(n-1) partitions (when all substrings are palindromes).

Example: "aaa" -> 4 partitions:
- ["a","a","a"], ["a","aa"], ["aa","a"], ["aaa"]

## Common Mistakes

1. **Wrong DP fill order**: Computing isPalin[i][j] before isPalin[i+1][j-1]
2. **Off-by-one in substr**: substr(start, LENGTH) not substr(start, end)
3. **Missing path.pop_back()**: Restore state after backtracking

## Alternative: Online Palindrome Check

If space is critical, check palindrome on-the-fly:

```cpp
bool isPalindrome(const string& s, int i, int j) {
    while (i < j) {
        if (s[i++] != s[j--]) return false;
    }
    return true;
}
```

Trade-off: O(1) space but O(n) per check instead of O(1).

## C++11 Specific Notes

```cpp
// Lambda with capture for backtracking (C++11)
function<void(int)> backtrack = [&](int start) {
    // Can access s, result, path, isPalin via capture
};

// 2D vector initialization (C++11)
vector<vector<bool>> isPalin(n, vector<bool>(n, false));

// Move semantics when returning result
return result;  // Compiler may use move instead of copy
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Palindrome table** | `vector<vector<bool>>` | O(1) lookup |
| **Current partition** | `vector<string>` | Track path |
| **Result** | `vector<vector<string>>` | All partitions |
| **Substring** | `string::substr` | Extract palindrome |
| **Lambda** | `std::function` | Recursive backtrack |

## Related Problems

- Palindrome Partitioning II (minimum cuts)
- Longest Palindromic Substring
- Word Break II (similar pattern)
