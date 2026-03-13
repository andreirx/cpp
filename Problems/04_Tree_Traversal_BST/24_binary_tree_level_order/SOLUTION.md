# Binary Tree Level Order Traversal - Solution

## The Core Insight

BFS naturally processes nodes level by level. Track where each level ends to group nodes correctly.

## Approach: BFS with Level Tracking

### Why BFS?

BFS explores nodes in order of distance from root. Nodes at the same level are processed consecutively.

### Key Technique: Process by Level Size

```cpp
while (!queue.empty()) {
    int levelSize = queue.size();  // Capture BEFORE adding children

    for (int i = 0; i < levelSize; i++) {
        // Process all nodes at current level
        // Children go to next level
    }
}
```

### Algorithm Steps

```
1. If root is null: return []
2. result = [], queue = [root]
3. While queue not empty:
   a. levelSize = queue.size()
   b. currentLevel = []
   c. For i from 0 to levelSize-1:
      - node = queue.pop_front()
      - currentLevel.append(node.val)
      - If node.left: queue.push(node.left)
      - If node.right: queue.push(node.right)
   d. result.append(currentLevel)
4. Return result
```

### Walkthrough Example

```
Tree:
      3
     / \
    9  20
       / \
      15  7

Initial: queue = [3]

Level 0: levelSize = 1
  Pop 3, add to level: [3]
  Push 9, 20 → queue = [9, 20]
  result = [[3]]

Level 1: levelSize = 2
  Pop 9, add to level: [9]
  Pop 20, add to level: [9, 20]
  Push 15, 7 → queue = [15, 7]
  result = [[3], [9, 20]]

Level 2: levelSize = 2
  Pop 15, add to level: [15]
  Pop 7, add to level: [15, 7]
  No children → queue = []
  result = [[3], [9, 20], [15, 7]]
```

## Alternative: DFS with Level Parameter

```cpp
void dfs(TreeNode* node, int level, vector<vector<int>>& result) {
    if (!node) return;

    // Ensure result has a vector for this level
    if (result.size() == level) {
        result.push_back({});
    }

    result[level].push_back(node->val);
    dfs(node->left, level + 1, result);
    dfs(node->right, level + 1, result);
}
```

This works because DFS visits left-to-right within each level if we process left child first.

## Complexity Analysis

**Time: O(n)** - visit each node once

**Space:**
- BFS: O(w) where w = max width of tree
  - Worst: O(n/2) ≈ O(n) for perfect tree's last level
- DFS: O(h) for recursion stack

## Variants

### Level Order Bottom-Up
```cpp
// Just reverse the result at the end
reverse(result.begin(), result.end());
```

### Zigzag Level Order
```cpp
if (level % 2 == 1) {
    reverse(currentLevel.begin(), currentLevel.end());
}
// Or use deque: push_front for odd levels, push_back for even
```

### Average of Levels
```cpp
double avg = 0;
for (auto val : currentLevel) avg += val;
avg /= currentLevel.size();
```

### Right Side View
```cpp
// Only keep last element of each level
result.push_back(currentLevel.back());
```

## Edge Cases

1. **Null root**: Return []
2. **Single node**: Return [[rootVal]]
3. **Skewed tree**: Each level has one node
4. **Perfect tree**: Each level doubles in size

## C++ Implementation

```cpp
vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> result;
    if (!root) return result;

    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        int size = q.size();
        vector<int> level;

        for (int i = 0; i < size; i++) {
            TreeNode* node = q.front(); q.pop();
            level.push_back(node->val);
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }

        result.push_back(level);
    }

    return result;
}
```

## Why Capture Size Before Loop?

```cpp
int size = q.size();  // MUST capture here
for (int i = 0; i < size; i++) {
    // q.size() changes as we push children
}
```

If we check `q.size()` in the loop condition, it changes as we add children, mixing levels.
