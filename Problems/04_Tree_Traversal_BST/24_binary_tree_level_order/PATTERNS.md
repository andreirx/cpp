# Patterns to Recognize - Binary Tree Level Order Traversal

## Pattern Category
**BFS with Level Tracking**

## Recognition Triggers

1. **"Level order" or "breadth-first"** - BFS
2. **"Level by level"** - Need to group by levels
3. **"Left to right"** - Standard BFS ordering

## The Template

```cpp
vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> result;
    if (!root) return result;

    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        int levelSize = q.size();  // KEY: capture size before loop
        vector<int> currentLevel;

        for (int i = 0; i < levelSize; i++) {
            TreeNode* node = q.front(); q.pop();
            currentLevel.push_back(node->val);
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }

        result.push_back(currentLevel);
    }
    return result;
}
```

## Key Insight: Capturing Level Size

```cpp
int levelSize = q.size();  // Capture BEFORE processing
```

This is crucial! As we process nodes, we add children to queue.
We need to know where current level ends.

## Variation: Recursive DFS

```cpp
void dfs(TreeNode* node, int level, vector<vector<int>>& result) {
    if (!node) return;
    if (level >= result.size()) result.push_back({});
    result[level].push_back(node->val);
    dfs(node->left, level + 1, result);
    dfs(node->right, level + 1, result);
}
```

## Time & Space Complexity

- Time: O(n) - visit each node once
- Space: O(w) where w = max width of tree

## Related Traversal Variants

| Variant | Change |
|---------|--------|
| Zigzag Level Order | Alternate direction each level |
| Bottom-Up Level Order | Reverse final result |
| Right Side View | Take last element of each level |
| Average of Levels | Compute mean instead of storing |

## Common Mistakes

1. **Not capturing levelSize first**: Queue grows during iteration
2. **Returning empty for null root**: Handle edge case
3. **Using recursion depth as level incorrectly**: DFS approach needs care

## Interview Discussion Points

1. **BFS vs DFS for level order?**
   - BFS is natural fit: processes level by level
   - DFS works but needs level tracking
   - Both O(n), choose BFS for clarity

2. **Why capture levelSize before loop?**
   - Queue grows as we add children
   - Need to know where level ends
   - Classic BFS level-tracking pattern

3. **Common tree question pattern:**
   - Often asks for both recursive and iterative
   - Level order is inherently BFS (iterative)
   - DFS recursive version is alternative

4. **Follow-up: Zigzag order?**
   - Alternate direction each level
   - Use deque, or reverse odd levels

## C++11 Specific Notes

```cpp
#include <queue>
#include <vector>

// BFS queue for tree nodes
std::queue<TreeNode*> q;

// Level tracking pattern
while (!q.empty()) {
    int levelSize = q.size();  // Capture BEFORE inner loop
    std::vector<int> currentLevel;

    for (int i = 0; i < levelSize; i++) {
        TreeNode* node = q.front();
        q.pop();
        currentLevel.push_back(node->val);
        // Add children...
    }
    result.push_back(currentLevel);  // Or std::move for efficiency
}

// Result type
std::vector<std::vector<int>> result;
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **BFS Queue** | `std::queue<TreeNode*>` | FIFO for level-order |
| **Level Storage** | `std::vector<int>` | Dynamic level size |
| **Result** | `std::vector<std::vector<int>>` | 2D result |
| **Size Capture** | `q.size()` | Level boundary |

## Related Problems

- Binary Tree Zigzag Level Order Traversal
- Binary Tree Right Side View
- Average of Levels in Binary Tree
