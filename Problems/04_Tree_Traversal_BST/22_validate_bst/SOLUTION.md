# Validate Binary Search Tree - Solution

## The Core Insight

A valid BST requires **every** node to satisfy:
- All nodes in left subtree < current node
- All nodes in right subtree > current node

Checking only immediate children is **not sufficient**.

## Common Mistake

```cpp
// WRONG - only checks immediate children
bool isValidBST(TreeNode* node) {
    if (!node) return true;
    if (node->left && node->left->val >= node->val) return false;
    if (node->right && node->right->val <= node->val) return false;
    return isValidBST(node->left) && isValidBST(node->right);
}
```

This fails for:
```
    5
   / \
  1   6
     / \
    3   7    // 3 < 5, but it's in right subtree!
```

## Approach 1: Range Validation

### Why It Works

Pass valid range (min, max) to each node. Node must be within range, and children inherit tightened ranges.

### Algorithm Steps

```
isValid(node, minVal, maxVal):
  If node is null: return true
  If node.val <= minVal OR node.val >= maxVal: return false

  // Left subtree: max becomes current node's value
  // Right subtree: min becomes current node's value
  Return isValid(node.left, minVal, node.val) AND
         isValid(node.right, node.val, maxVal)

Initial call: isValid(root, -∞, +∞)
```

### Walkthrough Example

```
Tree:
    5
   / \
  1   4
     / \
    3   6

isValid(5, -∞, +∞): 5 in range ✓
  isValid(1, -∞, 5): 1 in range ✓
    isValid(null): true
    isValid(null): true
    return true
  isValid(4, 5, +∞): 4 NOT in (5, +∞) ✗
  return false

Invalid because 4 < 5 but in right subtree.
```

## Approach 2: In-Order Traversal

### Why It Works

In-order traversal of BST produces **sorted sequence**. Check that each value is greater than the previous.

### Algorithm Steps

```
prev = -∞  // or null

inOrderCheck(node):
  If node is null: return true

  If not inOrderCheck(node.left): return false

  If node.val <= prev: return false
  prev = node.val

  Return inOrderCheck(node.right)
```

### Walkthrough Example

```
Valid BST:
    5
   / \
  3   7
 / \
1   4

In-order: 1, 3, 4, 5, 7
Check: 1 < 3 < 4 < 5 < 7 ✓

Invalid BST:
    5
   / \
  3   7
 / \
1   6  (6 > 5 but in left subtree)

In-order: 1, 3, 6, 5, 7
Check: 1 < 3 < 6... then 5 < 6 ✗
```

## Approach 3: Iterative In-Order

```cpp
bool isValidBST(TreeNode* root) {
    stack<TreeNode*> s;
    TreeNode* prev = nullptr;
    TreeNode* curr = root;

    while (curr || !s.empty()) {
        while (curr) {
            s.push(curr);
            curr = curr->left;
        }

        curr = s.top(); s.pop();

        if (prev && curr->val <= prev->val) return false;
        prev = curr;

        curr = curr->right;
    }

    return true;
}
```

## Complexity Analysis

**All approaches:**
- Time: O(n) - visit each node once
- Space: O(h) for recursion stack
  - Best: O(log n) for balanced
  - Worst: O(n) for skewed

## Edge Cases

1. **Null root**: Valid (empty tree is BST)
2. **Single node**: Valid
3. **All same values**: Invalid (BST requires strict inequality)
4. **INT_MIN/INT_MAX values**: Use `long long` or `nullptr` for bounds

## Handling Integer Limits

If tree can contain INT_MIN or INT_MAX:

```cpp
// Use long long
bool isValid(TreeNode* node, long long minVal, long long maxVal) {
    // LONG_MIN and LONG_MAX as initial bounds
}

// Or use pointers (null means no bound)
bool isValid(TreeNode* node, TreeNode* minNode, TreeNode* maxNode) {
    if (!node) return true;
    if (minNode && node->val <= minNode->val) return false;
    if (maxNode && node->val >= maxNode->val) return false;
    return isValid(node->left, minNode, node)
        && isValid(node->right, node, maxNode);
}
```

## Which Approach to Use?

| Approach | Pros | Cons |
|----------|------|------|
| Range validation | Clear logic, handles bounds | Need to manage min/max |
| In-order + prev | Simple comparison | Global state (prev variable) |
| Iterative in-order | No recursion | More complex code |

Range validation is most commonly taught and easily extended.
