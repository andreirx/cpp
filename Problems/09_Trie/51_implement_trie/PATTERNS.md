# Patterns to Recognize - Implement Trie

## Pattern Category
**Prefix Tree Data Structure**

## Recognition Triggers

1. **"Prefix search"** - Trie is optimal
2. **"Autocomplete"** - Classic trie use case
3. **"Word dictionary"** - Efficient string storage

## Key Insight

Each node has children for each possible character.
Path from root to node represents a prefix.

## The Structure

```cpp
class TrieNode {
public:
    TrieNode* children[26];
    bool isEnd;

    TrieNode() : isEnd(false) {
        for (int i = 0; i < 26; i++) children[i] = nullptr;
    }
};
```

## Core Operations

```cpp
class Trie {
    TrieNode* root;

public:
    Trie() : root(new TrieNode()) {}

    void insert(string word) {
        TrieNode* node = root;
        for (char c : word) {
            int idx = c - 'a';
            if (!node->children[idx])
                node->children[idx] = new TrieNode();
            node = node->children[idx];
        }
        node->isEnd = true;
    }

    bool search(string word) {
        TrieNode* node = findNode(word);
        return node && node->isEnd;
    }

    bool startsWith(string prefix) {
        return findNode(prefix) != nullptr;
    }

private:
    TrieNode* findNode(string& s) {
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

## Time & Space Complexity

| Operation | Time | Space |
|-----------|------|-------|
| Insert | O(m) | O(m) |
| Search | O(m) | O(1) |
| StartsWith | O(m) | O(1) |

Where m = length of word/prefix.

## Trie vs HashMap

| Aspect | Trie | HashMap |
|--------|------|---------|
| Prefix search | O(p) | O(n × p) |
| Exact match | O(m) | O(m) |
| Space | Higher | Lower |
| Autocomplete | Efficient | Inefficient |

## Common Mistakes

1. **Forgetting isEnd**: "app" shouldn't match if only "apple" inserted
2. **Array vs map**: Use array for known alphabet, map for unicode
3. **Memory leaks**: Implement destructor for cleanup

## Variations

- **Compressed Trie (Radix Tree)**: Merge single-child nodes
- **Ternary Search Trie**: Three children (less, equal, greater)
- **Suffix Trie**: All suffixes, for substring matching

## Interview Discussion Points

1. **Why trie over hash set for prefix search?**
   - HashSet: O(n × p) to find all words with prefix
   - Trie: O(p + m) where m = matching words
   - Trie shares common prefixes efficiently

2. **Array vs unordered_map for children?**
   - Array[26]: O(1) access, fixed 26 pointers per node
   - Map: dynamic size, better for sparse/unicode
   - Interview default: array for lowercase a-z

3. **Memory management?**
   - No built-in destructor shown - memory leak!
   - Add destructor with recursive delete
   - In interview, mention but don't implement

4. **Practical relevance:**
   - Autocomplete for asset names
   - Text search in creative tools
   - Command palette prefix matching

## C++11 Specific Notes

```cpp
// Array initialization (C++11 range-for alternative)
TrieNode() : isEnd(false) {
    for (int i = 0; i < 26; i++) children[i] = nullptr;
}

// Modern alternative with std::array (C++11)
#include <array>
std::array<TrieNode*, 26> children;
children.fill(nullptr);  // In constructor

// Character to index
int idx = c - 'a';  // Works for lowercase only

// Using unordered_map for unicode support
#include <unordered_map>
std::unordered_map<char, TrieNode*> children;
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Children** | `TrieNode* children[26]` or `std::array` | O(1) child access |
| **Alternative** | `std::unordered_map<char, TrieNode*>` | Unicode/sparse support |
| **End Marker** | `bool isEnd` | Distinguish prefix vs word |
| **String Iteration** | Range-based for | Clean character access |

## Memory Management (Important for C++!)

```cpp
// Destructor to prevent memory leaks
~TrieNode() {
    for (auto child : children) {
        delete child;  // Recursively deletes
    }
}

// Or use smart pointers (C++11)
std::unique_ptr<TrieNode> children[26];
```

## Related Problems

- Word Search II
- Design Add and Search Words
- Replace Words
- Implement Magic Dictionary
