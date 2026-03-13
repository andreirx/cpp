# Patterns to Recognize - Kth Smallest Element in BST

## Pattern Category
**BST Inorder = Sorted Order**

## Recognition Triggers

1. **"Kth smallest"** - Need sorted access
2. **"BST"** - Inorder traversal is sorted!
3. **"Element"** - Return value, not node

## Key Insight

Inorder traversal of BST visits nodes in ascending order.
Just count k nodes during inorder.

## Iterative Solution (Preferred)

```cpp
int kthSmallest(TreeNode* root, int k) {
    stack<TreeNode*> s;
    TreeNode* curr = root;

    while (curr || !s.empty()) {
        // Go to leftmost
        while (curr) {
            s.push(curr);
            curr = curr->left;
        }

        // Process
        curr = s.top(); s.pop();
        if (--k == 0) return curr->val;  // Found kth!

        // Go right
        curr = curr->right;
    }
    return -1;
}
```

## Recursive Solution

```cpp
int count = 0;
int result;

int kthSmallest(TreeNode* root, int k) {
    inorder(root, k);
    return result;
}

void inorder(TreeNode* node, int k) {
    if (!node) return;
    inorder(node->left, k);
    if (++count == k) { result = node->val; return; }
    inorder(node->right, k);
}
```

## Time & Space Complexity

- Time: O(H + k) where H = height (go down, then k nodes)
- Space: O(H) for stack

## Follow-up: Frequent Calls

If kthSmallest called frequently, augment tree with subtree sizes:

```cpp
struct TreeNode {
    int val;
    int leftCount;  // Number of nodes in left subtree
    TreeNode *left, *right;
};
```

Then finding kth is O(H) always, no need to traverse k nodes.

## Common Mistakes

1. **Off-by-one in counting**: k=1 means first element
2. **Using recursion without early termination**: Continue after finding
3. **Forgetting BST property**: Random tree would need sorting

## Interview Discussion Points

1. **BST inorder = sorted order**
   - Key insight: inorder traversal visits nodes in ascending order
   - No need to collect all nodes, just count k
   - O(H + k) instead of O(n)

2. **Iterative vs recursive?**
   - Interviewers ask for BOTH implementations
   - Iterative with stack is preferred (O(1) extra space vs stack depth)
   - Recursive is cleaner to write

3. **Follow-up: augmented tree?**
   - If called frequently, store leftCount in each node
   - Kth smallest becomes O(H) always
   - Shows advanced data structure knowledge

4. **Kth largest?**
   - Reverse inorder: right, node, left
   - Or: kth largest = (n-k+1)th smallest

## C++11 Specific Notes

```cpp
#include <stack>

// Iterative inorder with early termination
int kthSmallest(TreeNode* root, int k) {
    std::stack<TreeNode*> s;
    TreeNode* curr = root;

    while (curr != nullptr || !s.empty()) {
        while (curr != nullptr) {
            s.push(curr);
            curr = curr->left;
        }
        curr = s.top(); s.pop();
        if (--k == 0) return curr->val;  // Found!
        curr = curr->right;
    }
    return -1;  // Not found
}
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Stack** | `std::stack<TreeNode*>` | Iterative inorder |
| **Null Check** | `nullptr` | C++11 type-safe |
| **Early Exit** | Return when k==0 | O(H+k) optimization |

## Related Problems

- Kth Largest Element in BST (n-k+1 smallest, or reverse inorder)
- Binary Search Tree Iterator
- Second Minimum Node in Binary Tree
