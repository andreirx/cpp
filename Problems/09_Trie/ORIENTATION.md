# Trie (Prefix Tree)

## Relevance

A Trie is a **tree-like data structure for efficient string operations**—especially prefix-based queries. It enables O(m) search where m is the query length, independent of dictionary size.

**In practice**: Autocomplete systems, command palettes, asset name search, spell checkers, and any prefix-based filtering.

---

## C++ Implementation

```cpp
#include <unordered_map>
#include <string>
#include <vector>

// Basic TrieNode
struct TrieNode {
    std::unordered_map<char, TrieNode*> children;
    bool isEndOfWord = false;

    // Optional: store additional data
    // int count = 0;           // Count of words with this prefix
    // std::string word = "";   // Full word (for word search)
};

// Array-based (faster for lowercase letters)
struct TrieNodeArray {
    TrieNodeArray* children[26] = {nullptr};
    bool isEndOfWord = false;
};
```

---

## Detection Patterns

### Trie Problem Signals
| Signal | Example |
|--------|---------|
| "Prefix search" | Implement Trie |
| "Autocomplete" | Search suggestions |
| "Find all words starting with..." | Prefix queries |
| "Word dictionary with prefix operations" | Add/search with wildcards |
| "Word search in grid" | Word Search II |
| "Multiple string matching" | Find all dictionary words in text |

### Keywords
- "prefix"
- "dictionary"
- "autocomplete"
- "word search"
- "starts with"
- "multiple patterns"

---

## How to Think About These Problems

### The Trie Mental Model

```
Trie = Tree where each path from root represents a prefix

Words: "cat", "car", "card", "care", "dog"

              root
             /    \
            c      d
           /        \
          a          o
         / \          \
        t   r          g*
       *   /|\
          d* e*

* = end of word

Path root→c→a→t spells "cat"
Path root→c→a→r spells "car" (prefix of "card" and "care")
```

### Trie Operations

```
INSERT: Follow path, create nodes as needed, mark end
SEARCH: Follow path, check if end is marked
PREFIX: Follow path, return if all nodes exist

Time: O(m) for all operations, where m = word length
Space: O(total characters across all words)
```

### When to Use Trie vs HashMap

```
HashMap of words:
- O(m) insert/search per word
- No prefix operations
- Simple implementation

Trie:
- O(m) insert/search per word
- O(m) prefix check
- Can enumerate all words with prefix
- More memory efficient for shared prefixes
- Better for autocomplete/suggestions
```

---

## Solution Templates

### Basic Trie Implementation
```cpp
class Trie {
    struct TrieNode {
        TrieNode* children[26] = {nullptr};
        bool isEnd = false;
    };

    TrieNode* root;

public:
    Trie() {
        root = new TrieNode();
    }

    void insert(const std::string& word) {
        TrieNode* node = root;
        for (char c : word) {
            int idx = c - 'a';
            if (!node->children[idx]) {
                node->children[idx] = new TrieNode();
            }
            node = node->children[idx];
        }
        node->isEnd = true;
    }

    bool search(const std::string& word) {
        TrieNode* node = findNode(word);
        return node && node->isEnd;
    }

    bool startsWith(const std::string& prefix) {
        return findNode(prefix) != nullptr;
    }

private:
    TrieNode* findNode(const std::string& s) {
        TrieNode* node = root;
        for (char c : s) {
            int idx = c - 'a';
            if (!node->children[idx]) return nullptr;
            node = node->children[idx];
        }
        return node;
    }
};
```

### Trie with Wildcard Search
```cpp
bool searchWithWildcard(TrieNode* node, const std::string& word, int pos) {
    if (pos == word.size()) {
        return node->isEnd;
    }

    char c = word[pos];

    if (c == '.') {
        // Wildcard: try all children
        for (int i = 0; i < 26; i++) {
            if (node->children[i] &&
                searchWithWildcard(node->children[i], word, pos + 1)) {
                return true;
            }
        }
        return false;
    } else {
        int idx = c - 'a';
        if (!node->children[idx]) return false;
        return searchWithWildcard(node->children[idx], word, pos + 1);
    }
}
```

