# Word Search II - Solution

## The Core Insight

Build a Trie from the word list, then DFS from each cell checking against the Trie. This avoids redundant searches - the Trie prunes paths that can't form any word.

## Why Trie + DFS?

Without Trie: For each word, do separate DFS → O(W × M × N × 4^L)
With Trie: One DFS explores all words simultaneously → O(M × N × 4^L)

### How the Trie Prunes the Search Space

**The naive approach** searches for each word independently: start at every cell,
try to match word[0], word[1], ... character by character. For W words, this
repeats the entire grid search W times.

**With a Trie**, a single DFS explores ALL words simultaneously. At each cell,
instead of checking against one word, we check against the Trie node. The Trie
node encodes which characters can continue ANY word from the current prefix:

```
Searching from cell (0,0)='o' with words ["oath", "oar", "oat", "orange"]:

Without Trie: 4 separate DFS searches from (0,0)
With Trie:    1 DFS from (0,0), Trie node 'o' has children {a}
              → only explore cells containing 'a'
              → Trie node 'oa' has children {t, r, n}
              → explore cells containing 't', 'r', or 'n'
              → one traversal tests all 4 words
```

**Why 4^L is much smaller in practice:** The theoretical 4^L assumes every
direction at every step leads to a valid Trie child. In reality, at each cell the
Trie has at most a few valid children out of 26 possible letters. If only 2 of 4
neighboring cells match a Trie child, the branching factor drops from 4 to ~2,
and 2^L << 4^L. For a typical English dictionary, most Trie branches terminate
within a few characters, so the effective depth is much less than L.

**The pruning cut:** When `node->children[c - 'a']` is null, the DFS immediately
returns. This means: no word in the entire dictionary can continue with character
`c` after the current prefix. All words sharing that prefix are eliminated in
one check. Without the Trie, you'd only discover this after completing the
comparison for each individual word.

## Approach: Trie + Backtracking DFS

### Algorithm Steps

```
1. Build Trie from all words
2. For each cell (i, j) in board:
   a. DFS starting from (i, j) with Trie root
3. DFS(i, j, trieNode):
   a. If out of bounds or visited or no child for board[i][j]: return
   b. Move to child node
   c. If child.word exists: add to result, mark word as found
   d. Mark cell visited
   e. DFS in 4 directions
   f. Unmark cell (backtrack)
```

### Trie Modification

Store the complete word at terminal nodes (easier to collect results):

```cpp
struct TrieNode {
    TrieNode* children[26] = {};
    string word = "";  // Non-empty if this is end of a word
};
```

## Walkthrough Example

```
board:                    words: ["oath", "pea", "eat", "rain"]
o a a n
e t a e                   Trie:
i h k r                         root
s n s s                        / | \
                              o  p  e  r
                              |  |  |  |
                              a  e  a  a
                              |  |  |  |
                              t  a  t  i
                              |        |
                              h        n
                            (oath)  (pea) (eat) (rain)

DFS from (0,0)='o':
  Move to trie['o']
  DFS to (1,0)='e': no match in trie['o'].children
  DFS to (0,1)='a': match! Move to trie['o']['a']
    DFS to (0,2)='a': no child 'a' in current node
    DFS to (1,1)='t': match! Move to trie['o']['a']['t']
      DFS to (1,2)='a': no match
      DFS to (2,1)='h': match! word="oath" found!
```

## Complexity Analysis

**Time: O(M × N × 4^L)**
- M × N starting cells
- DFS explores up to 4^L paths (L = max word length)
- Trie pruning makes this much faster in practice

**Space: O(W × L)** for Trie + O(L) for DFS stack

## C++ Implementation

```cpp
class Solution {
    struct TrieNode {
        TrieNode* children[26] = {};
        string word = "";
    };

    TrieNode* root;
    vector<string> result;
    int dirs[4][2] = {{0,1}, {0,-1}, {1,0}, {-1,0}};

    void buildTrie(vector<string>& words) {
        root = new TrieNode();
        for (const string& word : words) {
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
    }

    void dfs(vector<vector<char>>& board, int i, int j, TrieNode* node) {
        char c = board[i][j];
        if (c == '#' || !node->children[c - 'a']) return;

        node = node->children[c - 'a'];
        if (!node->word.empty()) {
            result.push_back(node->word);
            node->word = "";  // Avoid duplicates
        }

        board[i][j] = '#';  // Mark visited
        for (auto& d : dirs) {
            int ni = i + d[0], nj = j + d[1];
            if (ni >= 0 && ni < board.size() && nj >= 0 && nj < board[0].size()) {
                dfs(board, ni, nj, node);
            }
        }
        board[i][j] = c;  // Restore
    }

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        buildTrie(words);
        for (int i = 0; i < board.size(); i++) {
            for (int j = 0; j < board[0].size(); j++) {
                dfs(board, i, j, root);
            }
        }
        return result;
    }
};
```

