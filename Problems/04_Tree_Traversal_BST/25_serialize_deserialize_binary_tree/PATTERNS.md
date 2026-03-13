# Patterns to Recognize - Serialize and Deserialize Binary Tree

## Pattern Category
**Tree Encoding/Decoding with Null Markers**

## Recognition Triggers

1. **"Serialize" / "Deserialize"** - Convert to/from string
2. **"Binary tree" (not BST)** - Need null markers for structure
3. **"Design"** - Multiple valid approaches

## Key Insight: Preorder + Null Markers

Preorder traversal with explicit nulls uniquely defines tree structure.

```
    1
   / \
  2   3
     / \
    4   5

Serialized: "1,2,null,null,3,4,null,null,5,null,null"
```

## Serialize (Preorder DFS)

```cpp
string serialize(TreeNode* root) {
    if (!root) return "null,";
    return to_string(root->val) + "," +
           serialize(root->left) +
           serialize(root->right);
}
```

## Deserialize (Rebuild from Preorder)

```cpp
TreeNode* deserialize(string data) {
    queue<string> tokens;
    // Split data by comma into tokens
    stringstream ss(data);
    string token;
    while (getline(ss, token, ',')) tokens.push(token);

    return buildTree(tokens);
}

TreeNode* buildTree(queue<string>& tokens) {
    string val = tokens.front(); tokens.pop();
    if (val == "null") return nullptr;

    TreeNode* node = new TreeNode(stoi(val));
    node->left = buildTree(tokens);
    node->right = buildTree(tokens);
    return node;
}
```

## Alternative: Level Order (BFS)

```cpp
// Serialize: BFS, include nulls
// Deserialize: BFS, connect children level by level
```

Less elegant but also valid.

## Time & Space Complexity

- Serialize: O(n) time, O(n) output
- Deserialize: O(n) time, O(n) tree

## Why Preorder Works

- Root comes first → we know where to start
- Null markers → we know structure (which children are missing)
- Recursive structure → left subtree fully before right

## Common Mistakes

1. **Forgetting null markers**: Tree structure lost
2. **Using inorder alone**: Not unique without additional info
3. **Off-by-one in parsing**: Careful with delimiters
4. **Integer overflow**: Handle large values

## Interview Discussion Points

1. **Why not inorder?** - Not unique for binary tree
2. **Space efficiency?** - Could use bit encoding for nulls
3. **Streaming?** - Level order better for partial transmission

## C++11 Specific Notes

```cpp
#include <string>
#include <sstream>
#include <queue>

// String building with to_string (C++11)
std::string serialize(TreeNode* root) {
    if (!root) return "null,";
    return std::to_string(root->val) + "," +
           serialize(root->left) +
           serialize(root->right);
}

// String parsing with stringstream
std::stringstream ss(data);
std::string token;
while (std::getline(ss, token, ',')) {
    tokens.push(token);
}

// String to int (C++11)
int val = std::stoi(token);

// Using queue for tokens
std::queue<std::string> tokens;
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Int to String** | `std::to_string` | C++11 conversion |
| **String to Int** | `std::stoi` | C++11 conversion |
| **String Parsing** | `std::stringstream` | Split by delimiter |
| **Token Queue** | `std::queue<std::string>` | Process tokens in order |

**Senior-level question:** This tests tree understanding + string manipulation. Interviewers ask this for senior roles.

## Related Problems

- Serialize and Deserialize BST (can use preorder without nulls)
- Construct Binary Tree from Preorder and Inorder
- Encode N-ary Tree to Binary Tree
