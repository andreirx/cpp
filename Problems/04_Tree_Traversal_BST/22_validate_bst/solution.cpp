/*
 * ============================================================================
 * VALIDATE BINARY SEARCH TREE - Problem 22
 * ============================================================================
 *
 * CORE INSIGHT:
 * A valid BST must satisfy: for EVERY node, ALL values in left subtree < node
 * and ALL values in right subtree > node. The keyword is ALL - not just
 * immediate children, but entire subtrees.
 *
 * Common mistake: Only checking node->left->val < node->val < node->right->val
 * This misses cases where a deeper node violates the BST property.
 *
 * Example of invalid BST that passes naive check:
 *        5
 *       / \
 *      1   7
 *         / \
 *        3   8    <- 3 is less than 5, but it's in 5's right subtree!
 *
 * ============================================================================
 * APPROACH 1: RANGE CHECKING (Top-Down)
 * ============================================================================
 *
 * Propagate valid range (minVal, maxVal) down the tree:
 * - Root can be any value: range = (-inf, +inf)
 * - Left child of node N: range = (minVal, N.val)
 * - Right child of node N: range = (N.val, maxVal)
 *
 * Each node must satisfy: minVal < node.val < maxVal
 *
 * WHY THIS WORKS:
 * The range accumulates ALL ancestor constraints.
 * Going left tightens the upper bound (must be < parent)
 * Going right tightens the lower bound (must be > parent)
 *
 * ============================================================================
 * APPROACH 2: INORDER TRAVERSAL (Bottom-Up property)
 * ============================================================================
 *
 * BST Property implies: inorder traversal yields sorted sequence
 *
 * Inorder: Left, Node, Right
 * For BST, this visits nodes in ascending order.
 *
 * Algorithm: Do inorder, check each value > previous value
 * If ever value <= previous, it's not a valid BST.
 *
 * WHY THIS WORKS:
 * Inorder visits nodes in "sorted order position"
 * In valid BST: actual values match this sorted order
 * In invalid BST: some value breaks the ascending sequence
 *
 * ============================================================================
 * UNDER THE HOOD - Why use long for range bounds:
 * ============================================================================
 *
 * Node values are int: range [-2^31, 2^31 - 1]
 *
 * If we initialize bounds as INT_MIN/INT_MAX:
 * - A node with value INT_MIN would fail (not > INT_MIN)
 * - A node with value INT_MAX would fail (not < INT_MAX)
 *
 * Using long (64-bit): range [-2^63, 2^63 - 1]
 * - LONG_MIN < any int value
 * - LONG_MAX > any int value
 *
 * Alternative: Use pointers to optional bounds (nullptr = no bound)
 * Alternative: Open intervals with <= and >= checks
 *
 * Memory layout comparison:
 * - int: 4 bytes, range [-2^31, 2^31 - 1]
 * - long: 8 bytes, range [-2^63, 2^63 - 1] (on 64-bit systems)
 *
 * ============================================================================
 * ITERATIVE INORDER - Stack Mechanics:
 * ============================================================================
 *
 * The pattern for iterative inorder:
 *
 * 1. Go left as far as possible, pushing nodes
 * 2. Pop and process (this is the "visit")
 * 3. Move to right child and repeat
 *
 * Stack state for tree:   5
 *                        / \
 *                       3   7
 *                      / \
 *                     2   4
 *
 * Step 1: Push 5,3,2 (go left)    Stack: [5,3,2]
 * Step 2: Pop 2, process         Stack: [5,3], Visit: 2
 * Step 3: 2->right=null, continue
 * Step 4: Pop 3, process         Stack: [5], Visit: 3
 * Step 5: Push 4 (go right, then left) Stack: [5,4]
 * Step 6: Pop 4, process         Stack: [5], Visit: 4
 * Step 7: Pop 5, process         Stack: [], Visit: 5
 * Step 8: Push 7                 Stack: [7]
 * Step 9: Pop 7, process         Stack: [], Visit: 7
 *
 * Visit order: 2,3,4,5,7 (sorted!)
 *
 * ============================================================================
 * COMPLEXITY ANALYSIS:
 * ============================================================================
 *
 * Both approaches:
 * Time: O(n) - visit each node once
 * Space: O(h) - recursion depth or stack size = tree height
 *
 * Range checking:
 * - Fails fast on first invalid node
 * - Top-down: can prune entire subtrees
 *
 * Inorder:
 * - Must traverse until violation found
 * - More intuitive understanding
 * - Naturally produces sorted sequence
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <queue>
#include <sstream>
#include <climits>   // For LONG_MIN, LONG_MAX
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

/*
 * APPROACH 1: Range Checking (Recursive)
 *
 * HOW THE RECURSION WORKS:
 *
 * Each call carries the valid range for current subtree:
 * - minVal: smallest allowed value (exclusive)
 * - maxVal: largest allowed value (exclusive)
 *
 * Range propagation:
 * - Going left: new range = (minVal, node->val)
 *   "All values in left subtree must be < this node"
 * - Going right: new range = (node->val, maxVal)
 *   "All values in right subtree must be > this node"
 *
 * STACK FRAME CONTENTS:
 * - node: TreeNode* (8 bytes)
 * - minVal: long (8 bytes)
 * - maxVal: long (8 bytes)
 * - depth: int (4 bytes)
 * - indent: std::string (24+ bytes)
 * - Return address, saved registers
 *
 * Total: ~60-80 bytes per frame
 * Maximum frames: O(h) where h = tree height
 */