## Optimization: Trie Pruning

Remove Trie branches that have been fully matched:

```cpp
// After finding a word, if node has no more children, remove it
// This prevents revisiting dead-end paths
```

## Edge Cases

1. **No words found**: Return empty list
2. **Word appears multiple times in board**: Return once (handled by clearing node->word)
3. **Single cell board**: Check single-letter words
4. **Word longer than board path**: Trie naturally prunes these

---

# TECH LEAD ESCALATION

## The Interview Trap: Trie Node Pruning

**Problem: Dead branches slow down subsequent searches**

After finding "oath", the path o→a→t→h is useless. But we keep traversing it on every DFS.

**Optimization: Remove matched nodes**

```cpp
// Return true if this node should be deleted
bool dfs(vector<vector<char>>& board, int i, int j, TrieNode* node, TrieNode* parent, int childIdx) {
    char c = board[i][j];
    if (c == '#' || !node->children[c - 'a']) return false;

    TrieNode* child = node->children[c - 'a'];

    if (!child->word.empty()) {
        result.push_back(child->word);
        child->word = "";
    }

    board[i][j] = '#';
    bool canDelete = true;

    for (auto& d : dirs) {
        int ni = i + d[0], nj = j + d[1];
        if (valid(ni, nj)) {
            // Don't delete if any child DFS still needs this path
            canDelete &= dfs(board, ni, nj, child, node, c - 'a');
        }
    }
    board[i][j] = c;

    // Delete child if it's empty (no word, no children)
    if (canDelete && child->word.empty() && isEmpty(child)) {
        delete child;
        node->children[c - 'a'] = nullptr;
        return isEmpty(node) && node->word.empty();
    }
    return false;
}
```

**Impact:** On large word lists with many found words, this can reduce runtime by 10-50%.

## The Interview Trap: Stack Overflow on Deep Recursion

**Problem: DFS recursion depth = max word length**

For 15×15 board with words up to 100 chars:
- Stack frame ~100 bytes
- Depth 100 = 10KB stack per DFS path
- But with backtracking, max depth is bounded by word length

**Iterative approach with explicit stack:**

```cpp
struct State {
    int i, j;
    TrieNode* node;
    int dirIdx;
    char original;
};

void dfsIterative(vector<vector<char>>& board, int startI, int startJ) {
    stack<State> stk;
    stk.push({startI, startJ, root, 0, board[startI][startJ]});

    while (!stk.empty()) {
        State& s = stk.top();

        if (s.dirIdx == 0) {  // First visit
            char c = board[s.i][s.j];
            if (c == '#' || !s.node->children[c - 'a']) {
                stk.pop();
                continue;
            }
            s.node = s.node->children[c - 'a'];
            if (!s.node->word.empty()) {
                result.push_back(s.node->word);
                s.node->word = "";
            }
            board[s.i][s.j] = '#';
        }

        // Try next direction
        while (s.dirIdx < 4) {
            int ni = s.i + dirs[s.dirIdx][0];
            int nj = s.j + dirs[s.dirIdx][1];
            s.dirIdx++;
            if (valid(ni, nj)) {
                stk.push({ni, nj, s.node, 0, board[ni][nj]});
                break;
            }
        }

        if (s.dirIdx == 4) {  // All directions explored
            board[s.i][s.j] = s.original;
            stk.pop();
        }
    }
}
```

**Trade-off:** More complex code, but no recursion limit.

## Memory Layout: Avoiding String Copies

**Problem: Storing full word in each terminal node**

```cpp
struct TrieNode {
    string word = "";  // Full copy of word at each terminal
};
// 10,000 words avg 10 chars = 100KB just for word storage
```

**Optimization 1: Store pointer to original**

