# Word Ladder

**Difficulty:** Hard
**Frequency:** High
**Category:** BFS, Graph

## Problem Statement

Given two words, `beginWord` and `endWord`, and a dictionary `wordList`, return the **number of words** in the **shortest transformation sequence** from `beginWord` to `endWord`, or `0` if no such sequence exists.

A transformation sequence is: `beginWord -> s1 -> s2 -> ... -> endWord` where each adjacent pair differs by exactly one letter.

## Key Insight

This is **BFS shortest path** in an implicit graph:
- Each word is a node
- Two words are connected if they differ by exactly one letter
- BFS finds shortest path

```cpp
int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
    unordered_set<string> dict(wordList.begin(), wordList.end());
    if (!dict.count(endWord)) return 0;

    queue<string> q;
    q.push(beginWord);
    int level = 1;

    while (!q.empty()) {
        int size = q.size();
        for (int i = 0; i < size; i++) {
            string word = q.front(); q.pop();
            if (word == endWord) return level;

            for (int j = 0; j < word.size(); j++) {
                char orig = word[j];
                for (char c = 'a'; c <= 'z'; c++) {
                    word[j] = c;
                    if (dict.count(word)) {
                        q.push(word);
                        dict.erase(word);  // mark visited
                    }
                }
                word[j] = orig;
            }
        }
        level++;
    }
    return 0;
}
```