bool isValidBSTHelper(TreeNode* node, long minVal, long maxVal, int depth = 0) {
    // Base case: empty tree is valid BST
    if (!node) return true;

    std::string indent(depth * 2, ' ');
    std::cout << indent << "Node " << node->val << " must be in range (" << minVal << ", " << maxVal << ")\n";

    /*
     * Range check: must satisfy minVal < node->val < maxVal
     * Using long to handle INT_MIN/INT_MAX edge cases
     *
     * Strict inequality because:
     * - BST typically requires unique values
     * - Even with duplicates, they go in one subtree consistently
     */
    if (node->val <= minVal || node->val >= maxVal) {
        std::cout << indent << "  X INVALID! " << node->val << " out of range\n";
        return false;  // Short-circuit: no need to check subtrees
    }

    std::cout << indent << "  V Valid\n";

    /*
     * Recursive calls with tightened ranges:
     *
     * Left subtree: upper bound becomes current value
     * - All left descendants must be < node->val
     * - Lower bound unchanged (inherited from ancestors)
     *
     * Right subtree: lower bound becomes current value
     * - All right descendants must be > node->val
     * - Upper bound unchanged (inherited from ancestors)
     */
    bool leftValid = isValidBSTHelper(node->left, minVal, node->val, depth + 1);
    bool rightValid = isValidBSTHelper(node->right, node->val, maxVal, depth + 1);

    // Both subtrees must be valid for tree to be valid
    return leftValid && rightValid;
}

/*
 * Entry point for range checking approach
 * Initializes range to (-infinity, +infinity)
 */
bool isValidBST_Range(TreeNode* root) {
    std::cout << "\n=== RANGE CHECKING APPROACH ===\n";
    std::cout << "Each node must be within valid range\n\n";

    /*
     * LONG_MIN and LONG_MAX: 64-bit extreme values
     * These are outside the range of any int value
     * So any valid int will satisfy the initial range
     */
    return isValidBSTHelper(root, LONG_MIN, LONG_MAX);
}

/*
 * APPROACH 2: Inorder Traversal
 *
 * BST INVARIANT EXPLOITED:
 * Inorder traversal of BST produces sorted sequence
 *
 * For valid BST:   5        Inorder: 2,3,4,5,7 (sorted)
 *                 / \
 *                3   7
 *               / \
 *              2   4
 *
 * For invalid BST: 5        Inorder: 3,4,5,7 then 3 again
 *                 / \                 Wait, can't happen with tree structure
 *                4   7
 *               /              Let's try:  5
 *              3                          / \
 *                                        1   7
 *                                           / \
 *                                          3   8
 *                             Inorder: 1,5,3,7,8 <- 3 < 5, invalid!
 *
 * ITERATIVE INORDER PATTERN:
 *
 * The classic "Morris-like" iteration without threading:
 * 1. Push all left descendants
 * 2. Pop and visit
 * 3. Move to right, repeat
 *
 * This simulates the call stack of recursive inorder
 */
bool isValidBST_Inorder(TreeNode* root) {
    std::cout << "\n=== INORDER TRAVERSAL APPROACH ===\n";
    std::cout << "Inorder of valid BST is strictly increasing\n\n";

    std::vector<int> inorder;  // Store visited values for comparison

    /*
     * Using vector as stack for flexibility
     * std::stack would also work, but vector allows debugging
     */
    std::vector<TreeNode*> stack;
    TreeNode* curr = root;  // Current node being explored

    /*
     * Loop continues while:
     * - curr is not null (still exploring leftward), OR
     * - stack is not empty (still have nodes to backtrack to)
     */
    while (curr || !stack.empty()) {
        /*
         * Phase 1: Go left as far as possible
         * Push each node onto stack for later processing
         *
         * This pushes the "path to leftmost unvisited node"
         * In recursive terms: this is entering nested left calls
         */
        while (curr) {
            stack.push_back(curr);
            curr = curr->left;  // Keep going left
        }

        /*
         * Phase 2: Process current node (leftmost unvisited)
         *
         * Stack.back() is the node whose left subtree is fully processed
         * (either empty or already visited)
         *
         * This is the "visit" step of inorder
         */
        curr = stack.back();
        stack.pop_back();

        std::cout << "Visit: " << curr->val;

        /*
         * BST validation: check strictly increasing
         *
         * If current value <= previous value, BST property violated
         * We check <= (not <) because BST requires strict ordering
         */
        if (!inorder.empty()) {
            std::cout << " (prev: " << inorder.back() << ")";
            if (curr->val <= inorder.back()) {
                std::cout << " X NOT increasing!\n";
                return false;  // Early exit on first violation
            }
            std::cout << " V";
        }
        std::cout << "\n";

        inorder.push_back(curr->val);  // Record this value

        /*
         * Phase 3: Move to right subtree
         *
         * After visiting a node, explore its right subtree
         * If right is null, loop continues with stack (backtrack)
         * This simulates recursive call to right subtree
         */
        curr = curr->right;
    }

    // Visualize final inorder sequence
    std::cout << "\nInorder: [";
    for (size_t i = 0; i < inorder.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << inorder[i];
    }
    std::cout << "] -> strictly increasing V\n";

    return true;  // All nodes satisfied increasing property
}

/*
 * Build tree from level-order string representation
 * Space-separated values, "null" for absent nodes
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

    std::cout << "=== VALIDATE BST ===\n";

    bool valid1 = isValidBST_Range(root);
    bool valid2 = isValidBST_Inorder(root);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Is valid BST (range): " << (valid1 ? "YES" : "NO") << "\n";
    std::cout << "Is valid BST (inorder): " << (valid2 ? "YES" : "NO") << "\n";

    return 0;
}