```cpp
class Solution {
    vector<string>* wordsRef;  // Pointer to original word list

    struct TrieNode {
        int wordIdx = -1;  // Index into wordsRef, -1 = not a word
    };

    // When found:
    if (node->wordIdx >= 0) {
        result.push_back((*wordsRef)[node->wordIdx]);
        node->wordIdx = -1;
    }
};
```

**Optimization 2: Build word during DFS**

```cpp
void dfs(board, i, j, node, string& path) {
    path.push_back(board[i][j]);

    if (node->isEnd) {
        result.push_back(path);  // Copy only when found
        node->isEnd = false;
    }

    // ... recurse ...

    path.pop_back();  // Backtrack
}
```

Builds word incrementally, avoids storing in Trie nodes.

## Thread Safety: Parallel Board Search

### Approach 1: Partition Board

```cpp
void findWordsParallel(vector<vector<char>>& board, vector<string>& words) {
    buildTrie(words);  // Sequential

    int rows = board.size();
    int numThreads = 4;
    int rowsPerThread = rows / numThreads;

    vector<future<vector<string>>> futures;

    for (int t = 0; t < numThreads; t++) {
        int startRow = t * rowsPerThread;
        int endRow = (t == numThreads - 1) ? rows : startRow + rowsPerThread;

        futures.push_back(async([&, startRow, endRow]() {
            vector<string> localResult;
            // DFS from cells in [startRow, endRow)
            // Problem: DFS crosses partition boundaries!
            return localResult;
        }));
    }

    // Merge results, deduplicate
}
```

**Problem:** DFS paths cross row boundaries. Can't cleanly partition.

### Approach 2: Per-Cell Parallelism

```cpp
void findWordsParallel(vector<vector<char>>& board, vector<string>& words) {
    buildTrie(words);

    // Each cell search is independent (uses local board copy)
    vector<future<vector<string>>> futures;

    for (int i = 0; i < board.size(); i++) {
        for (int j = 0; j < board[0].size(); j++) {
            futures.push_back(async([&, i, j]() {
                auto localBoard = board;  // Copy for thread safety
                vector<string> localResult;
                dfs(localBoard, i, j, root, localResult);
                return localResult;
            }));
        }
    }

    // Merge and deduplicate
    set<string> seen;
    for (auto& f : futures) {
        for (auto& w : f.get()) {
            if (seen.insert(w).second) {
                result.push_back(w);
            }
        }
    }
}
```

**Trade-off:** Board copy overhead, but enables parallelism.

## Interview Discussion Points

**Q: "What if the word list is huge (1 million words)?"**

1. **Build Trie offline:** Pre-compute and serialize
2. **Memory-mapped Trie:** Load from disk on demand
3. **Bloom filter pre-check:** Skip cells that can't start any word

```cpp
bitset<26> validStarters;
for (const string& w : words) {
    validStarters[w[0] - 'a'] = true;
}

void dfs(int i, int j) {
    if (!validStarters[board[i][j] - 'a']) return;  // Quick reject
    // ... normal DFS
}
```

**Q: "What if the board is huge (1000×1000)?"**

1. **Limit word length:** Most searches don't need paths > 15-20 chars
2. **Bidirectional search:** Build Trie of reversed words, search from both ends
3. **Index first characters:** Only start DFS from cells matching word starts

**Q: "How to return positions of found words?"**

```cpp
struct FoundWord {
    string word;
    vector<pair<int,int>> path;
};

void dfs(board, i, j, node, vector<pair<int,int>>& path, vector<FoundWord>& results) {
    path.push_back({i, j});

    if (node->isEnd) {
        results.push_back({node->word, path});
    }
    // ... recurse ...

    path.pop_back();
}
```

**Q: "What if words can overlap (same cell used by multiple words)?"**

Current implementation handles this - each DFS is independent. The `#` marker only prevents cycles within a single word search.

**Q: "Comparison with Aho-Corasick algorithm?"**

| Aspect | Trie + DFS | Aho-Corasick |
|--------|------------|--------------|
| Input type | 2D grid | 1D text stream |
| Pattern matching | Path search | Failure links |
| Use case | Word search game | Multi-pattern string matching |
| Complexity | O(M×N×4^L) | O(text + matches) |

Aho-Corasick doesn't directly apply to 2D grid search.
