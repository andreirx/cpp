/**
 * Invert Binary Tree - Iterative BFS (Queue)
 *
 * Time Complexity: O(n)
 * Space Complexity: O(w) where w = max width of tree
 */

#include <queue>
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

        std::queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            TreeNode* node = q.front();
            q.pop();

            // Swap children
            std::swap(node->left, node->right);

            // Enqueue children for processing
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }

        return root;
    }
};

/*
 * BFS vs DFS for tree inversion:
 *
 * Both work correctly. Differences:
 *
 * DFS (Stack):
 * - Space O(h) where h = height
 * - For balanced tree: O(log n)
 * - For skewed tree: O(n)
 *
 * BFS (Queue):
 * - Space O(w) where w = max width
 * - For balanced tree: O(n/2) = O(n) at last level
 * - For skewed tree: O(1)
 *
 * For this problem, either works. Mention both in interview.
 */
