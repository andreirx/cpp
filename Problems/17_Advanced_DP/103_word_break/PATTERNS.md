# Patterns to Recognize - Word Break

## Pattern Category
**DP with HashSet Dictionary Lookup**

## Recognition Triggers

1. **"Can string be segmented?"** - Boolean DP
2. **"Using dictionary words"** - HashSet for O(1) lookup
3. **"Reuse words multiple times"** - Unbounded choices

## Key Insight

`dp[i]` = true if `s[0..i-1]` can be segmented

For position i, try all possible last words:
```
dp[i] = true if any j exists where:
        dp[j] == true AND s[j..i-1] is in dictionary
```

## The Template

```cpp
bool wordBreak(string s, vector<string>& wordDict) {
    unordered_set<string> dict(wordDict.begin(), wordDict.end());
    int n = s.size();
    vector<bool> dp(n + 1, false);
    dp[0] = true;  // Empty string can be segmented

    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            if (dp[j] && dict.count(s.substr(j, i - j))) {
                dp[i] = true;
                break;  // Found valid segmentation
            }
        }
    }

    return dp[n];
}
```

## Optimization: Bound by Max Word Length

```cpp
bool wordBreak(string s, vector<string>& wordDict) {
    unordered_set<string> dict(wordDict.begin(), wordDict.end());
    int n = s.size();

    // Find max word length for optimization
    int maxLen = 0;
    for (const string& w : wordDict) {
        maxLen = max(maxLen, (int)w.size());
    }

    vector<bool> dp(n + 1, false);
    dp[0] = true;

    for (int i = 1; i <= n; i++) {
        // Only check j where word length <= maxLen
        for (int j = max(0, i - maxLen); j < i; j++) {
            if (dp[j] && dict.count(s.substr(j, i - j))) {
                dp[i] = true;
                break;
            }
        }
    }

    return dp[n];
}
```

## DP Table Visualization

```
s = "leetcode"
wordDict = ["leet", "code"]

Position:  0  1  2  3  4  5  6  7  8
String:    "" l  e  e  t  c  o  d  e
dp:        T  F  F  F  T  F  F  F  T
                      ^           ^
                    "leet"      "code"
```

## Time & Space Complexity

- Time: O(n^2 * m) where m is average word length (for substr)
- Space: O(n) for DP + O(total dict chars) for HashSet

## Common Mistakes

1. **Missing dp[0] = true**: Empty prefix is always valid base case
2. **substr complexity**: `s.substr(j, i-j)` creates new string - O(length)
3. **Not using HashSet**: Vector lookup is O(dict size) per check

## Alternative: BFS Approach

Think of it as graph traversal:
- Nodes: positions 0 to n
- Edges: if s[i..j-1] is a word, edge from i to j
- Question: Is there a path from 0 to n?

```cpp
bool wordBreak(string s, vector<string>& wordDict) {
    unordered_set<string> dict(wordDict.begin(), wordDict.end());
    int n = s.size();

    queue<int> q;
    vector<bool> visited(n + 1, false);
    q.push(0);
    visited[0] = true;

    while (!q.empty()) {
        int start = q.front(); q.pop();

        for (int end = start + 1; end <= n; end++) {
            if (!visited[end] && dict.count(s.substr(start, end - start))) {
                if (end == n) return true;
                visited[end] = true;
                q.push(end);
            }
        }
    }

    return false;
}
```

## Trie Optimization

For very large dictionaries, use Trie:
```cpp
// Build trie from dictionary
// For each position, walk trie matching characters
// When reaching end of trie word, transition to that position
```

## C++11 Specific Notes

```cpp
// Initialize unordered_set from vector (C++11)
unordered_set<string> dict(wordDict.begin(), wordDict.end());

// Range-based for with const reference
for (const string& word : wordDict) {
    maxLen = max(maxLen, (int)word.size());
}

// substr: s.substr(pos, len) returns new string
string word = s.substr(j, i - j);  // O(i-j) time and space

// HashSet lookup
if (dict.count(word)) { ... }  // O(1) average
// or
if (dict.find(word) != dict.end()) { ... }
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Dictionary** | `std::unordered_set<string>` | O(1) average lookup |
| **DP Array** | `std::vector<bool>` | Compact boolean storage |
| **Substring** | `std::string::substr` | Extract word candidate |

## Related Problems

- Word Break II (LC 140) - return all valid sentences
- Concatenated Words (LC 472) - find words formed by others
- Palindrome Partitioning (LC 131)
- Decode Ways (LC 91)
