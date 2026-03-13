# Maximum Depth of Binary Tree - Solution

## The Core Insight

Depth = 1 + max depth of subtrees. The recursion naturally computes this bottom-up.

## Approach 1: Recursive (DFS)

### Why It Works

```
maxDepth(node) = 1 + max(maxDepth(left), maxDepth(right))
```

Each node contributes 1 to the path length. Take the longer of the two subtrees.

### Algorithm Steps

```
maxDepth(node):
  If node is null: return 0
  leftDepth = maxDepth(node.left)
  rightDepth = maxDepth(node.right)
  Return 1 + max(leftDepth, rightDepth)
```

### Walkthrough Example

```
Tree:
      3
     / \
    9  20
       / \
      15  7

maxDepth(3):
  maxDepth(9):
    maxDepth(null) = 0
    maxDepth(null) = 0
    return 1 + max(0, 0) = 1
  maxDepth(20):
    maxDepth(15) = 1
    maxDepth(7) = 1
    return 1 + max(1, 1) = 2
  return 1 + max(1, 2) = 3
```

## Approach 2: Iterative BFS (Level Order)

### Why BFS?

Count the number of levels. Each level = depth increases by 1.

### Algorithm Steps

```
1. If root is null: return 0
2. queue.push(root), depth = 0
3. While queue not empty:
   a. levelSize = queue.size()
   b. depth++
   c. For i from 0 to levelSize-1:
      - node = queue.pop()
      - If node.left: queue.push(node.left)
      - If node.right: queue.push(node.right)
4. Return depth
```

### Why Process by Level?

We need to know when one level ends and next begins. Processing levelSize nodes at once handles this.

## Approach 3: Iterative DFS with Stack

Track depth along with each node:

```cpp
stack<pair<TreeNode*, int>> s;
s.push({root, 1});
int maxD = 0;

while (!s.empty()) {
    auto [node, depth] = s.top(); s.pop();
    if (!node) continue;

    maxD = max(maxD, depth);
    s.push({node->left, depth + 1});
    s.push({node->right, depth + 1});
}

return maxD;
```

## Complexity Analysis

**All approaches:**
- Time: O(n) - visit each node once
- Space: O(h) where h = height
  - Best: O(log n) for balanced tree
  - Worst: O(n) for skewed tree

## Edge Cases

1. **Null root**: Return 0
2. **Single node**: Return 1
3. **Skewed tree**: Depth = n
4. **Perfect tree of height h**: Depth = h

## Depth vs Height Terminology

- **Depth of node**: Distance from root (root has depth 0 or 1 depending on convention)
- **Height of node**: Distance to deepest leaf
- **Height of tree** = **Max depth** = what this problem asks

Different sources use different conventions. This problem counts root as depth 1.

## One-Liner (C++)

```cpp
int maxDepth(TreeNode* root) {
    return root ? 1 + max(maxDepth(root->left), maxDepth(root->right)) : 0;
}
```

Elegant but harder to debug.

## Related Problems

| Problem | What to compute |
|---------|----------------|
| Max depth | 1 + max(left, right) |
| Min depth | 1 + min(left, right) — but only if both exist |
| Diameter | max(leftDepth + rightDepth) across all nodes |
| Is balanced | abs(leftDepth - rightDepth) ≤ 1 for all nodes |
