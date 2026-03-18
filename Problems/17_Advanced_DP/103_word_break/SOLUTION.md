# Word Break - Solution

## The Core Insight

Can prefix `s[0..i-1]` be segmented?
Yes, if there exists some position j where:
1. `s[0..j-1]` can be segmented (dp[j] = true)
2. `s[j..i-1]` is a dictionary word

## State Definition

`dp[i]` = true if `s[0..i-1]` (first i characters) can be segmented using dictionary words.

## Recurrence Relation

```
dp[i] = OR over all j in [0, i-1] of:
        dp[j] AND (s[j..i-1] in dictionary)
```

In words: dp[i] is true if we can find any valid split point j.

## Base Case

```
dp[0] = true  // Empty string is trivially segmentable
```

## Algorithm Steps

```
1. Build HashSet from dictionary for O(1) lookup
2. dp[n+1] = false initially
3. dp[0] = true
4. For i from 1 to n:
   For j from 0 to i-1:
     If dp[j] == true AND s[j..i-1] in dictionary:
       dp[i] = true
       break (found valid segmentation)
5. Return dp[n]
```

## Walkthrough Example

```
s = "leetcode"
wordDict = ["leet", "code"]

dp[0] = true (empty string)

i=1: s[0..0] = "l"
  j=0: dp[0]=T, "l" not in dict
  dp[1] = false

i=2: s[0..1] = "le"
  j=0: dp[0]=T, "le" not in dict
  j=1: dp[1]=F
  dp[2] = false

i=3: s[0..2] = "lee"
  j=0: dp[0]=T, "lee" not in dict
  dp[3] = false

i=4: s[0..3] = "leet"
  j=0: dp[0]=T, "leet" in dict!
  dp[4] = true

i=5: s[0..4] = "leetc"
  j=0: "leetc" not in dict
  j=4: dp[4]=T, "c" not in dict
  dp[5] = false

i=6: dp[6] = false
i=7: dp[7] = false

i=8: s[0..7] = "leetcode"
  j=0: "leetcode" not in dict
  j=4: dp[4]=T, "code" in dict!
  dp[8] = true

Answer: dp[8] = true
```

## Complexity Analysis

**Time: O(n^2 * m)**
- O(n^2) pairs of (i, j)
- O(m) for substr where m is word length (creates new string)
- HashSet lookup is O(1) average

**Space: O(n + total_dict_chars)**
- O(n) for dp array
- HashSet stores all dictionary words

## Optimization: Bound by Max Word Length

Only check j values where the resulting word length <= max dictionary word length:

```cpp
int maxLen = 0;
for (const string& w : wordDict) {
    maxLen = max(maxLen, (int)w.size());
}

for (int i = 1; i <= n; i++) {
    for (int j = max(0, i - maxLen); j < i; j++) {
        // Check s[j..i-1]
    }
}
```

This reduces inner loop iterations significantly when max word length << n.

## Alternative: BFS Approach

Model as graph search:
- Nodes: string positions 0 to n
- Edges: position i to j if s[i..j-1] is a word
- Question: Is there path from 0 to n?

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

Same complexity but different traversal order.

## C++ Implementation

```cpp
bool wordBreak(string s, vector<string>& wordDict) {
    unordered_set<string> dict(wordDict.begin(), wordDict.end());
    int n = s.size();

    vector<bool> dp(n + 1, false);
    dp[0] = true;

    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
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

1. **Empty string**: Return true (dp[0] = true)
2. **Single character**: Check if in dictionary
3. **No valid segmentation**: Return false
4. **Word longer than string**: Never matches, doesn't affect result
5. **Repeated words**: "appleapple" with dict=["apple"] returns true

## Variant: Word Break II (Return All Sentences)

Return all valid segmentations:

```cpp
vector<string> wordBreak(string s, vector<string>& wordDict) {
    // First check if any segmentation exists (avoid TLE)
    if (!canBreak(s, wordDict)) return {};

    // DFS with memoization
    return dfs(s, 0, dict, memo);
}
```

## Variant: Count Number of Ways

Change boolean to count:
```cpp
dp[i] += dp[j]  // if s[j..i-1] in dictionary
```

## Why HashSet, Not Trie?

- HashSet: O(1) average lookup, simple to implement
- Trie: O(word_length) lookup, better when dictionary is prefix-heavy
- For typical LeetCode constraints, HashSet is sufficient and simpler
