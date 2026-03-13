# Design In-Memory File System - Patterns

## Pattern Category
**Trie-Based System Design**

## Core Pattern: Hierarchical Namespace with Trie

### Why Trie?
- File paths are naturally hierarchical (like word prefixes)
- Each path component is a "character" in trie terms
- Directories are internal nodes, files are marked nodes with content
- O(path_length) access for all operations

### Data Structure Design

```cpp
struct FSNode {
    bool isFile = false;
    std::string content;                    // Only for files
    std::map<std::string, FSNode*> children; // Sorted by name
};
```

## Pattern: Path Parsing

```cpp
std::vector<std::string> parsePath(const std::string& path) {
    std::vector<std::string> parts;
    std::stringstream ss(path);
    std::string part;
    while (std::getline(ss, part, '/')) {
        if (!part.empty()) {
            parts.push_back(part);
        }
    }
    return parts;
}
```

## Pattern: Trie Traversal with Creation

```cpp
FSNode* traverse(const std::string& path, bool create = false) {
    FSNode* node = root;
    for (const auto& part : parsePath(path)) {
        if (node->children.find(part) == node->children.end()) {
            if (create) {
                node->children[part] = new FSNode();
            } else {
                return nullptr;
            }
        }
        node = node->children[part];
    }
    return node;
}
```

## Detection Signals

1. **Hierarchical paths**: Unix-like `/a/b/c` structure
2. **Multiple node types**: Files vs directories
3. **CRUD operations on paths**: create, read, list, modify
4. **Sorted listing requirement**: Natural fit for `std::map`

## Interview Variations

### Variation 1: Add delete operation
```cpp
void rm(const std::string& path) {
    // Find parent, remove child from map
}
```

### Variation 2: Add move/rename
```cpp
void mv(const std::string& src, const std::string& dst) {
    // Remove from old parent, add to new parent
}
```

### Variation 3: Search by pattern (like `find`)
```cpp
std::vector<std::string> find(const std::string& pattern) {
    // DFS with wildcard matching
}
```

## Common Mistakes

1. **Not handling root "/" correctly**: `ls("/")` should work
2. **Forgetting empty strings in split**: `/a/b/` produces empty string at end
3. **File vs directory confusion**: A path can be a file, treat differently in `ls`
4. **Memory leaks**: Raw pointers without cleanup (use smart pointers in production)

## C++ STL Choices

| Need | Choice | Why |
|------|--------|-----|
| Sorted children | `std::map` | Auto-sorted keys for `ls` |
| Path parsing | `std::stringstream` | Clean split by delimiter |
| Content storage | `std::string` | Append with `+=` |
| Result collection | `std::vector` | Ordered output |

## Mental Model

Think of it as a **Unix inode table simplified**:
- Each FSNode is like an inode
- `children` map is the directory entry table
- `content` is the file data block
- `isFile` is the file type flag
