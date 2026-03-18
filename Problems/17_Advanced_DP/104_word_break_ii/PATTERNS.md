# Patterns to Recognize - Word Break II

## Pattern Category
**DP + Backtracking / Memoized DFS for All Solutions**

## Recognition Triggers

1. **"Return all possible..."** - Enumeration problem, not just count/optimization
2. **"Word segmentation"** - String partition into valid dictionary words
3. **"Add spaces"** - String decomposition problem

## Key Insight

This problem combines two techniques:
1. **DP for reachability**: Can we successfully break s[i:]?
2. **Backtracking for enumeration**: Generate all valid decompositions

Unlike Word Break I (just check if breakable), we need ALL valid sentences.

## The Template

```cpp
class Solution {
    unordered_set<string> dict;
    unordered_map<int, vector<string>> memo;

    vector<string> dfs(const string& s, int start) {
        // Return cached result if exists
        if (memo.count(start)) return memo[start];

        // Base case: reached end, return empty string as valid ending
        if (start == s.size()) return {""};

        vector<string> result;

        // Try all possible word lengths from current position
        for (int end = start + 1; end <= s.size(); ++end) {
            string word = s.substr(start, end - start);

            // If current prefix is a valid word
            if (dict.count(word)) {
                // Recursively get all valid suffixes
                auto suffixes = dfs(s, end);

                // Combine current word with each valid suffix
                for (const string& suffix : suffixes) {
                    if (suffix.empty()) {
                        result.push_back(word);
                    } else {
                        result.push_back(word + " " + suffix);
                    }
                }
            }
        }

        memo[start] = result;
        return result;
    }

public:
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        dict = unordered_set<string>(wordDict.begin(), wordDict.end());
        return dfs(s, 0);
    }
};
```

## Why Memoization Works

Each position `i` has a fixed set of valid sentences for suffix s[i:].
Without memoization: exponential time visiting same suffix repeatedly.
With memoization: each position computed once, O(n^2) subproblems.

## Time & Space Complexity

- Time: O(n^2 * m) where m = number of valid sentences
  - n^2 for substring operations per position
  - m sentences to construct
- Space: O(n * m) for memoization storing all valid sentences

## Important Observations

1. **Exponential output possible**: "aaa...a" with dict=["a","aa","aaa",...] has 2^(n-1) decompositions
2. **Pruning helps**: Pre-check if string is breakable (Word Break I) before enumerating
3. **Word length bounds**: Only try substrings up to max word length in dictionary

## Optimization: Pre-check Breakability

```cpp
vector<string> wordBreak(string s, vector<string>& wordDict) {
    // First check if breakable at all
    if (!canBreak(s, wordDict)) return {};

    // Then enumerate all valid decompositions
    return dfs(s, 0);
}
```

## Alternative: DP + Backward Tracking

```cpp
// dp[i] = list of indices j where s[j:i] is a valid word and dp[j] is reachable
// Build forward, enumerate backward
```

## Common Mistakes

1. **Timeout on unbreakable strings**: Add pre-check for breakability
2. **Memory explosion**: Memoize to avoid regenerating same suffixes
3. **Missing empty suffix handling**: Base case returns {""} not {}
4. **Space between words**: Don't add trailing space

## C++11 Specific Notes

```cpp
// unordered_set for O(1) dictionary lookup
unordered_set<string> dict(wordDict.begin(), wordDict.end());

// unordered_map for memoization
unordered_map<int, vector<string>> memo;

// Range-based for to iterate suffixes
for (const string& suffix : suffixes) {
    // Process each valid suffix
}

// String concatenation with +
result.push_back(word + " " + suffix);
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Dictionary** | `unordered_set<string>` | O(1) word lookup |
| **Memoization** | `unordered_map<int, vector<string>>` | Store valid suffixes per position |
| **Substring** | `string::substr(pos, len)` | Extract word candidates |
| **Result building** | `vector<string>` | Collect all valid sentences |

## Related Problems

- Word Break I (just check if breakable)
- Concatenated Words
- Word Ladder