### Word Search II (Trie + Backtracking)
```cpp
class Solution {
    struct TrieNode {
        TrieNode* children[26] = {nullptr};
        std::string word = "";  // Store complete word at end
    };

    TrieNode* buildTrie(std::vector<std::string>& words) {
        TrieNode* root = new TrieNode();
        for (const std::string& word : words) {
            TrieNode* node = root;
            for (char c : word) {
                int idx = c - 'a';
                if (!node->children[idx]) {
                    node->children[idx] = new TrieNode();
                }
                node = node->children[idx];
            }
            node->word = word;
        }
        return root;
    }

    void dfs(std::vector<std::vector<char>>& board, int r, int c,
             TrieNode* node, std::vector<std::string>& result) {
        char ch = board[r][c];
        if (ch == '#' || !node->children[ch - 'a']) return;

        node = node->children[ch - 'a'];

        if (!node->word.empty()) {
            result.push_back(node->word);
            node->word = "";  // Avoid duplicates
        }

        board[r][c] = '#';  // Mark visited

        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};
        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];
            if (nr >= 0 && nr < board.size() &&
                nc >= 0 && nc < board[0].size()) {
                dfs(board, nr, nc, node, result);
            }
        }

        board[r][c] = ch;  // Restore
    }

public:
    std::vector<std::string> findWords(std::vector<std::vector<char>>& board,
                                        std::vector<std::string>& words) {
        TrieNode* root = buildTrie(words);
        std::vector<std::string> result;

        for (int r = 0; r < board.size(); r++) {
            for (int c = 0; c < board[0].size(); c++) {
                dfs(board, r, c, root, result);
            }
        }

        return result;
    }
};
```

### Autocomplete with Trie
```cpp
class AutocompleteSystem {
    struct TrieNode {
        std::unordered_map<char, TrieNode*> children;
        std::vector<std::pair<int, std::string>> suggestions;  // {-count, word}
    };

    TrieNode* root;

    void addWord(const std::string& word, int count) {
        TrieNode* node = root;
        for (char c : word) {
            if (!node->children[c]) {
                node->children[c] = new TrieNode();
            }
            node = node->children[c];
            updateSuggestions(node, word, count);
        }
    }

    void updateSuggestions(TrieNode* node, const std::string& word, int count) {
        // Maintain top 3 suggestions sorted by count
        node->suggestions.push_back({-count, word});
        std::sort(node->suggestions.begin(), node->suggestions.end());
        if (node->suggestions.size() > 3) {
            node->suggestions.pop_back();
        }
    }

public:
    std::vector<std::string> getSuggestions(const std::string& prefix) {
        TrieNode* node = root;
        for (char c : prefix) {
            if (!node->children[c]) return {};
            node = node->children[c];
        }

        std::vector<std::string> result;
        for (auto& [count, word] : node->suggestions) {
            result.push_back(word);
        }
        return result;
    }
};
```

---

## Trie Variations

### Compressed Trie (Radix Tree)
```
Regular:  c → a → t
Radix:    "cat" (single edge with multiple chars)

Useful when: Many long strings with few branches
```

### Suffix Trie
```
Insert all suffixes of a string
Enables: Substring search, longest repeated substring
```

### Ternary Search Trie
```
Each node has: left (less), middle (equal), right (greater)
More memory efficient for sparse alphabets
```

---

## Common Mistakes

1. **Forgetting to mark end of word**
   ```cpp
   // Wrong: insert without marking
   node = node->children[idx];  // At end of word
   // Missing: node->isEnd = true;
   ```

2. **Not checking null before accessing children**
   ```cpp
   // Wrong
   node = node->children[c - 'a'];  // Might be null!

   // Right
   if (!node->children[c - 'a']) return false;
   node = node->children[c - 'a'];
   ```

3. **Confusing search vs startsWith**
   ```cpp
   // search: must be complete word (isEnd = true)
   // startsWith: just needs path to exist
   ```

4. **Memory leaks**
   ```cpp
   // In interviews, usually acceptable to not free
   // In production, implement destructor or use smart pointers
   ```

---

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| Insert word | O(m) | O(m) new nodes max |
| Search word | O(m) | O(1) |
| Search prefix | O(m) | O(1) |
| All words with prefix | O(m + k) | O(k) |

Where m = word length, k = number of matching words

---

## Trie vs Alternatives

| Need | Best Choice |
|------|-------------|
| Exact match only | HashMap |
| Prefix queries | Trie |
| Fuzzy matching | Trie + edit distance |
| Substring search | Suffix array/tree |
| Range queries on strings | Trie |

---

## Interview Tips

1. **Draw the trie**: Visualize the tree structure
2. **Choose representation**: Array (26 chars) vs HashMap (sparse)
3. **Consider what to store at nodes**: Just bool? Count? Full word?
4. **For Word Search II**: Build trie from words, search in grid
5. **Mention tradeoffs**: Memory vs time, sparse vs dense alphabet

---

## Problems in This Category

| # | Problem | Key Technique |
|---|---------|---------------|
| 51 | Implement Trie | Basic trie operations |
| 52 | Word Search II | Trie + DFS backtracking |
