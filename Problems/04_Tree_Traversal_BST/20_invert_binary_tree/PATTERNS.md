# Patterns to Recognize - Invert Binary Tree

## Pattern Category
**Tree Transformation** - Modify structure while traversing

## Recognition Triggers

1. **"Invert/Mirror"** - Swap left and right at each node
2. **"Binary tree transformation"** - Visit every node, modify
3. **"Return modified tree"** - In-place modification

## The Recursive Insight

```
To invert a tree:
1. Invert left subtree
2. Invert right subtree
3. Swap left and right pointers

Order doesn't matter! (pre-order, post-order, both work)
```

## Recursive Template

```cpp
TreeNode* invertTree(TreeNode* root) {
    if (!root) return nullptr;

    // Swap children
    std::swap(root->left, root->right);

    // Recursively invert subtrees
    invertTree(root->left);
    invertTree(root->right);

    return root;
}
```

## Iterative Approach

Use stack (DFS) or queue (BFS):
```cpp
stack<TreeNode*> s;
s.push(root);
while (!s.empty()) {
    TreeNode* node = s.top();
    s.pop();
    if (!node) continue;
    swap(node->left, node->right);
    s.push(node->left);
    s.push(node->right);
}
```

## Time & Space

| Method | Time | Space |
|--------|------|-------|
| Recursive | O(n) | O(h) - call stack |
| Iterative DFS | O(n) | O(h) - stack |
| Iterative BFS | O(n) | O(w) - queue |

Where h = height, w = max width

## Common Mistakes

1. **Forgetting null check**: Both recursive and iterative need it
2. **Returning wrong node**: Should return original root
3. **Swapping before recursing**: Actually works fine, but be consistent

## Interview Focus: Recursive to Iterative

Interviewers often ask for both! The conversion pattern:

```
Recursive:
- Base case → if node is null, skip
- Recursive calls → push children to stack
- Process node → swap children

Iterative:
- Initialize stack with root
- Loop while stack not empty
- Pop node, process, push children
```
