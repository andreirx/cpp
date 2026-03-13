/**
 * Invert Binary Tree - Recursive Solution
 *
 * Time Complexity: O(n) - visit each node once
 * Space Complexity: O(h) - recursion stack, h = height
 */

#include <algorithm>  // for std::swap

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        if (!root) return nullptr;

        // Swap left and right children
        std::swap(root->left, root->right);

        // Recursively invert subtrees
        invertTree(root->left);
        invertTree(root->right);

        return root;
    }
};

/*
 * Walkthrough:
 *      4
 *    /   \
 *   2     7
 *  / \   / \
 * 1   3 6   9
 *
 * invertTree(4):
 *   swap(2, 7) → 4 now has left=7, right=2
 *   invertTree(7):
 *     swap(6, 9) → 7 has left=9, right=6
 *     invertTree(9): leaf, swap(null, null), return
 *     invertTree(6): leaf, return
 *   invertTree(2):
 *     swap(1, 3) → 2 has left=3, right=1
 *     invertTree(3): leaf, return
 *     invertTree(1): leaf, return
 *
 * Result:
 *      4
 *    /   \
 *   7     2
 *  / \   / \
 * 9   6 3   1
 */

// Alternative: Post-order (invert children first)
class SolutionPostOrder {
public:
    TreeNode* invertTree(TreeNode* root) {
        if (!root) return nullptr;

        TreeNode* left = invertTree(root->left);
        TreeNode* right = invertTree(root->right);

        root->left = right;
        root->right = left;

        return root;
    }
};
