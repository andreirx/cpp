# Validate Binary Search Tree

**Difficulty:** Medium
**Frequency:** High
**Category:** Tree, DFS

## Problem Statement
Given the root of a binary tree, determine if it is a valid BST.

## Key Insight
Pass valid range (min, max) down. Each node must be within its valid range.

```cpp
bool isValidBST(TreeNode* root) {
    return validate(root, LONG_MIN, LONG_MAX);
}

bool validate(TreeNode* node, long minVal, long maxVal) {
    if (!node) return true;
    if (node->val <= minVal || node->val >= maxVal) return false;
    return validate(node->left, minVal, node->val)
        && validate(node->right, node->val, maxVal);
}
```

Alternative: Inorder traversal should produce sorted sequence.
