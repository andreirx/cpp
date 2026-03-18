# Add and Search Word - Solution

## The Core Insight

A regular Trie handles exact prefix matching in O(m) time. The challenge here is the wildcard '.'. When we encounter a dot, we must explore ALL possible children because any character could match.

This transforms the search from a single path traversal into a DFS exploration.

## Approach: Trie + DFS

### Data Structure

```
TrieNode:
    children[26]  // One slot per letter a-z
    isEndOfWord   // Marks complete word

WordDictionary:
    root          // Root TrieNode (empty)
```

### addWord Operation

Standard Trie insertion:
1. Start at root
2. For each character, navigate to child (create if needed)
3. Mark final node as word end

Time: O(m) where m = word length

### search Operation

DFS with branching on wildcards:
1. Start at root with index 0
2. If current char is '.':
   - Try ALL 26 children recursively
   - If ANY returns true, return true
3. If current char is letter:
   - Navigate to that specific child
   - If null, return false
4. At end of word, check isEndOfWord

Time: O(26^d × m) where d = number of dots, m = word length

## Walkthrough Example

```
addWord("bad"), addWord("dad"), addWord("mad")

Trie structure:
        root
       / | \
      b  d  m
      |  |  |
      a  a  a
      |  |  |
      d* d* d*   (* = isEndOfWord)

search("b.."):
1. 'b' → go to 'b' node
2. '.' → try all children of 'b': only 'a' exists
3. '.' → try all children of 'a': only 'd' exists
4. 'd' is end of word → return true
```

## Complexity Analysis

**addWord:**
- Time: O(m)
- Space: O(m) new nodes

**search:**
- Time: O(26^d × m) worst case
  - In practice much faster due to sparse Trie
  - Constraint limits d ≤ 3, so O(26^3 × m) = O(17576 × m)
- Space: O(m) recursion depth

**Total Space:** O(total characters across all words)

## Edge Cases

1. **All dots**: "..." matches any 3-letter word
2. **No match exists**: Return false, don't forget null checks
3. **Empty dictionary**: Root exists but has no children
4. **Word is prefix**: "ba" doesn't match "bad" (check isEndOfWord)

## Optimization

For limited dots (≤ 3), we can also precompute all patterns:
- Store "bad" under patterns: "bad", ".ad", "b.d", "ba.", "..d", ".a.", "b..", "..."
- Search becomes O(1) HashMap lookup
- Trade-off: More memory, faster search

But Trie + DFS is cleaner and preferred in interviews.
