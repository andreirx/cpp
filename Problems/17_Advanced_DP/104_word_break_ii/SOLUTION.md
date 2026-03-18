# Word Break II - Solution

## The Core Insight

This is a **partition enumeration** problem. We need to find all ways to partition string `s` such that each part is a dictionary word.

Key observation: The set of valid sentences starting at position `i` is fixed and can be memoized.

## Two Approaches

### Approach 1: Memoized DFS (Top-Down)

```
For position i:
  For each valid word w starting at i:
    Get all valid sentences for suffix after w
    Prepend w to each sentence
  Cache and return results
```

### Approach 2: DP + Backtrack (Bottom-Up)

```
1. dp[i] = true if s[0:i] can be segmented
2. Track which words led to each dp[i]
3. Backtrack from end to construct all paths
```

## Approach 1: Memoized DFS

### Algorithm Steps

```
1. Convert wordDict to unordered_set for O(1) lookup
2. dfs(s, start):
   a. If start == s.length, return {""}
   b. If memo[start] exists, return cached
   c. For end from start+1 to s.length:
      - word = s[start:end]
      - If word in dict:
        - suffixes = dfs(s, end)
        - For each suffix: result.add(word + " " + suffix)
   d. memo[start] = result
   e. return result
3. Return dfs(s, 0)
```

### Walkthrough Example

```
s = "catsanddog", dict = ["cat", "cats", "and", "sand", "dog"]

dfs(0):
  "cat" in dict? Yes
    dfs(3): "sanddog"
      "sand" in dict? Yes
        dfs(7): "dog"
          "dog" in dict? Yes
            dfs(10): return [""]
          -> returns ["dog"]
        -> returns ["sand dog"]
      "s" not in dict
      ...
    -> returns ["sand dog"]
  -> "cat sand dog"

  "cats" in dict? Yes
    dfs(4): "anddog"
      "and" in dict? Yes
        dfs(7): "dog" (MEMOIZED!)
        -> returns ["dog"]
      -> returns ["and dog"]
    -> returns ["and dog"]
  -> "cats and dog"

Result: ["cat sand dog", "cats and dog"]
```

## Complexity Analysis

**Time: O(n^2 * m)**
- n^2 for trying all substring positions
- m = number of valid sentences (can be exponential)

**Space: O(n * m)**
- Memoization stores all valid sentences

## Approach 2: DP + Backtrack

### Step 1: Forward DP

```cpp
vector<vector<int>> wordEndingAt(n + 1);  // words ending at position i

for (int i = 1; i <= n; ++i) {
    for (int j = 0; j < i; ++j) {
        if ((j == 0 || !wordEndingAt[j].empty()) &&
            dict.count(s.substr(j, i - j))) {
            wordEndingAt[i].push_back(j);
        }
    }
}
```

### Step 2: Backward Enumeration

```cpp
void backtrack(int pos, vector<string>& path, vector<string>& result) {
    if (pos == 0) {
        // Build sentence from path (reversed)
        string sentence;
        for (int i = path.size() - 1; i >= 0; --i) {
            if (!sentence.empty()) sentence += " ";
            sentence += path[i];
        }
        result.push_back(sentence);
        return;
    }

    for (int prev : wordEndingAt[pos]) {
        path.push_back(s.substr(prev, pos - prev));
        backtrack(prev, path, result);
        path.pop_back();
    }
}
```

## Why Memoization Helps

Without memoization:
```
"aaaaaa" with dict=["a","aa","aaa"]

                dfs(0)
        /         |        \
     dfs(1)    dfs(2)    dfs(3)
      / | \     / | \      ...
   dfs(2) ...  dfs(3) ...

Same positions visited exponentially many times!
```

With memoization:
```
Each of n positions computed once.
Results cached and reused.
```

## Optimization: Pre-Check Breakability

For strings that CANNOT be broken, memoized DFS still explores all positions.
Add Word Break I check first:

```cpp
bool canBreak(const string& s, unordered_set<string>& dict) {
    int n = s.size();
    vector<bool> dp(n + 1, false);
    dp[0] = true;

    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < i; ++j) {
            if (dp[j] && dict.count(s.substr(j, i - j))) {
                dp[i] = true;
                break;
            }
        }
    }
    return dp[n];
}
```

## Edge Cases

1. **Empty string**: Return [""] or [] depending on interpretation
2. **No valid segmentation**: Return empty vector
3. **Single word**: Return [s] if s is in dictionary
4. **Exponential output**: "aaaa...a" with dict=["a","aa",...] has 2^(n-1) results
5. **Long words in dict**: Only try substrings up to max word length

## C++ Implementation

```cpp
class Solution {
    unordered_set<string> dict;
    unordered_map<int, vector<string>> memo;

    vector<string> dfs(const string& s, int start) {
        if (memo.count(start)) return memo[start];
        if (start == s.size()) return {""};

        vector<string> result;
        for (int end = start + 1; end <= (int)s.size(); ++end) {
            string word = s.substr(start, end - start);
            if (dict.count(word)) {
                auto suffixes = dfs(s, end);
                for (const string& suffix : suffixes) {
                    result.push_back(suffix.empty() ? word : word + " " + suffix);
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

## Comparison: Memoized DFS vs DP+Backtrack

| Aspect | Memoized DFS | DP+Backtrack |
|--------|--------------|--------------|
| Direction | Top-down | Bottom-up |
| Intuition | More natural | Two-phase |
| Memory | Stores all suffixes | Stores word boundaries |
| Early termination | Natural | Requires pre-check |
| Code complexity | Simpler | More code |

## When to Use Each

- **Memoized DFS**: Cleaner code, more intuitive
- **DP+Backtrack**: Better when you need intermediate dp values
