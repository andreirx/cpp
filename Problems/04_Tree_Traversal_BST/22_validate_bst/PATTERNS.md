# Patterns to Recognize - Validate Binary Search Tree

## Pattern Category
**BST Property Validation via Range or Inorder**

## Recognition Triggers

1. **"Valid BST"** - Check BST property at each node
2. **"Left < root < right"** - But must be ALL left descendants
3. **"Binary search tree"** - Sorted inorder traversal

## Two Approaches

### 1. Range Checking (Top-Down)

```cpp
bool isValidBST(TreeNode* root, long minVal = LONG_MIN, long maxVal = LONG_MAX) {
    if (!root) return true;
    if (root->val <= minVal || root->val >= maxVal) return false;
    return isValidBST(root->left, minVal, root->val) &&
           isValidBST(root->right, root->val, maxVal);
}
```

### 2. Inorder Traversal (Should be sorted)

```cpp
bool isValidBST(TreeNode* root) {
    TreeNode* prev = nullptr;
    return inorder(root, prev);
}

bool inorder(TreeNode* node, TreeNode*& prev) {
    if (!node) return true;
    if (!inorder(node->left, prev)) return false;
    if (prev && node->val <= prev->val) return false;
    prev = node;
    return inorder(node->right, prev);
}
```

## Key Insight: Not Just Immediate Children

```
       5
      / \
     1   6
        / \
       3   7    ← 3 is less than 5, INVALID!
```

Node 3 violates: it's in right subtree of 5, but 3 < 5.

## Why Use `long` for Bounds?

Node values can be INT_MIN or INT_MAX. Using `long` avoids edge cases.

Alternative: Use `TreeNode*` for prev, check `prev != nullptr`.

## Time & Space Complexity

| Method | Time | Space |
|--------|------|-------|
| Range | O(n) | O(h) |
| Inorder | O(n) | O(h) |

## Common Mistakes

1. **Only checking immediate children**: Must check entire subtree
2. **Using `int` bounds**: Fails on INT_MIN/INT_MAX nodes
3. **`<=` vs `<`**: BST has strictly less/greater (no duplicates)

## Interview Discussion Points

1. **Recursive AND iterative often required**
   - Recursive range check is cleanest
   - Iterative uses explicit stack with bounds
   - Morris traversal for O(1) space (advanced)

2. **Why `long` instead of `int`?**
   - Node values can be INT_MIN or INT_MAX
   - Using int bounds fails edge cases
   - Alternative: use TreeNode* for prev comparison

3. **Inorder vs Range approach?**
   - Both O(n) time, O(h) space
   - Inorder is more intuitive (BST = sorted inorder)
   - Range is more general (can validate augmented BSTs)

4. **Follow-up: Find the invalid nodes?**
   - Track where violation occurs
   - Leads to "Recover BST" problem

## C++11 Specific Notes

```cpp
// Use long for bounds (handles INT_MIN/MAX)
#include <climits>  // LONG_MIN, LONG_MAX

bool isValidBST(TreeNode* root, long minVal = LONG_MIN, long maxVal = LONG_MAX);

// Alternative: use pointer-based prev tracking
TreeNode* prev = nullptr;

// Pass prev by reference for inorder approach
bool inorder(TreeNode* node, TreeNode*& prev);

// nullptr (C++11) instead of NULL
if (!root) return true;
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Bounds** | `long` with `LONG_MIN/MAX` | Avoid int overflow |
| **Null Check** | `nullptr` | C++11 type-safe null |
| **Reference Param** | `TreeNode*&` | Modify prev across calls |
| **Iterative Stack** | `std::stack<pair<TreeNode*, pair<long, long>>>` | Explicit bounds tracking |

## Related Problems

- Recover Binary Search Tree
- Kth Smallest Element in BST
- Convert Sorted Array to BST
