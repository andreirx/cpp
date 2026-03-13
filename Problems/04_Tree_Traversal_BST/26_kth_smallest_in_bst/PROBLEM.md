# Kth Smallest Element in BST

**Difficulty:** Medium
**Category:** Tree, BST, Inorder

## Problem Statement
Given the root of a BST and an integer k, return the kth smallest element.

## Key Insight
Inorder traversal of BST gives sorted order. Count nodes during traversal.

```cpp
int kthSmallest(TreeNode* root, int k) {
    int count = 0, result = 0;
    inorder(root, k, count, result);
    return result;
}

void inorder(TreeNode* node, int k, int& count, int& result) {
    if (!node) return;
    inorder(node->left, k, count, result);
    if (++count == k) {
        result = node->val;
        return;
    }
    inorder(node->right, k, count, result);
}
```

Iterative with stack also works.
