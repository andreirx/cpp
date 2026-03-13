/*
 * ============================================================================
 * BINARY TREE LEVEL ORDER TRAVERSAL - Problem 24
 * ============================================================================
 *
 * CORE INSIGHT:
 * Level order traversal processes nodes level by level, left to right.
 * This is achieved using BFS (Breadth-First Search) with a queue.
 * The key trick is tracking level boundaries within the queue.
 *
 * Unlike DFS (depth-first), which explores one branch fully before backtracking,
 * BFS explores all nodes at current depth before moving deeper.
 *
 * ============================================================================
 * UNDER THE HOOD - QUEUE MECHANICS:
 * ============================================================================
 *
 * std::queue is typically implemented as std::deque adapter
 *
 * Memory layout of std::deque:
 * +--------+--------+--------+--------+
 * | Block  | Block  | Block  | Block  |  <- Array of pointers to blocks
 * +--------+--------+--------+--------+
 *     |        |        |        |
 *     v        v        v        v
 *   [...]    [...]    [...]    [...]   <- Fixed-size blocks of elements
 *
 * Queue operations:
 * - push(): O(1) amortized - add to back of deque
 * - pop(): O(1) - remove from front of deque
 * - front(): O(1) - access front element
 * - size(): O(1) - stored as member variable
 *
 * For BFS with n nodes:
 * - Maximum queue size = maximum width of tree
 * - Balanced binary tree: width at leaf level = ceil(n/2)
 * - Skewed tree: maximum width = 1
 *
 * ============================================================================
 * LEVEL BOUNDARY TRACKING:
 * ============================================================================
 *
 * The critical insight for level-by-level grouping:
 *
 * At the START of processing level L:
 * - Queue contains EXACTLY all nodes at level L
 * - No nodes from level L-1 (already processed)
 * - No nodes from level L+1 (not yet added)
 *
 * Algorithm:
 * 1. Capture levelSize = queue.size() at start of level
 * 2. Process exactly levelSize nodes
 * 3. During processing, children (level L+1) are added to queue
 * 4. After processing levelSize nodes, queue contains only level L+1
 *
 * Example:
 *        3
 *       / \
 *      9  20
 *        /  \
 *       15   7
 *
 * Level 0: Queue=[3], size=1
 *   Process 3, enqueue 9,20
 *   After: Queue=[9,20]
 *
 * Level 1: Queue=[9,20], size=2
 *   Process 9 (no children)
 *   Process 20, enqueue 15,7
 *   After: Queue=[15,7]
 *
 * Level 2: Queue=[15,7], size=2
 *   Process 15, 7 (no children)
 *   After: Queue=[]
 *
 * Result: [[3], [9,20], [15,7]]
 *
 * ============================================================================
 * WHY BFS USES A QUEUE (NOT STACK):
 * ============================================================================
 *
 * Queue (FIFO - First In First Out):
 * - Nodes added first are processed first
 * - Maintains "left to right" order within level
 * - Naturally gives breadth-first traversal
 *
 * Stack (LIFO - Last In First Out):
 * - Nodes added last are processed first
 * - Would give depth-first traversal
 * - Used for preorder/inorder/postorder iteratively
 *
 * The queue ensures that:
 * - All siblings are processed before any of their children
 * - Within a level, leftmost nodes are visited first
 *
 * ============================================================================
 * ALTERNATIVE: DFS with Level Parameter
 * ============================================================================
 *
 * void dfs(TreeNode* node, int level, vector<vector<int>>& result) {
 *     if (!node) return;
 *     if (level >= result.size()) result.push_back({});
 *     result[level].push_back(node->val);
 *     dfs(node->left, level + 1, result);
 *     dfs(node->right, level + 1, result);
 * }
 *
 * This works but:
 * - Uses O(h) stack space for recursion
 * - Visits nodes in pre-order, not level order
 * - Still produces correct level groupings
 *
 * BFS is preferred when:
 * - True level-order visitation matters
 * - Tree is wider than tall (less memory)
 * - Processing needs to be level-complete before continuing
 *
 * ============================================================================
 * COMPLEXITY ANALYSIS:
 * ============================================================================
 *
 * Time: O(n)
 * - Each node visited exactly once
 * - Constant work per node (enqueue, dequeue, add to result)
 *
 * Space: O(w) where w = maximum width
 * - Queue holds at most one level at a time
 * - Balanced tree: O(n/2) = O(n)
 * - Skewed tree: O(1)
 * - Plus O(n) for result storage
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <queue>
#include <vector>
#include <sstream>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

/*
 * Level Order Traversal using BFS
 *
 * Returns: vector of vectors, each inner vector is one level
 *
 * Memory allocation pattern:
 * - Outer vector grows as we discover levels
 * - Each inner vector allocated when level first encountered
 * - Total: O(n) integers stored plus vector overhead
 */
