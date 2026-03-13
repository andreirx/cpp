# Tree Traversal & Binary Search Trees

## Relevance

Trees are **hierarchical data structures** that appear everywhere: file systems, DOM, organization charts, expression parsing, and decision making. BSTs add the **ordering property** that enables efficient search.

**In practice**: Document structure (layers, groups), expression trees in After Effects, asset hierarchies, undo/redo history, and any nested structure.

---

## C++ STL Tools

```cpp
#include <queue>           // Level-order traversal
#include <stack>           // Iterative traversal
#include <algorithm>       // max, min
#include <climits>         // INT_MIN, INT_MAX
#include <sstream>         // Serialization

// Tree node definition
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// BST property: left < node < right (for all descendants)
```

---

## Detection Patterns

### Tree Problem Signals
| Signal | Example |
|--------|---------|
| "Given a binary tree" | Any tree problem |
| "Root to leaf" | Path sum, depth |
| "Level by level" | Level order traversal |
| "Serialize/deserialize" | Convert to/from string |
| "Lowest common ancestor" | LCA problems |

### BST-Specific Signals
| Signal | Example |
|--------|---------|
| "Binary search tree" | BST problems |
| "Sorted order" | In-order traversal |
| "Kth smallest/largest" | Order statistics |
| "Validate BST" | Check ordering property |
| "Range queries" | BST range operations |

### Traversal Order Hints
- **Pre-order**: "Copy/clone the tree", "Serialize"
- **In-order**: "Sorted order", "BST operations"
- **Post-order**: "Delete tree", "Evaluate expression"
- **Level-order**: "Level by level", "Shortest path in tree"

---

## How to Think About These Problems

### The Recursive Tree Mental Model

```
Every tree problem can be thought of as:
1. What do I do at this node?
2. What do I need from left subtree?
3. What do I need from right subtree?
4. How do I combine them?

Base case: null node (return appropriate default)
```

### The Three Questions
```
For any tree node, ask:
1. BASE: What if node is null?
2. COMBINE: How do left + right + current give my answer?
3. RETURN: What does this subtree tell its parent?
```

### Traversal Mental Models

```
Pre-order:  Node → Left → Right  (Process node BEFORE children)
In-order:   Left → Node → Right  (Process node BETWEEN children)
Post-order: Left → Right → Node  (Process node AFTER children)
Level-order: Level 0 → Level 1 → Level 2 → ...

     1
    / \
   2   3
  / \
 4   5

Pre-order:  1, 2, 4, 5, 3
In-order:   4, 2, 5, 1, 3
Post-order: 4, 5, 2, 3, 1
Level-order: 1, 2, 3, 4, 5
```

### BST Mental Model
```
BST Property: For every node,
  - ALL nodes in left subtree < node
  - ALL nodes in right subtree > node

In-order traversal of BST = sorted array

    5
   / \
  3   7
 / \ / \
1  4 6  8

In-order: 1, 3, 4, 5, 6, 7, 8 (sorted!)
```

---

## Solution Templates

### Basic Recursion Pattern
```cpp
ReturnType solve(TreeNode* node) {
    // Base case
    if (node == nullptr) {
        return BASE_VALUE;
    }

    // Recursive calls
    ReturnType leftResult = solve(node->left);
    ReturnType rightResult = solve(node->right);

    // Combine and return
    return combine(node->val, leftResult, rightResult);
}
```

### Max Depth (Classic Example)
```cpp
int maxDepth(TreeNode* root) {
    if (root == nullptr) return 0;

    int leftDepth = maxDepth(root->left);
    int rightDepth = maxDepth(root->right);

    return 1 + std::max(leftDepth, rightDepth);
}
```

### Validate BST (Range Propagation)
```cpp
bool isValidBST(TreeNode* root, long minVal = LONG_MIN, long maxVal = LONG_MAX) {
    if (root == nullptr) return true;

    if (root->val <= minVal || root->val >= maxVal) {
        return false;
    }

    return isValidBST(root->left, minVal, root->val) &&
           isValidBST(root->right, root->val, maxVal);
}
```

### Level Order Traversal (BFS)
```cpp
std::vector<std::vector<int>> levelOrder(TreeNode* root) {
    std::vector<std::vector<int>> result;
    if (root == nullptr) return result;

    std::queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        int levelSize = q.size();
        std::vector<int> currentLevel;

        for (int i = 0; i < levelSize; i++) {
            TreeNode* node = q.front(); q.pop();
            currentLevel.push_back(node->val);

            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }

        result.push_back(currentLevel);
    }

    return result;
}
```

