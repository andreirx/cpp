# Patterns to Recognize - Lowest Common Ancestor of BST

## Pattern Category
**BST Property Exploitation**

## Recognition Triggers

1. **"Lowest common ancestor"** - Find split point
2. **"BST" (not just binary tree)** - Use BST ordering property
3. **"Two nodes"** - Both must be in subtree of LCA

## Key Insight: BST Makes This Easy

In BST:
- If both p and q are smaller than node → LCA is in left subtree
- If both are larger → LCA is in right subtree
- Otherwise → current node IS the LCA (split point)

## Recursive Solution

```cpp
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    if (p->val < root->val && q->val < root->val)
        return lowestCommonAncestor(root->left, p, q);
    if (p->val > root->val && q->val > root->val)
        return lowestCommonAncestor(root->right, p, q);
    return root;  // Split point = LCA
}
```

## Iterative Solution

```cpp
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    while (root) {
        if (p->val < root->val && q->val < root->val)
            root = root->left;
        else if (p->val > root->val && q->val > root->val)
            root = root->right;
        else
            return root;
    }
    return nullptr;
}
```

## Time & Space Complexity

| Method | Time | Space |
|--------|------|-------|
| Recursive | O(h) | O(h) |
| Iterative | O(h) | O(1) |

## Why This Works

```
       6
      / \
     2   8
    / \ / \
   0  4 7  9

LCA(2, 8) = 6  (split point)
LCA(2, 4) = 2  (one is ancestor of other)
LCA(0, 4) = 2  (both in left subtree of 6, split at 2)
```

## BST vs General Binary Tree

For general binary tree (not BST):
- Can't use ordering property
- Must check if p/q in subtrees
- O(n) time instead of O(h)

## Common Mistakes

1. **Applying BST solution to regular tree**: Wrong approach
2. **Forgetting node can be ancestor of itself**: LCA(2, 4) = 2
3. **Incorrect comparisons**: Use `<` and `>`, not `<=` and `>=`

## Interview Discussion Points

1. **Why is BST version easier?**
   - BST ordering property: left < root < right
   - Can compare values to decide direction
   - O(h) instead of O(n) for general tree

2. **What about general binary tree?**
   - Must traverse both subtrees
   - Return node if p or q found
   - LCA is where both subtrees return non-null

3. **Iterative vs recursive?**
   - Both O(h) time
   - Iterative is O(1) space (preferred)
   - Recursive is cleaner to write

4. **What if p or q not in tree?**
   - Problem usually guarantees they exist
   - If not, need to verify after finding

## C++11 Specific Notes

```cpp
// Clean iterative solution
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    while (root) {
        if (p->val < root->val && q->val < root->val) {
            root = root->left;
        } else if (p->val > root->val && q->val > root->val) {
            root = root->right;
        } else {
            return root;  // Split point found
        }
    }
    return nullptr;
}

// Note: no nullptr check needed at start
// Loop will find LCA or exit (if p/q not in tree)
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Pointers** | Raw `TreeNode*` | No STL needed |
| **Comparison** | `<`, `>` | BST property |
| **Null** | `nullptr` | C++11 type-safe |

**BST insight:** This problem demonstrates how BST properties enable O(h) algorithms instead of O(n).

## Related Problems

- LCA of Binary Tree (harder, no BST property)
- LCA with Parent Pointers
- Distance Between Nodes in BST
