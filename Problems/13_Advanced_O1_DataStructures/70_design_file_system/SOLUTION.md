# Design In-Memory File System - Solution

## The Core Insight

File system is a **Trie** where:
- Each node represents a directory or file
- Children are subdirectories/files
- Files have content, directories have children

## Data Structure Design

```cpp
struct FSNode {
    bool isFile = false;
    string content;  // Only for files
    map<string, FSNode*> children;  // Sorted for ls output
};
```

## Operations

### mkdir(path)

```
1. Parse path into components
2. Traverse from root, creating nodes as needed
3. All created nodes are directories (isFile = false)
```

### addContentToFile(path, content)

```
1. Parse path, traverse creating nodes as needed
2. Mark final node as file
3. Append content
```

### readContentFromFile(path)

```
1. Traverse to node
2. Return node.content
```

### ls(path)

```
1. Traverse to node
2. If file: return [filename]
3. If directory: return sorted list of children names
```

## Complexity Analysis

**All operations: O(path_length)**

Specifically O(L × C) where L = path length, C = comparison cost

**Space: O(total content + number of nodes)**

## C++ Implementation

```cpp
class FileSystem {
    struct FSNode {
        bool isFile = false;
        string content;
        map<string, FSNode*> children;
    };

    FSNode* root;

    vector<string> parsePath(const string& path) {
        vector<string> parts;
        stringstream ss(path);
        string part;
        while (getline(ss, part, '/')) {
            if (!part.empty()) parts.push_back(part);
        }
        return parts;
    }

    FSNode* traverse(const string& path, bool create = false) {
        FSNode* node = root;
        for (const string& part : parsePath(path)) {
            if (!node->children.count(part)) {
                if (create) node->children[part] = new FSNode();
                else return nullptr;
            }
            node = node->children[part];
        }
        return node;
    }

public:
    FileSystem() : root(new FSNode()) {}

    vector<string> ls(const string& path) {
        FSNode* node = path == "/" ? root : traverse(path);
        if (node->isFile) {
            auto parts = parsePath(path);
            return {parts.back()};
        }
        vector<string> result;
        for (auto& [name, _] : node->children) {
            result.push_back(name);
        }
        return result;
    }

    void mkdir(const string& path) {
        traverse(path, true);
    }

    void addContentToFile(const string& path, const string& content) {
        FSNode* node = traverse(path, true);
        node->isFile = true;
        node->content += content;
    }

    string readContentFromFile(const string& path) {
        return traverse(path)->content;
    }
};
```

## Walkthrough Example

```
mkdir("/a/b/c")
Tree: root → a → b → c

addContentToFile("/a/b/c/d", "hello")
Tree: root → a → b → c → d (file, content="hello")

ls("/") → ["a"]
ls("/a/b") → ["c"]
ls("/a/b/c/d") → ["d"] (it's a file)

readContentFromFile("/a/b/c/d") → "hello"
```

## Key Insight: Why map Not unordered_map?

`ls` must return sorted results. `std::map` keeps children sorted by name automatically. With `unordered_map`, we'd need to sort on each `ls` call.

## Edge Cases

1. **Root path "/"**: Handle specially in ls
2. **Nested mkdir**: Creates all intermediate directories
3. **File then add more content**: Appends to existing
4. **Empty directory**: ls returns []

---

# TECH LEAD ESCALATION

## The Interview Trap: Path Parsing Edge Cases

**Pitfalls with stringstream parsing:**

```cpp
vector<string> parsePath(const string& path) {
    vector<string> parts;
    stringstream ss(path);
    string part;
    while (getline(ss, part, '/')) {
        if (!part.empty()) parts.push_back(part);
    }
    return parts;
}

// Edge cases:
// "/" → []  (correct)
// "/a" → ["a"]  (correct)
// "/a/" → ["a"]  (correct - trailing slash ignored)
// "//a" → ["a"]  (correct - double slash handled)
// "" → []  (is this valid input?)
```

**Production file systems handle:**
- `.` (current directory)
- `..` (parent directory)
- Symbolic links
- Case sensitivity (or not)
- Path length limits

**Extension for . and ..:**