### Lowest Common Ancestor (BST)
```cpp
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    // Use BST property: left < root < right
    if (p->val < root->val && q->val < root->val) {
        return lowestCommonAncestor(root->left, p, q);
    }
    if (p->val > root->val && q->val > root->val) {
        return lowestCommonAncestor(root->right, p, q);
    }
    // Split point: one left, one right (or one equals root)
    return root;
}
```

### Kth Smallest in BST (In-order with counter)
```cpp
int kthSmallest(TreeNode* root, int& k) {
    if (root == nullptr) return -1;

    // Try left subtree first (smaller values)
    int left = kthSmallest(root->left, k);
    if (k == 0) return left;

    // Process current node
    k--;
    if (k == 0) return root->val;

    // Try right subtree
    return kthSmallest(root->right, k);
}
```

### Serialize/Deserialize (Pre-order with null markers)
```cpp
// Serialize
std::string serialize(TreeNode* root) {
    if (root == nullptr) return "#";
    return std::to_string(root->val) + "," +
           serialize(root->left) + "," +
           serialize(root->right);
}

// Deserialize
TreeNode* deserialize(std::istringstream& ss) {
    std::string token;
    if (!std::getline(ss, token, ',')) return nullptr;
    if (token == "#") return nullptr;

    TreeNode* node = new TreeNode(std::stoi(token));
    node->left = deserialize(ss);
    node->right = deserialize(ss);
    return node;
}
```

### Invert Binary Tree
```cpp
TreeNode* invertTree(TreeNode* root) {
    if (root == nullptr) return nullptr;

    TreeNode* left = invertTree(root->left);
    TreeNode* right = invertTree(root->right);

    root->left = right;
    root->right = left;

    return root;
}
```

---

## Common Mistakes

1. **Forgetting null checks**
   ```cpp
   // Wrong: crashes on null
   if (root->val == target)

   // Right: check null first
   if (root == nullptr) return ...;
   if (root->val == target)
   ```

2. **BST: Checking only immediate children**
   ```cpp
   // Wrong: only checks immediate children
   if (root->left->val < root->val)

   // Right: check ALL descendants via range
   isValidBST(root, minRange, maxRange)
   ```

3. **Level order: Not capturing level size**
   ```cpp
   // Wrong: mixes levels
   while (!q.empty()) { process(q.front()); }

   // Right: process level by level
   int size = q.size();
   for (int i = 0; i < size; i++) { ... }
   ```

4. **Integer overflow in BST validation**
   ```cpp
   // Wrong: INT_MIN and INT_MAX can match node values
   isValidBST(root, INT_MIN, INT_MAX);

   // Right: use long
   isValidBST(root, LONG_MIN, LONG_MAX);
   ```

---

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| Tree traversal | O(n) | O(h) where h = height |
| BST search | O(h) | O(h) |
| Balanced tree h | O(log n) | - |
| Skewed tree h | O(n) | - |

---

## Iterative vs Recursive

### When to Use Iterative
- Very deep trees (avoid stack overflow)
- Need fine-grained control over traversal
- Morris traversal for O(1) space

### Iterative Pre-order
```cpp
void preorder(TreeNode* root) {
    std::stack<TreeNode*> st;
    st.push(root);

    while (!st.empty()) {
        TreeNode* node = st.top(); st.pop();
        if (node == nullptr) continue;

        // Process node
        visit(node);

        // Push right first (so left is processed first)
        st.push(node->right);
        st.push(node->left);
    }
}
```

### Iterative In-order
```cpp
void inorder(TreeNode* root) {
    std::stack<TreeNode*> st;
    TreeNode* current = root;

    while (current != nullptr || !st.empty()) {
        // Go all the way left
        while (current != nullptr) {
            st.push(current);
            current = current->left;
        }

        // Process node
        current = st.top(); st.pop();
        visit(current);

        // Move to right subtree
        current = current->right;
    }
}
```

---

## Interview Tips

1. **Draw the tree**: Visualize before coding
2. **Trace your recursion**: Walk through with a simple example
3. **Identify what each call returns**: Clear return type thinking
4. **BST = sorted in-order**: Leverage this for many problems
5. **Consider iterative**: Mention you know it exists, even if using recursive

---

## Problems in This Category

| # | Problem | Key Technique |
|---|---------|---------------|
| 20 | Invert Binary Tree | Recursive swap |
| 21 | Max Depth | Recursive height |
| 22 | Validate BST | Range propagation |
| 23 | LCA in BST | Use BST property |
| 24 | Level Order | BFS with queue |
| 25 | Serialize/Deserialize | Pre-order with markers |
| 26 | Kth Smallest BST | In-order with counter |
