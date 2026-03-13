/*
 * ============================================================================
 * LOWEST COMMON ANCESTOR IN BST - Problem 23
 * ============================================================================
 *
 * CORE INSIGHT:
 * The BST property gives us a decision procedure at each node:
 * - If both p and q are smaller than current node → LCA is in left subtree
 * - If both p and q are larger than current node → LCA is in right subtree
 * - Otherwise, current node is the LCA (p and q are on different sides,
 *   or one of them equals current node)
 *
 * This is fundamentally different from general binary tree LCA which
 * requires checking both subtrees for each target node.
 *
 * ============================================================================
 * WHY THE SPLIT POINT IS THE LCA:
 * ============================================================================
 *
 * Consider BST:       6
 *                   /   \
 *                  2     8
 *                 / \   / \
 *                0   4 7   9
 *                   / \
 *                  3   5
 *
 * Finding LCA(2, 8):
 * - At node 6: 2 < 6 < 8 → SPLIT! LCA = 6
 *
 * Finding LCA(2, 4):
 * - At node 6: both 2,4 < 6 → go left
 * - At node 2: 2 <= 2 < 4 → SPLIT! LCA = 2 (2 is ancestor of 4, and equals p)
 *
 * Finding LCA(3, 5):
 * - At node 6: both < 6 → go left
 * - At node 2: both > 2 → go right
 * - At node 4: 3 < 4 < 5 → SPLIT! LCA = 4
 *
 * The split point is where paths to p and q diverge.
 * Before split: both targets in same subtree, keep going
 * At split: targets in different subtrees, this node is their meeting point
 *
 * ============================================================================
 * UNDER THE HOOD - BST Navigation:
 * ============================================================================
 *
 * BST property: left.val < node.val < right.val (for all descendants)
 *
 * This creates an implicit search path:
 * - val < node.val → guaranteed in left subtree
 * - val > node.val → guaranteed in right subtree
 *
 * Pointer traversal:
 * root = root->left;   // Follow left pointer (8 bytes)
 * root = root->right;  // Follow right pointer (8 bytes)
 *
 * Each pointer dereference:
 * 1. Read 8-byte address from current node
 * 2. Fetch TreeNode structure from that address
 * 3. Access val, left, right fields via offset
 *
 * Memory access pattern:
 * - Sequential reads within a node (good cache locality)
 * - Random jumps between nodes (potentially poor cache locality)
 * - Tree depth determines number of cache misses
 *
 * ============================================================================
 * RECURSIVE VS ITERATIVE:
 * ============================================================================
 *
 * RECURSIVE:
 * - Each call creates stack frame (~40-60 bytes)
 * - Natural expression of the algorithm
 * - Tail-recursive (could be optimized to iteration by compiler)
 *
 * ITERATIVE:
 * - O(1) extra space (just one pointer variable)
 * - Explicit control flow
 * - More efficient for deep trees
 *
 * For LCA in BST, iterative is preferred because:
 * 1. No backtracking needed (unlike general binary tree LCA)
 * 2. Simple single path from root to LCA
 * 3. Constant space vs O(h) for recursive
 *
 * ============================================================================
 * COMPLEXITY ANALYSIS:
 * ============================================================================
 *
 * Time: O(h) where h = height of tree
 * - Single path from root to LCA
 * - At each step, we go either left or right (never both)
 * - Balanced BST: O(log n)
 * - Skewed BST: O(n)
 *
 * Space:
 * - Recursive: O(h) stack frames
 * - Iterative: O(1)
 *
 * COMPARISON WITH GENERAL BINARY TREE LCA:
 * - General tree: O(n) time (must check all nodes)
 * - BST: O(h) time (directed search using BST property)
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <queue>
#include <sstream>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

/*
 * Find a node by value in BST
 *
 * BST SEARCH PATTERN:
 * - Compare target with current node
 * - Go left if target < current
 * - Go right if target > current
 * - Stop when found or hit null
 *
 * Time: O(h) - single path from root to target
 * This is why BST is efficient for search operations
 */
TreeNode* findNode(TreeNode* root, int val) {
    while (root && root->val != val) {
        /*
         * Ternary operator for concise navigation:
         * If val < root->val, go left; otherwise go right
         *
         * Pointer update: root now points to child node
         * Original parent address is lost (not needed for search)
         */
        root = val < root->val ? root->left : root->right;
    }
    return root;  // Either the found node or nullptr
}

/*
 * RECURSIVE LCA SOLUTION
 *
 * HOW THE RECURSION WORKS:
 *
 * At each node, we make a three-way decision:
 * 1. Both p,q < current → recurse left (LCA in left subtree)
 * 2. Both p,q > current → recurse right (LCA in right subtree)
 * 3. Otherwise → current is LCA (split point)
 *
 * TAIL RECURSION:
 * Each recursive call is in tail position (return lcaRecursive(...))
 * Compiler can optimize to:
 * - Reuse current stack frame
 * - Update parameters in place
 * - Jump to function start
 *
 * This effectively becomes iteration under optimization.
 *
 * WHY WE DON'T NEED TO CHECK IF P,Q EXIST:
 * Problem assumes p and q exist in tree and p != q
 * In production, you'd verify both nodes exist first
 */
