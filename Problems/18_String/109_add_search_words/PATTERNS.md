# Patterns to Recognize - Add and Search Word

## Pattern Category
**Trie with Wildcard DFS** - Standard Trie traversal with backtracking for wildcards.

## Recognition Triggers

1. **"Dictionary with wildcards"** - Need flexible pattern matching
2. **"Match any character"** - Wildcard requires exploring all branches
3. **"Add and search operations"** - Classic Trie use case
4. **"Prefix-based storage"** - Trie structure natural fit

## Mental Model

```
For search with '.':
    At each '.', try ALL 26 children recursively
    If ANY path leads to a complete word, return true

For normal character:
    Follow the specific child pointer
```

## Key Data Structures

| Approach | Data Structure | addWord | search |
|----------|---------------|---------|--------|
| HashMap | Hash set of words | O(1) | O(26^dots × n) |
| Trie | Prefix tree | O(m) | O(26^dots × m) |
| Trie + DFS | Prefix tree + backtracking | O(m) | O(26^dots × m) |

## Why Trie Beats HashMap

For search("b.."):
- HashMap: Must check every word that matches pattern
- Trie: Only explore branches from 'b', then all children twice

When dots are limited (constraint says max 3), Trie is efficient.

## Common Mistakes

1. **Forgetting isEndOfWord check**: Must verify word actually ends at final node
2. **Not handling dot at end**: "ba." must find "bad" as complete word
3. **Early termination on null child**: For normal chars, null = false; for '.', try others

## C++11 Specific Notes

```cpp
// Trie node with array children
struct TrieNode {
    TrieNode* children[26] = {nullptr};  // C++11 init
    bool isEnd = false;
};

// DFS with range-based loop
for (auto& child : node->children) {
    if (child && dfs(child, word, i+1)) return true;
}
```

## Related Problems

- Implement Trie (LC 208) - Basic Trie structure
- Word Search II (LC 212) - Trie + Grid DFS
- Design Search Autocomplete (LC 642) - Trie + ranking
