# Implement Trie (Prefix Tree) - Solution

## The Core Insight

A Trie stores strings character by character in a tree structure. Each node represents a character, paths from root represent prefixes.

## Data Structure Design

```cpp
struct TrieNode {
    TrieNode* children[26];  // For lowercase letters
    bool isEndOfWord;

    TrieNode() : isEndOfWord(false) {
        memset(children, 0, sizeof(children));
    }
};
```

## Operations

### Insert(word)
```
1. Start at root
2. For each character:
   a. If child doesn't exist, create it
   b. Move to child
3. Mark final node as end of word
```

### Search(word)
```
1. Start at root
2. For each character:
   a. If child doesn't exist, return false
   b. Move to child
3. Return node.isEndOfWord
```

### StartsWith(prefix)
```
1. Start at root
2. For each character:
   a. If child doesn't exist, return false
   b. Move to child
3. Return true (prefix exists)
```

## Walkthrough Example

```
Insert "apple":
root → a → p → p → l → e*  (* = isEndOfWord)

Insert "app":
root → a → p → p*  (reuses existing path)
           ↓
           l → e*

Search "app": traverse to p*, isEndOfWord=true → true
Search "ap": traverse to p, isEndOfWord=false → false
StartsWith "app": path exists → true
```

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| Insert | O(m) | O(m) worst case |
| Search | O(m) | O(1) |
| StartsWith | O(m) | O(1) |

Where m = word length

**Total space: O(N × M × 26)** worst case, where N = number of words, M = avg length

## C++ Implementation

```cpp
class Trie {
    struct TrieNode {
        TrieNode* children[26] = {};
        bool isEnd = false;
    };

    TrieNode* root;

public:
    Trie() : root(new TrieNode()) {}

    void insert(const string& word) {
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

    bool search(const string& word) {
        TrieNode* node = find(word);
        return node && node->isEnd;
    }

    bool startsWith(const string& prefix) {
        return find(prefix) != nullptr;
    }

private:
    TrieNode* find(const string& s) {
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

## Alternative: Using HashMap for Children

```cpp
struct TrieNode {
    unordered_map<char, TrieNode*> children;
    bool isEnd = false;
};
```

Pros: Handles any character set, uses less memory if sparse
Cons: Slightly slower lookup than array

## Visual Representation

```
          root
         / | \
        a  b  ...
        |
        p
        |
        p* (app)
        |
        l
        |
        e* (apple)
```

## Edge Cases

1. **Empty string**: Insert creates nothing, search returns true if root.isEnd
2. **Prefix of existing word**: Separate isEnd flags
3. **Word is prefix of another**: Both stored correctly
4. **Same word twice**: Second insert just marks isEnd again

## Why Trie Over HashMap?

| Aspect | HashMap | Trie |
|--------|---------|------|
| Exact search | O(m) | O(m) |
| Prefix search | O(N×m) | O(m) |
| Memory (sparse) | Lower | Higher |
| Memory (many shared prefixes) | Higher | Lower |
| Autocomplete | Hard | Natural |

Trie excels at prefix-based operations.

---

# TECH LEAD ESCALATION

## The Interview Trap: Memory Layout of children[26]

**Problem: Each node allocates 26 pointers regardless of usage**

```cpp
struct TrieNode {
    TrieNode* children[26];  // 26 × 8 = 208 bytes on 64-bit
    bool isEnd;               // 1 byte + 7 padding = 8 bytes
};                            // Total: 216 bytes per node!
```

**Actual memory usage example:**
- Insert 10,000 words, average length 8
- Worst case nodes: 10,000 × 8 = 80,000 nodes
- Memory: 80,000 × 216 bytes = 17.3 MB

But most nodes have only 1-2 children → 90%+ of pointers are null.

**Production optimization 1: HashMap children**

```cpp
struct TrieNode {
    unordered_map<char, TrieNode*> children;
    bool isEnd = false;
};
// Only allocates for actual children
// Trade-off: Hash lookup vs array index
```

**Production optimization 2: Flat array with indices**

```cpp
class TrieFlat {
    struct Node {
        int children[26];  // Index into nodes array, -1 = null
        bool isEnd;
    };
    vector<Node> nodes;  // Contiguous allocation

    int newNode() {
        nodes.push_back(Node{});
        fill(nodes.back().children, nodes.back().children + 26, -1);
        return nodes.size() - 1;
    }
};
// Cache-friendly, single allocation
// Indices are 4 bytes vs 8-byte pointers
```

**Production optimization 3: Compressed Trie (Radix Tree)**

```cpp
struct RadixNode {
    string edge;  // Multiple characters per edge
    unordered_map<char, RadixNode*> children;
    bool isEnd;
};

// "apple", "application" share edge "appl"
//        root
//          |
//       "appl"
//        / \
//      "e"  "ication"
```

Reduces node count dramatically for similar prefixes.

## The Interview Trap: Missing Delete Operation

Most implementations forget delete. It's non-trivial:

```cpp
bool remove(const string& word) {
    return removeHelper(root, word, 0);
}

