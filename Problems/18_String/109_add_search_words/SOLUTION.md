# Add and Search Word - Solution

## The Core Insight

A regular Trie handles exact prefix matching in O(m) time. The challenge here is the wildcard '.'. When we encounter a dot, we must explore ALL possible children because any character could match.

This transforms the search from a single path traversal into a DFS exploration.

## What is a Trie?

A Trie (pronounced "try," from re**trie**val) is a tree where each edge represents a
character and each path from root to a node represents a prefix. Words that share prefixes
share the corresponding path in the tree.

```
Insert "bad", "bat", "bar", "dad":

        root
       /    \
      b      d
      |      |
      a      a
    / | \    |
   d*  r*  t*  d*

Each * marks a node where isEndOfWord = true.
"ba" is a shared prefix — stored once, not three times.
```

### How It Works Under the Hood

Each node contains:
1. **children[26]**: An array of 26 pointers (one per letter a-z). `children[c - 'a']`
   points to the child node for character c, or nullptr if that child doesn't exist.
2. **isEndOfWord**: A boolean marking whether a complete word ends at this node.

**Insert "cat":**
```
root.children['c'-'a'] → create node C
C.children['a'-'a']    → create node A
A.children['t'-'a']    → create node T, set T.isEndOfWord = true
```

**Search "cat":**
```
root → children['c'-'a'] → node C (exists? yes)
C    → children['a'-'a'] → node A (exists? yes)
A    → children['t'-'a'] → node T (exists? yes, isEndOfWord? yes)
→ Found
```

**Search "car":**
```
root → C → A → children['r'-'a'] → nullptr → Not found
```

### Why O(m) Operations

Every insert and search follows exactly one path of length m (the word length). At each
node, the array lookup `children[c - 'a']` is O(1) — direct index, no comparisons. Total:
m lookups, each O(1), giving O(m).

Compare to a balanced BST of strings: searching requires O(m log n) because each of the
O(log n) BST comparisons takes O(m) to compare strings. The Trie eliminates the log n
factor by not comparing full strings — it processes one character at a time.

### Memory Trade-offs

**Array children (children[26]):**
- Pro: O(1) child lookup
- Con: 26 pointers per node, most null in sparse Tries
- Each node: 26 × 8 bytes (pointers) + 1 byte (bool) = 209 bytes on 64-bit

**Hash map children (unordered_map<char, TrieNode*>):**
- Pro: Only stores existing children (space-efficient for sparse data)
- Con: Hash overhead per lookup, worse cache locality
- Each node: ~56 bytes overhead + per-entry cost

For problems with lowercase English letters only (26 chars), array is standard. For Unicode
or large alphabets, hash map is necessary.

### Trie vs Hash Set

| Operation | Trie | Hash Set |
|---|---|---|
| Insert word | O(m) | O(m) average |
| Exact search | O(m) | O(m) average |
| Prefix search | O(m) | O(n × m) scan all words |
| Wildcard search | O(26^dots × m) | O(n × m) check all words |
| Space | O(total chars × 26 ptrs) | O(total chars) |

Trie wins when you need prefix operations or wildcard matching. Hash set wins when you
only need exact lookups and want minimal memory.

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
