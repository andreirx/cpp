# Maximum Depth of Binary Tree

**Difficulty:** Easy
**Category:** Tree, DFS, BFS

## Problem Statement
Given the root of a binary tree, return its maximum depth (number of nodes along the longest path from root to leaf).

## Solution
```cpp
int maxDepth(TreeNode* root) {
    if (!root) return 0;
    return 1 + max(maxDepth(root->left), maxDepth(root->right));
}
```
Iterative BFS: count levels using queue.
