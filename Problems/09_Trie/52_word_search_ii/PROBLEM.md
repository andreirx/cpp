# Word Search II

**Difficulty:** Hard
**Category:** Trie, DFS, Backtracking

## Problem Statement
Given a 2D board and a list of words, find all words that can be formed by sequentially adjacent cells.

## Key Insight
Build Trie from words, then DFS on board. Trie enables early termination.

```cpp
class Solution {
    struct TrieNode {
        TrieNode* children[26] = {};
        string* word = nullptr;  // Store word at end
    };

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        TrieNode* root = buildTrie(words);
        vector<string> result;

        for (int i = 0; i < board.size(); i++) {
            for (int j = 0; j < board[0].size(); j++) {
                dfs(board, i, j, root, result);
            }
        }
        return result;
    }

private:
    void dfs(vector<vector<char>>& board, int i, int j, TrieNode* node, vector<string>& result) {
        char c = board[i][j];
        if (c == '#' || !node->children[c - 'a']) return;

        node = node->children[c - 'a'];
        if (node->word) {
            result.push_back(*node->word);
            node->word = nullptr;  // Avoid duplicates
        }

        board[i][j] = '#';  // Mark visited
        int dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0};
        for (int d = 0; d < 4; d++) {
            int ni = i + dx[d], nj = j + dy[d];
            if (ni >= 0 && ni < board.size() && nj >= 0 && nj < board[0].size()) {
                dfs(board, ni, nj, node, result);
            }
        }
        board[i][j] = c;  // Restore
    }

    TrieNode* buildTrie(vector<string>& words) {
        TrieNode* root = new TrieNode();
        for (string& w : words) {
            TrieNode* node = root;
            for (char c : w) {
                if (!node->children[c - 'a']) node->children[c - 'a'] = new TrieNode();
                node = node->children[c - 'a'];
            }
            node->word = &w;
        }
        return root;
    }
};
```