std::vector<std::vector<int>> levelOrder(TreeNode* root) {
    std::vector<std::vector<int>> result;
    if (!root) return result;  // Empty tree → empty result

    std::queue<TreeNode*> q;  // BFS queue
    q.push(root);  // Start with root

    std::cout << "\n=== BFS LEVEL ORDER ===\n";
    std::cout << "Process level by level using queue\n\n";

    int level = 0;

    /*
     * Main BFS loop
     * Each iteration processes one complete level
     */
    while (!q.empty()) {
        /*
         * CRITICAL: Capture queue size BEFORE processing
         *
         * levelSize = number of nodes at current level
         * This is what separates levels in the queue
         *
         * After this snapshot:
         * - Process exactly levelSize nodes
         * - Any nodes added during processing are next level
         */
        int levelSize = q.size();
        std::vector<int> currentLevel;  // Collect this level's values

        std::cout << "Level " << level << " (size=" << levelSize << "):\n";

        // Debug: show current queue state
        std::cout << "  Queue before: [";
        std::queue<TreeNode*> temp = q;  // Copy for printing (doesn't affect original)
        bool first = true;
        while (!temp.empty()) {
            if (!first) std::cout << ", ";
            std::cout << temp.front()->val;
            temp.pop();
            first = false;
        }
        std::cout << "]\n";

        std::cout << "  Processing: ";

        /*
         * Process exactly levelSize nodes
         *
         * This for loop is the level isolation mechanism
         * We process the "current level snapshot" regardless of
         * how many children we add to the queue
         */
        for (int i = 0; i < levelSize; ++i) {
            /*
             * Queue operations:
             * front() returns reference to first element
             * pop() removes first element (FIFO behavior)
             *
             * Note: pop() doesn't return the element (unlike stack)
             * Must call front() before pop()
             */
            TreeNode* node = q.front();
            q.pop();

            if (i > 0) std::cout << ", ";
            std::cout << node->val;

            // Add value to current level's result
            currentLevel.push_back(node->val);

            /*
             * Enqueue children for next level
             *
             * Left child before right ensures left-to-right order
             * Only non-null children are added
             *
             * These nodes will be processed in NEXT iteration of while loop
             * (after we finish current level's levelSize nodes)
             */
            if (node->left) {
                q.push(node->left);
                std::cout << "(+L" << node->left->val << ")";
            }
            if (node->right) {
                q.push(node->right);
                std::cout << "(+R" << node->right->val << ")";
            }
        }
        std::cout << "\n";

        /*
         * Level complete - add to result
         * std::move could be used here for efficiency, but
         * compiler likely optimizes copy elision
         */
        result.push_back(currentLevel);

        std::cout << "  Level " << level << " complete: [";
        for (size_t i = 0; i < currentLevel.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << currentLevel[i];
        }
        std::cout << "]\n\n";

        level++;
    }

    return result;
}

/*
 * Build tree from level-order string representation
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

    std::cout << "=== BINARY TREE LEVEL ORDER TRAVERSAL ===\n";

    auto result = levelOrder(root);

    std::cout << "=== RESULT ===\n";
    std::cout << "[\n";
    for (const auto& level : result) {
        std::cout << "  [";
        for (size_t i = 0; i < level.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << level[i];
        }
        std::cout << "]\n";
    }
    std::cout << "]\n";

    return 0;
}
