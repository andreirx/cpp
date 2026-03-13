/*
 * ============================================================================
 * MAXIMUM DEPTH OF BINARY TREE - Problem 21
 * ============================================================================
 *
 * CORE INSIGHT:
 * The maximum depth (or height) of a binary tree is the number of nodes along
 * the longest path from root to any leaf. This is a classic tree recursion
 * problem where the answer at each node depends on answers from its children.
 *
 * The recurrence relation is:
 *   depth(node) = 1 + max(depth(left), depth(right))
 *   depth(null) = 0
 *
 * This demonstrates the "bottom-up" recursive pattern where we:
 * 1. Recurse to children first
 * 2. Combine their results
 * 3. Return combined result to parent
 *
 * ============================================================================
 * UNDER THE HOOD - Stack Frame Analysis:
 * ============================================================================
 *
 * For a tree:       3
 *                 /   \
 *                9    20
 *                    /  \
 *                   15   7
 *
 * RECURSIVE CALL STACK (depth grows down, time flows right):
 *
 * maxDepth(3,1) ────────────────────────────────────────────→ returns 3
 *     │
 *     ├─→ maxDepth(9,2) ─→ maxDepth(null) ──→ returns 2 (leaf)
 *     │                    maxDepth(null)
 *     │
 *     └─→ maxDepth(20,2) ─────────────────────────────────→ returns 3
 *             │
 *             ├─→ maxDepth(15,3) ─→ returns 3 (leaf)
 *             │
 *             └─→ maxDepth(7,3) ──→ returns 3 (leaf)
 *
 * Stack frame contents per call:
 * +------------------+
 * | Return address   | 8 bytes
 * | node parameter   | 8 bytes (TreeNode*)
 * | depth parameter  | 4 bytes (int)
 * | leftDepth local  | 4 bytes (int)
 * | rightDepth local | 4 bytes (int)
 * | Saved registers  | varies
 * +------------------+
 * Typical frame: 40-60 bytes
 *
 * Maximum simultaneous frames = tree height + 1
 * In example: 4 frames max (null calls don't create frames in optimized code)
 *
 * ============================================================================
 * RECURSIVE VS BFS COMPARISON:
 * ============================================================================
 *
 * RECURSIVE (DFS):
 * - Implicit stack via function calls
 * - Natural expression of recurrence relation
 * - Space: O(h) stack frames, each 40-60 bytes
 * - Processes nodes depth-first (explores one branch fully before backtracking)
 *
 * ITERATIVE (BFS):
 * - Explicit queue data structure
 * - Counts levels directly
 * - Space: O(w) where w = max width of tree
 * - Processes nodes level by level (breadth-first)
 *
 * For balanced tree: h = log(n), w = n/2 → DFS uses less space
 * For skewed tree: h = n, w = 1 → BFS uses less space
 *
 * ============================================================================
 * BFS MECHANICS - QUEUE BEHAVIOR:
 * ============================================================================
 *
 * Key insight: Track level boundaries using queue size snapshot
 *
 * Level 0: Queue = [3]        levelSize = 1
 *          Process 3, enqueue 9,20
 *
 * Level 1: Queue = [9,20]     levelSize = 2
 *          Process 9 (enqueue nothing), process 20 (enqueue 15,7)
 *
 * Level 2: Queue = [15,7]     levelSize = 2
 *          Process both (enqueue nothing)
 *
 * Queue empty → depth = 3
 *
 * Why capture levelSize at start of each level:
 * - Queue grows as we process nodes (children added)
 * - levelSize tells us exactly how many nodes belong to current level
 * - After processing levelSize nodes, queue contains only next level
 *
 * ============================================================================
 * COMPLEXITY ANALYSIS:
 * ============================================================================
 *
 * Time Complexity: O(n) for both methods
 * - Must visit every node exactly once
 * - Constant work per node
 *
 * Space Complexity:
 * - Recursive: O(h) where h = height
 *   - Balanced: O(log n)
 *   - Skewed: O(n)
 * - BFS: O(w) where w = maximum width
 *   - Balanced: O(n/2) = O(n) at leaf level
 *   - Skewed: O(1)
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <queue>
#include <algorithm>
#include <sstream>

/*
 * Standard tree node structure
 * Each node on heap: 24 bytes (with padding for alignment)
 */
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

/*
 * RECURSIVE DFS SOLUTION
 *
 * HOW THE RECURSION WORKS:
 *
 * Base case: if node is null, depth contribution is 0
 * (Some versions use depth=0 for null, depth=1 for leaf; we use depth=1 at root)
 *
 * Recursive case:
 * 1. Recurse on left child → get left subtree depth
 * 2. Recurse on right child → get right subtree depth
 * 3. Return max of the two
 *
 * This is POST-ORDER traversal pattern:
 * - Children processed BEFORE parent combines their results
 * - Results "bubble up" from leaves to root
 *
 * RETURN VALUE FLOW:
 * For tree:   3
 *            / \
 *           9  20
 *             /  \
 *            15   7
 *
 * maxDepth(15) returns 3 (leaf at depth 3)
 * maxDepth(7) returns 3 (leaf at depth 3)
 * maxDepth(20) returns max(3,3) = 3
 * maxDepth(9) returns 2 (leaf at depth 2)
 * maxDepth(3) returns max(2,3) = 3
 */
