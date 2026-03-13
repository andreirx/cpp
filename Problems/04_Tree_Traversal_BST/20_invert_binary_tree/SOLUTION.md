# Invert Binary Tree - Solution

## The Core Insight

Inverting a tree means swapping left and right children at **every** node. The structure becomes a mirror image.

## Approach 1: Recursive (DFS)

### Why It Works

Invert the current node's children, then recursively invert the subtrees. Order doesn't matter - we can invert subtrees first then swap, or swap first then invert.

### Algorithm Steps

```
invertTree(node):
  If node is null: return null

  // Swap children
  temp = node.left
  node.left = node.right
  node.right = temp

  // Recursively invert subtrees
  invertTree(node.left)
  invertTree(node.right)

  Return node
```

### Alternative Order (Equally Valid)

```
invertTree(node):
  If node is null: return null

  // Invert subtrees first
  left = invertTree(node.left)
  right = invertTree(node.right)

  // Then swap
  node.left = right
  node.right = left

  Return node
```

### Walkthrough Example

```
Original:
      4
     / \
    2   7
   / \ / \
  1  3 6  9

Step 1: Swap 4's children
      4
     / \
    7   2
   / \ / \
  6  9 1  3

Step 2: Recursively invert subtree at 7
      4
     / \
    7   2
   / \ / \
  9  6 1  3

Step 3: Recursively invert subtree at 2
      4
     / \
    7   2
   / \ / \
  9  6 3  1

Final inverted tree.
```

## Approach 2: Iterative (BFS)

### Why Use BFS?

Avoids recursion stack. Process nodes level by level, swapping children.

### Algorithm Steps

```
1. If root is null: return null
2. queue.push(root)
3. While queue not empty:
   a. node = queue.pop()
   b. Swap node.left and node.right
   c. If node.left: queue.push(node.left)
   d. If node.right: queue.push(node.right)
4. Return root
```

## Approach 3: Iterative (DFS with Stack)

```cpp
stack<TreeNode*> s;
s.push(root);

while (!s.empty()) {
    TreeNode* node = s.top(); s.pop();
    if (!node) continue;

    swap(node->left, node->right);
    s.push(node->left);
    s.push(node->right);
}

return root;
```

## Complexity Analysis

**All approaches:**
- Time: O(n) - visit each node once
- Space: O(h) for recursion/stack, O(w) for BFS queue
  - Worst case: O(n) for skewed tree or wide tree

## Edge Cases

1. **Null root**: Return null
2. **Single node**: No children to swap, return as-is
3. **Perfect tree**: Becomes mirror image
4. **Skewed tree**: Left-skewed becomes right-skewed

## Why This Problem is Famous

This simple problem became famous when it was revealed that the creator of Homebrew (Max Howell) was rejected by Google for not being able to solve it. It's a reminder that:
- Interview problems don't measure real-world ability
- Even simple tree operations need practice

## C++ Implementation (Recursive)

```cpp
TreeNode* invertTree(TreeNode* root) {
    if (!root) return nullptr;

    swap(root->left, root->right);  // C++ STL swap
    invertTree(root->left);
    invertTree(root->right);

    return root;
}
```

## Property Preservation

After inverting:
- Tree structure is mirrored
- Node values unchanged
- If original was BST, inverted is **reverse BST** (right < root < left)
- Height unchanged
- Node count unchanged