```cpp
FSNode* traverse(const string& path, bool create = false) {
    FSNode* node = root;
    vector<FSNode*> stack;  // For handling ..

    for (const string& part : parsePath(path)) {
        if (part == ".") continue;
        if (part == "..") {
            if (!stack.empty()) {
                node = stack.back();
                stack.pop_back();
            }
            continue;
        }
        stack.push_back(node);
        // Normal traversal...
    }
    return node;
}
```

## Memory Layout: String Content Storage

**Problem: Large file content in single string**

```cpp
struct FSNode {
    string content;  // Could be gigabytes
};
```

**Production approach: Block storage**

```cpp
struct FSNode {
    bool isFile = false;
    vector<shared_ptr<Block>> blocks;  // Fixed-size blocks
    size_t size;
};

struct Block {
    static const size_t SIZE = 4096;
    char data[SIZE];
    size_t used;
};
```

Benefits:
- Memory-mapped I/O friendly
- Partial reads/writes without copying entire file
- Deduplication possible (same block content → same block)

## Thread Safety Escalation

### Level 1: Single Global Lock
```cpp
class ConcurrentFileSystem {
    std::mutex mtx;
    FileSystem fs;
};
```

**Problem:** Reading `/a/b/c` blocks writing `/x/y/z`.

### Level 2: Per-Node Locks (Fine-Grained)

```cpp
struct FSNode {
    std::shared_mutex mtx;  // Per-node lock
    // ...
};

FSNode* traverse(const string& path) {
    FSNode* node = root;
    node->mtx.lock_shared();  // Read lock on root

    for (const string& part : parsePath(path)) {
        FSNode* child = node->children[part];
        child->mtx.lock_shared();  // Lock child
        node->mtx.unlock_shared();  // Release parent
        node = child;
    }
    return node;  // Caller holds lock
}
```

**Hand-over-hand locking:** Always hold parent lock while acquiring child lock to prevent races.

### Level 3: Read-Copy-Update (RCU)

For read-heavy workloads (ls, readContent dominate):
```cpp
class RCUFileSystem {
    atomic<FSNode*> root;

    vector<string> ls(const string& path) {
        FSNode* snapshot = root.load(memory_order_acquire);
        // Traverse snapshot - no locks needed
        // Writers create new tree with changes, then atomic swap
    }
};
```

Used in Linux kernel for VFS caching.

## Interview Discussion Points

**Q: "How to support rm (delete)?"**

```cpp
bool rm(const string& path, bool recursive = false) {
    auto parts = parsePath(path);
    string name = parts.back();
    parts.pop_back();

    FSNode* parent = traverse(joinPath(parts));
    FSNode* target = parent->children[name];

    if (target->isFile || (recursive && allFilesRecursive(target))) {
        deleteRecursive(target);
        parent->children.erase(name);
        return true;
    }
    return false;  // Non-empty directory without -r
}
```

**Q: "How to support mv (move/rename)?"**

```cpp
void mv(const string& src, const string& dst) {
    auto srcParts = parsePath(src);
    string srcName = srcParts.back();
    srcParts.pop_back();

    auto dstParts = parsePath(dst);
    string dstName = dstParts.back();
    dstParts.pop_back();

    FSNode* srcParent = traverse(joinPath(srcParts));
    FSNode* dstParent = traverse(joinPath(dstParts), true);

    // Move the pointer (no copy!)
    dstParent->children[dstName] = srcParent->children[srcName];
    srcParent->children.erase(srcName);
}
```

O(1) pointer move vs O(size) content copy.

**Q: "How to find all files matching a pattern (like find -name '*.cpp')?"**

```cpp
void findRecursive(FSNode* node, const string& pattern,
                   const string& currentPath, vector<string>& results) {
    for (auto& [name, child] : node->children) {
        string childPath = currentPath + "/" + name;
        if (child->isFile && matches(name, pattern)) {
            results.push_back(childPath);
        }
        if (!child->isFile) {
            findRecursive(child, pattern, childPath, results);
        }
    }
}
```

O(total nodes) traversal. Real file systems use indexed metadata.

**Q: "File vs directory: Can same name be both?"**

In this design, no. A node is either file OR directory. Real file systems (POSIX) also enforce this - cannot have file and directory with same name in same parent.
