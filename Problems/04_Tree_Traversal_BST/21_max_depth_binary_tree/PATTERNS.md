# Patterns to Recognize - Maximum Depth of Binary Tree

## Pattern Category
**Tree Height via Recursion or BFS**

## Recognition Triggers

1. **"Maximum depth" or "height"** - Recursive depth calculation
2. **"Binary tree"** - Tree traversal
3. **"Root to leaf"** - Path length

## Recursive Solution (Elegant)

```cpp
int maxDepth(TreeNode* root) {
    if (!root) return 0;
    return 1 + max(maxDepth(root->left), maxDepth(root->right));
}
```

That's it. Three lines.

## BFS Solution (Level Order)

```cpp
int maxDepth(TreeNode* root) {
    if (!root) return 0;
    queue<TreeNode*> q;
    q.push(root);
    int depth = 0;

    while (!q.empty()) {
        depth++;
        int levelSize = q.size();
        for (int i = 0; i < levelSize; i++) {
            TreeNode* node = q.front(); q.pop();
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }
    }
    return depth;
}
```

## Time & Space Complexity

| Method | Time | Space |
|--------|------|-------|
| Recursive | O(n) | O(h) call stack |
| BFS | O(n) | O(w) max width |

For balanced tree: h = log(n), w = n/2
For skewed tree: h = n, w = 1

## Mental Model

```
Depth = 1 + max(left subtree depth, right subtree depth)
Base case: null node has depth 0
```

## Common Mistakes

1. **Off-by-one**: Depth of single node is 1, not 0
2. **Null handling**: Return 0 for null, not -1
3. **Confusing depth vs height**: Often used interchangeably

## Interview Discussion Points

1. **Recursive vs Iterative?**
   - Interviewers often ask for BOTH implementations
   - Recursive is elegant (3 lines)
   - Iterative (BFS) shows you understand level-order traversal

2. **Space complexity tradeoff?**
   - Recursive: O(h) stack space - worst O(n) for skewed tree
   - BFS: O(w) queue space - worst O(n/2) for balanced tree
   - Choose based on tree shape if known

3. **DFS iterative alternative?**
   - Use explicit stack with (node, depth) pairs
   - More complex than BFS for this problem

4. **Why not post-order?**
   - Actually IS post-order: process children first, then current
   - Visit left, visit right, return 1 + max

## C++11 Specific Notes

```cpp
// Tree Node Definition (typically given)
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// nullptr (C++11) instead of NULL
if (!root) return 0;  // or: if (root == nullptr)

// std::max for comparison
#include <algorithm>
return 1 + std::max(maxDepth(root->left), maxDepth(root->right));

// BFS with queue
#include <queue>
std::queue<TreeNode*> q;
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Null Check** | `nullptr` | C++11 type-safe null |
| **Max Function** | `std::max` | Optimized comparison |
| **BFS Queue** | `std::queue<TreeNode*>` | FIFO for level-order |
| **Level Size** | `q.size()` before loop | Snapshot of level width |

## Related Problems

- Minimum Depth of Binary Tree
- Balanced Binary Tree
- Diameter of Binary Tree
