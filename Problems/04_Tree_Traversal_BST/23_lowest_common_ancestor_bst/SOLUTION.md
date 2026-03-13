# Lowest Common Ancestor of a BST - Solution

## The Core Insight

In a BST, the LCA is the **split point** where p and q diverge to different subtrees. If both are smaller, go left. If both are larger, go right. Otherwise, current node is LCA.

## Why BST Property Matters

In a general binary tree, we must explore both subtrees to find p and q. In a BST, we can use value comparisons to **navigate directly** to the LCA.

## Approach: Value-Based Navigation

### Why It Works

```
If p.val < node.val AND q.val < node.val:
  Both are in left subtree → LCA is in left subtree

If p.val > node.val AND q.val > node.val:
  Both are in right subtree → LCA is in right subtree

Otherwise:
  One is left, one is right (or one equals node)
  → Current node is LCA
```

### Algorithm Steps (Recursive)

```
LCA(node, p, q):
  If p.val < node.val AND q.val < node.val:
    Return LCA(node.left, p, q)
  If p.val > node.val AND q.val > node.val:
    Return LCA(node.right, p, q)
  Return node  // Split point or exact match
```

### Algorithm Steps (Iterative)

```
while node:
  If p.val < node.val AND q.val < node.val:
    node = node.left
  Else if p.val > node.val AND q.val > node.val:
    node = node.right
  Else:
    Return node
```

### Walkthrough Example

```
BST:
        6
       / \
      2   8
     / \ / \
    0  4 7  9
      / \
     3   5

LCA(6, 2, 8):
  2 < 6 but 8 > 6 → split point → return 6

LCA(6, 2, 4):
  Both 2 and 4 < 6 → go left
  LCA(2, 2, 4):
    2 == node → return 2

LCA(6, 3, 5):
  Both < 6 → go left
  LCA(2, 3, 5):
    Both > 2 → go right
    LCA(4, 3, 5):
      3 < 4 but 5 > 4 → return 4
```

## Complexity Analysis

**Time: O(h)** where h = height of tree
- Best: O(log n) for balanced BST
- Worst: O(n) for skewed tree

**Space:**
- Recursive: O(h) for call stack
- Iterative: O(1)

## Comparison: BST LCA vs General Binary Tree LCA

| Aspect | BST LCA | General BT LCA |
|--------|---------|----------------|
| Time | O(h) | O(n) |
| Uses values | Yes | No |
| Direction known | Yes | Must explore both |
| Code complexity | Simpler | More complex |

## Edge Cases

1. **One node is ancestor of other**: LCA is the ancestor
   - LCA(2, 4) where 4 is descendant of 2 → return 2

2. **Same node**: LCA(5, 5) → return 5

3. **Root is LCA**: When p and q are in different subtrees of root

## C++ Implementation

```cpp
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    while (root) {
        if (p->val < root->val && q->val < root->val) {
            root = root->left;
        } else if (p->val > root->val && q->val > root->val) {
            root = root->right;
        } else {
            return root;
        }
    }
    return nullptr;  // Should not reach here if p, q exist
}
```

## Why "Split Point" is LCA

Consider any ancestor A of both p and q:
- A is above the split point → p and q are in same subtree relative to A
- A is below split point → impossible (A can only be ancestor of one)
- A is exactly at split point → LCA

The split point is the **lowest** node where p and q diverge.

## Visual Intuition

```
        LCA (split point)
       /    \
      ↙      ↘
    path     path
    to p     to q
```

At LCA, one path goes left, one goes right (or one of p,q IS the LCA).
