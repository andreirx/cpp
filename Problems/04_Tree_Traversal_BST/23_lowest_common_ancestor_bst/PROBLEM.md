# Lowest Common Ancestor of BST

**Difficulty:** Medium
**Category:** Tree, BST

## Problem Statement
Given a BST and two nodes p and q, find their lowest common ancestor.

## Key Insight
Use BST property:
- If both p and q < current: LCA is in left subtree
- If both p and q > current: LCA is in right subtree
- Otherwise: current node is LCA (split point)

```cpp
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    while (root) {
        if (p->val < root->val && q->val < root->val) {
            root = root->left;
        } else if (p->val > root->val && q->val > root->val) {
            root = root->right;
        } else {
            return root;  // Split point = LCA
        }
    }
    return nullptr;
}
```