bool removeHelper(TrieNode* node, const string& word, int depth) {
    if (!node) return false;

    if (depth == word.size()) {
        if (!node->isEnd) return false;  // Word doesn't exist
        node->isEnd = false;

        // Can we delete this node?
        return isEmpty(node);
    }

    int idx = word[depth] - 'a';
    if (removeHelper(node->children[idx], word, depth + 1)) {
        delete node->children[idx];
        node->children[idx] = nullptr;

        // Can we delete current node?
        return !node->isEnd && isEmpty(node);
    }
    return false;
}

bool isEmpty(TrieNode* node) {
    for (int i = 0; i < 26; i++) {
        if (node->children[i]) return false;
    }
    return true;
}
```

**Why it's tricky:**
- Can't delete node if it's prefix of another word
- Must recursively clean up empty nodes
- Must handle concurrent access carefully

## Thread Safety Escalation

### Level 1: Single Mutex
```cpp
class ConcurrentTrie {
    std::mutex mtx;
    Trie trie;

    void insert(const string& word) {
        std::lock_guard<std::mutex> lock(mtx);
        trie.insert(word);
    }
};
```

### Level 2: Reader-Writer Lock
```cpp
class ConcurrentTrie {
    std::shared_mutex mtx;

    bool search(const string& word) {
        std::shared_lock<std::shared_mutex> lock(mtx);
        return trie.search(word);  // Read-only
    }

    void insert(const string& word) {
        std::unique_lock<std::shared_mutex> lock(mtx);
        trie.insert(word);  // Write
    }
};
```

### Level 3: Hand-over-Hand Locking

```cpp
struct TrieNode {
    std::shared_mutex mtx;
    TrieNode* children[26];
    bool isEnd;
};

void insert(const string& word) {
    TrieNode* node = root;
    node->mtx.lock();  // Lock root

    for (char c : word) {
        int idx = c - 'a';
        if (!node->children[idx]) {
            node->children[idx] = new TrieNode();
        }
        TrieNode* child = node->children[idx];
        child->mtx.lock();    // Lock child
        node->mtx.unlock();   // Release parent
        node = child;
    }
    node->isEnd = true;
    node->mtx.unlock();
}
```

**Benefit:** Writers on different paths don't block each other.
**Cost:** Lock per node traversal, complex deadlock avoidance.

### Level 4: Lock-Free (Read-Copy-Update style)

```cpp
class LockFreeTrie {
    struct TrieNode {
        atomic<TrieNode*> children[26];
        atomic<bool> isEnd;
    };

    void insert(const string& word) {
        TrieNode* node = root;
        for (char c : word) {
            int idx = c - 'a';
            TrieNode* child = node->children[idx].load(memory_order_acquire);
            if (!child) {
                TrieNode* newChild = new TrieNode();
                if (!node->children[idx].compare_exchange_strong(
                        child, newChild, memory_order_release)) {
                    delete newChild;  // Another thread created it
                    child = node->children[idx].load(memory_order_acquire);
                } else {
                    child = newChild;
                }
            }
            node = child;
        }
        node->isEnd.store(true, memory_order_release);
    }
};
```

**Note:** Delete is very hard in lock-free trie (needs hazard pointers or epoch-based reclamation).

## Interview Discussion Points

**Q: "How to implement autocomplete with ranking?"**

```cpp
struct TrieNode {
    TrieNode* children[26];
    int frequency;  // How often this word was searched/inserted
    string word;
};

vector<string> autocomplete(const string& prefix, int k) {
    TrieNode* node = find(prefix);
    if (!node) return {};

    // DFS to collect all words, then return top-k by frequency
    priority_queue<pair<int, string>> pq;
    collectWords(node, pq);

    vector<string> result;
    while (!pq.empty() && result.size() < k) {
        result.push_back(pq.top().second);
        pq.pop();
    }
    return result;
}
```

**Q: "How to handle case-insensitive search?"**

```cpp
int charToIndex(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a';
    return -1;  // Invalid
}
```

**Q: "Trie vs Ternary Search Tree?"**

| Aspect | Trie | TST |
|--------|------|-----|
| Space per node | O(alphabet) | O(1) (3 pointers) |
| Search | O(m) | O(m log alphabet) |
| Memory (sparse) | High | Low |
| Cache behavior | Poor (large nodes) | Better (smaller nodes) |

TST is better for large alphabets (unicode).

**Q: "How to serialize/deserialize a Trie?"**

```cpp
string serialize(TrieNode* node) {
    string result;
    result += node->isEnd ? '1' : '0';
    for (int i = 0; i < 26; i++) {
        if (node->children[i]) {
            result += ('a' + i);
            result += serialize(node->children[i]);
        }
    }
    result += '#';  // End of node marker
    return result;
}
```

**Q: "Comparison with hash-based prefix search?"**

For prefix "app", with hashmap you'd need:
- Store all prefixes: "a", "ap", "app", "appl", "apple" → 5× storage
- Or iterate all keys: O(N) per prefix query

Trie: O(m) regardless of dictionary size.
