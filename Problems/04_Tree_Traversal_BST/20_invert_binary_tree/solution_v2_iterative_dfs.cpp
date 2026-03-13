/**
 * Invert Binary Tree - Iterative DFS (Stack)
 *
 * Time Complexity: O(n)
 * Space Complexity: O(h) where h = height
 *
 * Both approaches are commonly required.
 */

#include <stack>
#include <algorithm>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        if (!root) return nullptr;

        std::stack<TreeNode*> s;
        s.push(root);

        while (!s.empty()) {
            TreeNode* node = s.top();
            s.pop();

            // Swap children
            std::swap(node->left, node->right);

            // Push children for processing
            if (node->left) s.push(node->left);
            if (node->right) s.push(node->right);
        }

        return root;
    }
};

/*
 * Converting Recursive to Iterative:
 *
 * Recursive:
 *   Base case (null) → Skip in loop
 *   Process (swap) → Do swap in loop body
 *   Recurse on children → Push to stack
 *
 * The stack simulates the call stack.
 * Order of push doesn't matter here since swap is symmetric.
 */
