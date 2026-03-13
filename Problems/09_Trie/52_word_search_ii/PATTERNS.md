# Patterns to Recognize - Word Search II

## Pattern Category
**Trie + DFS Backtracking**

## Recognition Triggers

1. **"Find multiple words"** - Trie for efficient prefix checking
2. **"Grid search"** - DFS exploration
3. **"Word list"** - Build trie from words

## Key Insight

Instead of searching each word separately (expensive), build trie from all words and do single DFS that checks against trie.

## The Approach

```
1. Build Trie from all words
2. DFS from each cell
3. As we traverse, follow trie path
4. When we reach end of word (isEnd), add to result
5. Prune: if no trie path, stop exploring
```

## The Template

```cpp
class Solution {
    TrieNode* root;
    vector<string> result;

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        root = buildTrie(words);

        for (int r = 0; r < board.size(); r++) {
            for (int c = 0; c < board[0].size(); c++) {
                dfs(board, r, c, root);
            }
        }

        return result;
    }

    void dfs(vector<vector<char>>& board, int r, int c, TrieNode* node) {
        if (outOfBounds(r, c)) return;

        char ch = board[r][c];
        if (ch == '#' || !node->children[ch - 'a']) return;

        node = node->children[ch - 'a'];

        if (!node->word.empty()) {
            result.push_back(node->word);
            node->word = "";  // Avoid duplicates
        }

        board[r][c] = '#';  // Mark visited
        dfs(board, r-1, c, node);
        dfs(board, r+1, c, node);
        dfs(board, r, c-1, node);
        dfs(board, r, c+1, node);
        board[r][c] = ch;   // Restore
    }
};
```

## Time & Space Complexity

- Time: O(m × n × 4^L) where L = max word length
- Space: O(W × L) for trie, where W = number of words

## Optimizations

1. **Store word at end node**: Avoid rebuilding word from path
2. **Prune trie**: Remove word after finding to avoid duplicates
3. **Remove empty branches**: Clean up trie nodes with no children

## Why Trie Better Than HashSet?

With HashSet:
- Must check every prefix at every cell
- O(L) per prefix check × many prefixes

With Trie:
- Single path following
- Prune immediately when no match
- Share prefix computation

## Common Mistakes

1. **Not marking visited**: Can revisit same cell in path
2. **Forgetting to restore**: Backtracking needs restoration
3. **Duplicate words**: Clear word after adding to result

## Interview Discussion Points

1. **Why Trie + DFS?**
   - Without Trie: O(W × m × n × 4^L) - search each word
   - With Trie: O(m × n × 4^L) - single traversal, prune early
   - Share prefix computation across words

2. **Optimizations to mention:**
   - Store complete word at end node (avoid rebuilding)
   - Clear word after finding (avoid duplicates)
   - Prune empty trie branches (advanced)

3. **Why mark with '#' not separate visited?**
   - Saves space (no extra m×n boolean array)
   - Works because we restore after backtrack
   - Classic grid DFS technique

4. **Time complexity explanation:**
   - m×n starting cells
   - 4^L branching (4 directions, depth L)
   - Trie pruning makes it faster in practice

## C++11 Specific Notes

```cpp
#include <vector>
#include <string>

// Trie node with word storage
struct TrieNode {
    TrieNode* children[26];
    std::string word;  // Store complete word at end
    TrieNode() : word("") {
        for (int i = 0; i < 26; i++) children[i] = nullptr;
    }
};

// Grid modification for visited tracking
board[r][c] = '#';  // Mark visited
// ... recursive DFS ...
board[r][c] = ch;   // Restore (backtrack)

// Lambda for bounds check (C++11)
auto inBounds = [&](int r, int c) {
    return r >= 0 && r < m && c >= 0 && c < n;
};
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Trie** | Manual struct | Custom structure |
| **Result** | `std::vector<std::string>` | Collect found words |
| **Grid** | `std::vector<std::vector<char>>` | Input board |
| **In-place marking** | `board[r][c] = '#'` | Avoid visited array |

**Advanced problem:** Combines Trie (data structure) with backtracking (algorithm). Master both components.

## Related Problems

- Word Search (single word)
- Boggle Game
- Longest Word in Dictionary