int maxDepthRecursive(TreeNode* node, int depth = 1) {
    /*
     * Base case: null node
     * Returns 0 because null doesn't contribute to depth
     * Alternative: check before recursive calls
     */
    if (!node) return 0;

    std::string indent(depth * 2, ' ');  // Visualization: 2 spaces per level
    std::cout << indent << "Node " << node->val << " at depth " << depth << "\n";

    /*
     * Leaf node detection
     * A leaf has no children - it's at maximum depth for this path
     * Early return optimization: no need to recurse on null children
     */
    if (!node->left && !node->right) {
        std::cout << indent << "  Leaf! Return depth " << depth << "\n";
        return depth;  // This path's depth is current depth
    }

    /*
     * Recursive calls - each creates a new stack frame
     *
     * Stack grows:
     *   Frame N:   maxDepthRecursive(node, depth)
     *   Frame N+1: maxDepthRecursive(node->left, depth+1)
     *   ... (left subtree fully explored first - DFS behavior)
     *   Frame N+1: maxDepthRecursive(node->right, depth+1)
     *   ... (then right subtree)
     *
     * depth+1 because children are one level deeper than current node
     */
    int leftDepth = maxDepthRecursive(node->left, depth + 1);
    int rightDepth = maxDepthRecursive(node->right, depth + 1);

    /*
     * Combine results from children
     * std::max returns the larger of two values
     * This propagates the maximum depth found in either subtree
     */
    int maxD = std::max(leftDepth, rightDepth);
    std::cout << indent << "  max(left=" << leftDepth << ", right=" << rightDepth << ") = " << maxD << "\n";

    return maxD;  // Return to caller (parent node or main)
}

/*
 * ITERATIVE BFS SOLUTION
 *
 * HOW BFS FINDS DEPTH:
 *
 * BFS naturally processes nodes level by level
 * Count levels until queue is empty = maximum depth
 *
 * Queue mechanics (FIFO):
 * - front(): O(1) - peek at first element
 * - pop(): O(1) - remove first element
 * - push(): O(1) amortized - add to back
 *
 * Level isolation technique:
 * - Before processing a level, snapshot the queue size
 * - That's exactly how many nodes are in current level
 * - Process exactly that many, queueing children for next level
 * - When done, queue contains only next level's nodes
 *
 * WHY BFS WORKS:
 * - Root is level 1
 * - Each level's children form next level
 * - Last non-empty level = maximum depth
 */
int maxDepthBFS(TreeNode* root) {
    if (!root) return 0;

    std::queue<TreeNode*> q;  // FIFO queue for BFS
    q.push(root);
    int depth = 0;

    std::cout << "\n=== BFS LEVEL ORDER ===\n";

    /*
     * Main BFS loop - runs once per level
     * Loop terminates when all levels processed
     */
    while (!q.empty()) {
        depth++;  // Starting a new level

        /*
         * CRITICAL: Capture queue size BEFORE processing
         * Queue will grow as we add children
         * levelSize = count of nodes at current depth
         */
        int levelSize = q.size();

        std::cout << "Level " << depth << " (size=" << levelSize << "): [";

        /*
         * Process exactly levelSize nodes
         * This ensures we process one complete level per outer iteration
         */
        for (int i = 0; i < levelSize; ++i) {
            TreeNode* node = q.front();  // FIFO: oldest node first
            q.pop();

            if (i > 0) std::cout << ", ";
            std::cout << node->val;

            /*
             * Enqueue children for next level
             * Only non-null children are added
             * Queue order: left-to-right within each level
             */
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }
        std::cout << "]\n";
    }

    // depth now equals the number of levels = maximum depth
    return depth;
}

/*
 * Build tree from space-separated level-order input
 * "null" represents absence of node
 *
 * Uses BFS to assign children in correct order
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

        // Left child
        if (val != "null") {
            node->left = new TreeNode(std::stoi(val));
            q.push(node->left);
        }

        // Right child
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

    std::cout << "=== MAX DEPTH OF BINARY TREE ===\n\n";

    std::cout << "=== RECURSIVE DFS ===\n";
    int depth1 = maxDepthRecursive(root);

    int depth2 = maxDepthBFS(root);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Max depth (recursive): " << depth1 << "\n";
    std::cout << "Max depth (BFS): " << depth2 << "\n";

    return 0;
}
