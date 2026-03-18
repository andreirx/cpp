# Patterns to Recognize - Longest Word in Dictionary

## Pattern Category
**Trie with Complete Prefix Constraint** - Find longest path where every node is a word end.

## Recognition Triggers

1. **"Built one character at a time"** - Every prefix must exist
2. **"Longest word with all prefixes present"** - Trie path validation
3. **"Lexicographically smallest"** - Natural Trie ordering helps
4. **Dictionary/word list problems** - Trie is often optimal

## Mental Model

```
Build Trie from all words
BFS/DFS through Trie, but ONLY follow nodes that are word ends
Track the longest word found

Key: if a node is NOT a word end, we can't continue through it
(because that prefix doesn't exist as a word)
```

## Key Data Structures

| Approach | Data Structure | Time | Space |
|----------|---------------|------|-------|
| Brute Force | Sort + Check all prefixes | O(n × m²) | O(n × m) |
| HashSet | Set + Check prefixes | O(n × m) | O(n × m) |
| Trie + BFS | Prefix tree + level traversal | O(n × m) | O(n × m) |

## Why Trie + BFS

- Building Trie: O(total characters)
- BFS ensures we explore level by level
- Lexicographical order comes free (explore children 'a' to 'z')
- Can prune: if node isn't word end, don't add children to queue

## Common Mistakes

1. **Forgetting lexicographical tie-breaker**: Must return smallest when lengths equal
2. **Not checking all prefixes**: Word "abc" needs "a", "ab", AND "abc" all in dictionary
3. **Empty string case**: If no valid word exists, return ""

## C++11 Specific Notes

```cpp
// BFS with queue
std::queue<TrieNode*> q;
q.push(root);

while (!q.empty()) {
    TrieNode* node = q.front();
    q.pop();

    // Only add children that are word ends
    for (int i = 0; i < 26; ++i) {
        if (node->children[i] && node->children[i]->isEnd) {
            q.push(node->children[i]);
        }
    }
}
```

## Related Problems

- Implement Trie (LC 208) - Basic structure
- Replace Words (LC 648) - Prefix replacement
- Longest Word With All Prefixes (similar concept)