TreeNode* lcaRecursive(TreeNode* root, TreeNode* p, TreeNode* q, int depth = 0) {
    std::string indent(depth * 2, ' ');
    std::cout << indent << "At node " << root->val << "\n";

    /*
     * Case 1: Both targets in left subtree
     *
     * If p->val < root->val AND q->val < root->val:
     * - Both targets are smaller than current node
     * - BST property: both must be in left subtree
     * - LCA must also be in left subtree
     */
    if (p->val < root->val && q->val < root->val) {
        std::cout << indent << "  Both " << p->val << " and " << q->val << " < " << root->val << " -> go LEFT\n";
        return lcaRecursive(root->left, p, q, depth + 1);  // Tail recursive call
    }

    /*
     * Case 2: Both targets in right subtree
     *
     * If p->val > root->val AND q->val > root->val:
     * - Both targets are larger than current node
     * - BST property: both must be in right subtree
     * - LCA must also be in right subtree
     */
    if (p->val > root->val && q->val > root->val) {
        std::cout << indent << "  Both " << p->val << " and " << q->val << " > " << root->val << " -> go RIGHT\n";
        return lcaRecursive(root->right, p, q, depth + 1);  // Tail recursive call
    }

    /*
     * Case 3: Split point - this is the LCA
     *
     * Conditions that lead here:
     * - p->val < root->val AND q->val > root->val (p left, q right)
     * - p->val > root->val AND q->val < root->val (p right, q left)
     * - p->val == root->val (current node IS p)
     * - q->val == root->val (current node IS q)
     *
     * In all cases, current node is the lowest common ancestor:
     * - Paths to p and q split here, or
     * - One of them is the ancestor of the other
     */
    std::cout << indent << "  Split point! " << p->val << " and " << q->val << " on different sides\n";
    std::cout << indent << "  * LCA = " << root->val << "\n";
    return root;
}

/*
 * ITERATIVE LCA SOLUTION
 *
 * Same logic as recursive, but using explicit loop
 *
 * ADVANTAGES OVER RECURSIVE:
 * 1. O(1) space (no stack frames)
 * 2. No risk of stack overflow for deep trees
 * 3. Slightly faster (no function call overhead)
 *
 * The algorithm walks a single path from root to LCA
 * No backtracking or remembering previous states needed
 */
TreeNode* lcaIterative(TreeNode* root, TreeNode* p, TreeNode* q) {
    std::cout << "\n=== ITERATIVE APPROACH ===\n";

    /*
     * Loop invariant: LCA is in subtree rooted at current 'root'
     *
     * We maintain this by always moving toward the LCA:
     * - If both targets < root, LCA must be in left subtree
     * - If both targets > root, LCA must be in right subtree
     * - Otherwise, we've found the LCA
     */
    while (root) {
        std::cout << "At node " << root->val << ": ";

        if (p->val < root->val && q->val < root->val) {
            std::cout << "go left\n";
            root = root->left;  // Update pointer, no allocation
        } else if (p->val > root->val && q->val > root->val) {
            std::cout << "go right\n";
            root = root->right;  // Update pointer, no allocation
        } else {
            /*
             * Split point found
             * Return immediately - no need to continue
             */
            std::cout << "split point -> LCA!\n";
            return root;
        }
    }

    /*
     * If we reach here, one or both nodes don't exist in tree
     * (Shouldn't happen per problem constraints)
     */
    return nullptr;
}

/*
 * Build BST from level-order representation
 */
TreeNode* buildTree(std::ifstream& fin) {
    std::string line;
    std::getline(fin, line);
    std::istringstream iss(line);

    std::string val;
    iss >> val;
    if (val == "null" || val.empty()) return nullptr;

    TreeNode* root = new TreeNode(std::stoi(val));
    std::queue<TreeNode*> q;
    q.push(root);

    while (!q.empty() && iss >> val) {
        TreeNode* node = q.front();
        q.pop();

        if (val != "null") {
            node->left = new TreeNode(std::stoi(val));
            q.push(node->left);
        }

        if (iss >> val && val != "null") {
            node->right = new TreeNode(std::stoi(val));
            q.push(node->right);
        }
    }

    return root;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    TreeNode* root = buildTree(fin);

    int pVal, qVal;
    fin >> pVal >> qVal;

    /*
     * Find node pointers for p and q
     * We need actual TreeNode* for comparison
     */
    TreeNode* p = findNode(root, pVal);
    TreeNode* q = findNode(root, qVal);

    std::cout << "=== LOWEST COMMON ANCESTOR (BST) ===\n";
    std::cout << "Find LCA of " << pVal << " and " << qVal << "\n";

    std::cout << "\n=== RECURSIVE APPROACH ===\n";
    TreeNode* lca1 = lcaRecursive(root, p, q);

    TreeNode* lca2 = lcaIterative(root, p, q);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "LCA (recursive): " << lca1->val << "\n";
    std::cout << "LCA (iterative): " << lca2->val << "\n";

    return 0;
}
