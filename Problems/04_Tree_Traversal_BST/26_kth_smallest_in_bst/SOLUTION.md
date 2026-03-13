# Kth Smallest Element in BST - Solution

## The Core Insight

In-order traversal of BST visits nodes in **sorted order**. The kth node visited is the kth smallest.

## Approach 1: In-Order Traversal (Recursive)

### Why It Works

In-order: left → root → right
For BST: smallest → ... → largest

### Algorithm Steps

```
count = 0
result = -1

inorder(node, k):
  If node is null: return
  If result != -1: return  // Already found

  inorder(node.left, k)

  count++
  If count == k:
    result = node.val
    Return

  inorder(node.right, k)
```

### Walkthrough Example

```
BST:
      5
     / \
    3   6
   / \
  2   4
 /
1

k = 3

In-order visits: 1, 2, 3, 4, 5, 6
                 ↑  ↑  ↑
                 1  2  3rd smallest = 3
```

## Approach 2: Iterative In-Order

### Why Iterative?

- Avoids recursion stack
- Can exit immediately when found (cleaner early termination)

### Algorithm Steps

```cpp
stack<TreeNode*> s;
TreeNode* curr = root;

while (curr || !s.empty()) {
    // Go to leftmost
    while (curr) {
        s.push(curr);
        curr = curr->left;
    }

    // Process current
    curr = s.top(); s.pop();
    k--;
    if (k == 0) return curr->val;

    // Move to right subtree
    curr = curr->right;
}
```

## Complexity Analysis

**Time: O(H + k)**
- H = height to reach leftmost node
- k = number of nodes to process
- Worst: O(n) if k = n or tree is skewed

**Space:**
- Recursive: O(H) call stack
- Iterative: O(H) explicit stack

## Follow-up: Frequent Calls

If `kthSmallest` is called frequently and tree is modified:

### Approach 1: Augment Tree with Subtree Sizes

```cpp
struct TreeNode {
    int val;
    int leftCount;  // Number of nodes in left subtree
    TreeNode *left, *right;
};

// Find kth smallest in O(H)
TreeNode* find(TreeNode* node, int k) {
    int leftSize = node->left ? node->left->leftCount + 1 : 0;

    if (k == leftSize + 1) return node;
    if (k <= leftSize) return find(node->left, k);
    return find(node->right, k - leftSize - 1);
}
```

- Time: O(H) per query
- Space: O(1) extra per node
- Insert/Delete: O(H) to update counts

### Approach 2: Use Order Statistic Tree

Self-balancing BST (Red-Black or AVL) augmented with subtree sizes. Maintains O(log n) for all operations.

## Edge Cases

1. **k = 1**: Return minimum (leftmost node)
2. **k = n**: Return maximum (rightmost node)
3. **Single node**: k must be 1
4. **k out of range**: Problem guarantees valid k

## C++ Implementation (Iterative)

```cpp
int kthSmallest(TreeNode* root, int k) {
    stack<TreeNode*> s;
    TreeNode* curr = root;

    while (curr || !s.empty()) {
        while (curr) {
            s.push(curr);
            curr = curr->left;
        }

        curr = s.top(); s.pop();
        if (--k == 0) return curr->val;
        curr = curr->right;
    }

    return -1;  // Should not reach
}
```

## Why In-Order Works for BST

```
     5
    / \
   3   7
  / \ / \
 1  4 6  8

In-order visits nodes in this order:
left(3) → 3 → right(3) within left(5)
Then 5
Then left(7) → 7 → right(7) within right(5)

Full order: 1, 3, 4, 5, 6, 7, 8
This is sorted!
```

The BST property guarantees: all left < root < all right. In-order traversal respects this ordering.
