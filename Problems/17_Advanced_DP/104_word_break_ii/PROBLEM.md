# Word Break II

**Difficulty:** Hard
**Frequency:** High
**Category:** DP + Backtracking

## Problem Statement
Given a string `s` and a dictionary of words `wordDict`, add spaces to `s` to construct sentences where each word is a valid dictionary word. Return all such possible sentences.

## Key Insight
Combine DP to find valid segmentation points with backtracking to enumerate all decompositions.

Two approaches:
1. **DP + Backtracking**: First compute which positions can be reached, then backtrack
2. **Memoized DFS**: Recursive with memoization, storing all valid suffixes

```cpp
vector<string> wordBreak(string s, vector<string>& wordDict) {
    unordered_set<string> dict(wordDict.begin(), wordDict.end());
    unordered_map<int, vector<string>> memo;
    return dfs(s, 0, dict, memo);
}

vector<string> dfs(const string& s, int start,
                   unordered_set<string>& dict,
                   unordered_map<int, vector<string>>& memo) {
    if (memo.count(start)) return memo[start];
    if (start == s.size()) return {""};

    vector<string> result;
    for (int end = start + 1; end <= s.size(); ++end) {
        string word = s.substr(start, end - start);
        if (dict.count(word)) {
            auto suffixes = dfs(s, end, dict, memo);
            for (const string& suffix : suffixes) {
                result.push_back(word + (suffix.empty() ? "" : " " + suffix));
            }
        }
    }
    memo[start] = result;
    return result;
}
```

Time O(n^2 * m) where m = number of valid sentences, Space O(n * m).
