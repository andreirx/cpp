# Design In-Memory File System

## Problem Statement
Design an in-memory file system that supports:
- **mkdir(path)**: Creates a new directory at the given path (all intermediate directories exist)
- **addContentToFile(filePath, content)**: Creates file or appends content if exists
- **readContentFromFile(filePath)**: Returns file content
- **ls(path)**: Lists directory contents (sorted) or returns file name if path is a file

## Constraints
- Path format: `/a/b/c` (Unix-style, starts with `/`)
- File and directory names: lowercase letters and digits only
- Operations are always valid (no need to validate paths)
- Number of operations: up to 10^4

## Examples

### Example 1
```
mkdir("/a/b/c")
addContentToFile("/a/b/c/d", "hello")
ls("/")           → ["a"]
ls("/a/b")        → ["c"]
ls("/a/b/c/d")    → ["d"]
readContentFromFile("/a/b/c/d") → "hello"
```

### Example 2
```
mkdir("/goowmfn")
ls("/goowmfn")    → []
ls("/")           → ["goowmfn"]
addContentToFile("/goowmfn/c", "sbd")
ls("/")           → ["goowmfn"]
ls("/goowmfn/c")  → ["c"]
readContentFromFile("/goowmfn/c") → "sbd"
```

## Key Insights

1. **Trie Structure**: File system is naturally a trie where each node represents a directory or file

2. **Node Differentiation**: Each node must distinguish between:
   - Directory (has children, no content)
   - File (has content, may or may not have children conceptually - but typically not)

3. **Path Parsing**: Split path by `/` to traverse the trie

4. **Sorted Output**: `ls` returns lexicographically sorted names - use `std::map` for automatic ordering

5. **Content Append**: Files support appending, not just overwriting

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| mkdir | O(path_length) | O(path_length) |
| addContentToFile | O(path_length + content_length) | O(content_length) |
| readContentFromFile | O(path_length) | O(1) |
| ls | O(path_length + K log K) | O(K) for K entries |

## Related Problems
- Trie (Prefix Tree) - Same underlying structure
- LRU Cache - Similar composite data structure design
- Design Twitter - System design with multiple operations
