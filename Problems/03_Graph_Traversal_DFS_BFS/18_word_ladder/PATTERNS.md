# Patterns to Recognize - Word Ladder

## Pattern Category
**BFS Shortest Path on Implicit Graph**

## Recognition Triggers

1. **"Shortest transformation sequence"** - BFS for unweighted shortest path
2. **"Change one letter at a time"** - Implicit edges between similar words
3. **"Word list/dictionary"** - Build graph from valid words

## Mental Model

```
Each word is a node
Edges connect words differing by exactly 1 character
BFS finds shortest path (minimum transformations)
```

## The Template

```cpp
queue<pair<string, int>> q;  // (word, level)
q.push({beginWord, 1});
unordered_set<string> wordSet(wordList.begin(), wordList.end());

while (!q.empty()) {
    auto [word, level] = q.front(); q.pop();

    if (word == endWord) return level;

    // Try changing each character
    for (int i = 0; i < word.length(); i++) {
        char original = word[i];
        for (char c = 'a'; c <= 'z'; c++) {
            word[i] = c;
            if (wordSet.count(word)) {
                wordSet.erase(word);  // Mark visited
                q.push({word, level + 1});
            }
        }
        word[i] = original;
    }
}
return 0;  // No path
```

## Time & Space Complexity

- Time: O(M² × N) where M = word length, N = number of words
- Space: O(M × N) for the queue

## Why BFS, not DFS?

BFS explores level-by-level, guaranteeing shortest path in unweighted graph.
DFS might find a longer path first.

## Optimization: Bidirectional BFS

Start from both ends, meet in middle:
- Reduces time from O(b^d) to O(b^(d/2))
- Where b = branching factor, d = depth

## Common Mistakes

1. **Not removing from set when adding to queue**: Causes TLE from revisits
2. **Generating invalid words**: Check against wordSet before queuing
3. **Forgetting beginWord might not be in list**: Handle separately
4. **Off-by-one in level counting**: Start at 1 or 0 consistently

## Interview Discussion Points

1. **Why BFS over DFS?**
   - BFS guarantees shortest path in unweighted graph
   - Each BFS level = one transformation step
   - DFS might find longer path first

2. **Why erase from set instead of separate visited set?**
   - Memory efficient: reuse wordSet as visited tracker
   - Once word is queued, it's optimal - no need to visit again
   - Alternative: use `unordered_set<string> visited`

3. **Time complexity derivation?**
   - For each word: M positions × 26 letters = O(26M)
   - String comparison: O(M)
   - Total: O(M² × N) where N = word count

4. **Bidirectional BFS optimization?**
   - Start from both beginWord and endWord
   - Meet in middle reduces O(b^d) to O(b^(d/2))
   - Significant for deep graphs

## C++11 Specific Notes

```cpp
// STL Tools for BFS on Implicit Graph
#include <queue>           // BFS queue
#include <unordered_set>   // O(1) word lookup
#include <string>          // Word manipulation
#include <utility>         // std::pair, std::make_pair

// Modern queue with structured bindings (C++17 shown, C++11 uses .first/.second)
std::queue<std::pair<std::string, int>> q;
q.push({beginWord, 1});

// Initialize set from vector (C++11)
std::unordered_set<std::string> wordSet(wordList.begin(), wordList.end());

// Range-based character iteration
for (char c = 'a'; c <= 'z'; ++c) {
    // Try each letter
}
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **BFS Queue** | `std::queue<pair<string, int>>` | FIFO for level-order |
| **Word Lookup** | `std::unordered_set<string>` | O(1) average contains/erase |
| **Visited Tracking** | Erase from set | Memory efficient |
| **String Copy** | By value in queue | Independent mutation per branch |

## Related Problems

- Word Ladder II (find all shortest paths)
- Minimum Genetic Mutation
- Open the Lock
