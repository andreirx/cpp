/*
 * ============================================================================
 * INVERT BINARY TREE - Problem 20
 * ============================================================================
 *
 * CORE INSIGHT:
 * Inverting a binary tree means swapping every left and right child.
 * The operation is symmetric: the mirror of a mirror returns the original.
 * This is a fundamental tree transformation that tests understanding of
 * both recursive and iterative tree traversal.
 *
 * ============================================================================
 * UNDER THE HOOD - Memory Layout and Pointer Semantics:
 * ============================================================================
 *
 * TreeNode structure in memory (typical 64-bit system):
 * +------------+------------+------------+
 * |    val     |   left     |   right    |
 * |   4 bytes  |  8 bytes   |  8 bytes   |
 * +------------+------------+------------+
 *              |            |
 *              v            v
 *         [TreeNode*]  [TreeNode*]
 *         or nullptr   or nullptr
 *
 * Total: 20 bytes + padding = 24 bytes per node (aligned to 8 bytes)
 *
 * When we call std::swap(node->left, node->right):
 * - We swap the 8-byte POINTER values, not the nodes themselves
 * - The actual TreeNode objects stay in their memory locations
 * - Only the addresses stored in left/right are exchanged
 * - This is O(1) operation: just swap two 8-byte values
 *
 * Example before swap:
 *   node->left  = 0x7fff1234 (points to TreeNode with val=2)
 *   node->right = 0x7fff5678 (points to TreeNode with val=7)
 *
 * After swap:
 *   node->left  = 0x7fff5678 (now points to TreeNode with val=7)
 *   node->right = 0x7fff1234 (now points to TreeNode with val=2)
 *
 * ============================================================================
 * RECURSION STACK BEHAVIOR (Recursive Solution):
 * ============================================================================
 *
 * For a tree:       4
 *                 /   \
 *                2     7
 *               / \   / \
 *              1   3 6   9
 *
 * Call stack grows DOWN (memory addresses decrease):
 *
 * main()
 *   |
 *   invertTreeRecursive(root=4)     <- Frame 1: &root on stack
 *     |-- swap(left=2, right=7)
 *     |
 *     invertTreeRecursive(root=7)   <- Frame 2: pushed after swap
 *       |-- swap(left=9, right=6)   <- Note: 7's children already swapped!
 *       |
 *       invertTreeRecursive(root=6) <- Frame 3
 *         |-- no children, return
 *       |
 *       invertTreeRecursive(root=9) <- Frame 3 (reused after return)
 *         |-- no children, return
 *     |
 *     invertTreeRecursive(root=2)   <- Frame 2 (after 7's subtree done)
 *       |-- swap(left=3, right=1)
 *       |
 *       ... continues recursively
 *
 * Stack frame contains:
 * - Return address (8 bytes)
 * - root parameter (8 bytes - pointer)
 * - Saved registers (varies)
 * - Local variables (indent string, etc.)
 * Typical frame size: 32-64 bytes per recursive call
 *
 * Maximum stack depth = tree height
 * - Balanced tree: O(log n) stack frames
 * - Skewed tree: O(n) stack frames -> risk of stack overflow!
 *
 * ============================================================================
 * ITERATIVE APPROACH - Explicit Stack:
 * ============================================================================
 *
 * Instead of implicit call stack, we use std::stack<TreeNode*>
 *
 * Memory comparison:
 * - Recursive: 32-64 bytes per node (full stack frame)
 * - Iterative: 8 bytes per node (just the pointer)
 *
 * The iterative version mirrors recursive behavior:
 * 1. Process current node (swap children)
 * 2. Push children for later processing
 * 3. Pop next node to process
 *
 * This is essentially DFS traversal - order of processing doesn't matter
 * since we must visit every node exactly once.
 *
 * ============================================================================
 * COMPLEXITY ANALYSIS:
 * ============================================================================
 *
 * Time Complexity: O(n)
 * - Must visit every node exactly once
 * - Constant work per node (swap two pointers)
 * - No node is visited twice
 *
 * Space Complexity: O(h) where h = height of tree
 * - Recursive: O(h) call stack frames
 * - Iterative: O(h) nodes in explicit stack (at most one level + siblings)
 *
 * Best case (balanced tree): O(log n) space
 * Worst case (skewed tree): O(n) space
 *
 * ============================================================================
 * NOTE:
 * They explicitly ask for BOTH recursive AND iterative solutions.
 * Understanding how to convert recursion to iteration using explicit stack
 * is a fundamental skill they test.
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>

/*
 * TreeNode structure - standard binary tree node
 *
 * Memory layout per node: 24 bytes (with alignment padding)
 * - val:   4 bytes (int)
 * - left:  8 bytes (pointer to TreeNode)
 * - right: 8 bytes (pointer to TreeNode)
 * - padding: 4 bytes (alignment to 8-byte boundary)
 *
 * The constructor uses initializer list for efficiency:
 * - Direct initialization, no default-then-assign
 * - nullptr is C++11 keyword representing null pointer
 */
struct TreeNode {
    int val;
    TreeNode* left;   // Raw pointer - caller responsible for memory management
    TreeNode* right;  // In production, consider std::unique_ptr<TreeNode>
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

/*
 * Build tree from level-order array representation
 *
 * Uses BFS (queue) to assign children in level order:
 * Array: [4, 2, 7, 1, 3, 6, 9]
 *
 * Queue state evolution:
 * 1. Create root=4, push to queue: [4]
 * 2. Pop 4, create children 2,7, push: [2, 7]
 * 3. Pop 2, create children 1,3, push: [7, 1, 3]
 * 4. Pop 7, create children 6,9, push: [1, 3, 6, 9]
 * 5. Continue until array exhausted
 *
 * -1 represents null (no child at this position)
 */
TreeNode* buildTree(const std::vector<int>& vals) {
    if (vals.empty()) return nullptr;

    TreeNode* root = new TreeNode(vals[0]);  // Heap allocation for root
    std::queue<TreeNode*> q;
    q.push(root);

    size_t i = 1;  // size_t for safe comparison with vals.size()
    while (!q.empty() && i < vals.size()) {
        TreeNode* node = q.front();  // FIFO: process nodes level by level
        q.pop();

        // Left child assignment
        if (i < vals.size() && vals[i] != -1) {
            node->left = new TreeNode(vals[i]);  // Pointer assignment
            q.push(node->left);  // Queue for processing its children later
        }
        i++;

        // Right child assignment
        if (i < vals.size() && vals[i] != -1) {
            node->right = new TreeNode(vals[i]);
            q.push(node->right);
        }
        i++;
    }

    return root;  // Return pointer to root node on heap
}

/*
 * Print tree in a visual hierarchical format
 *
 * Recursion pattern: Print root, then recursively print subtrees
 * The prefix string accumulates to create proper indentation
 *
 * Tree characters: (Unicode box-drawing)
 * - "├── " : branch continues (more siblings follow)
 * - "└── " : last branch (no more siblings)
 * - "│   " : vertical line connecting siblings
 * - "    " : empty space for alignment
 */
void printTree(TreeNode* root, std::string prefix = "", bool isLeft = true) {
    if (!root) return;  // Base case: null node

    std::cout << prefix;
    std::cout << (isLeft ? "├── " : "└── ");
    std::cout << root->val << "\n";

    // Recursive calls - left child marked as "left", right as "not left"
    printTree(root->left, prefix + (isLeft ? "│   " : "    "), true);
    printTree(root->right, prefix + (isLeft ? "│   " : "    "), false);
}

// === RECURSIVE SOLUTION ===

/*
 * Global depth counter for visualization
 * In production code, pass as parameter or use a class member
 */
int recursiveDepth = 0;

/*
 * Recursive tree inversion
 *
 * HOW RECURSION WORKS HERE:
 *
 * 1. Base case: if node is null, nothing to invert, return
 *
 * 2. Recursive step:
 *    a) Swap this node's children (pointer swap, O(1))
 *    b) Recursively invert left subtree (now former right)
 *    c) Recursively invert right subtree (now former left)
 *
 * WHY ORDER DOESN'T MATTER:
 * We could swap before, between, or after recursive calls:
 * - Pre-order:  swap, recurse(left), recurse(right)  <- Used here
 * - Post-order: recurse(left), recurse(right), swap
 * - In-order:   recurse(left), swap, recurse(right)  <- Actually visits some twice!
 *
 * Pre-order and post-order both work correctly.
 * The swap is an independent operation at each node.
 *
 * RETURN VALUE:
 * Returns the same root pointer - useful for chaining operations
 * The tree is modified IN PLACE (side effect)
 */
TreeNode* invertTreeRecursive(TreeNode* root) {
    // Base case: empty subtree needs no inversion
    if (!root) return nullptr;

    std::string indent(recursiveDepth * 2, ' ');  // Visualization indent
    std::cout << indent << "At node " << root->val << ": swap children\n";

    /*
     * std::swap uses move semantics in C++11:
     * - For pointers, it's equivalent to:
     *   TreeNode* temp = root->left;
     *   root->left = root->right;
     *   root->right = temp;
     * - Swaps the 8-byte pointer values, not the pointed-to objects
     */
    std::swap(root->left, root->right);

    /*
     * Recursive calls create new stack frames:
     * - Each frame stores: return address, root parameter, local vars
     * - Stack grows downward in memory
     * - Maximum depth = tree height (O(log n) balanced, O(n) skewed)
     */
    recursiveDepth++;
    invertTreeRecursive(root->left);   // Process left subtree (was right)
    invertTreeRecursive(root->right);  // Process right subtree (was left)
    recursiveDepth--;

    return root;  // Return same pointer - tree modified in place
}

// === ITERATIVE SOLUTION (using stack) ===

/*
 * Iterative tree inversion using explicit stack
 *
 * CONVERTING RECURSION TO ITERATION:
 *
 * The call stack in recursive version implicitly stores:
 * - Which nodes are waiting to be processed
 * - In what order they'll be processed
 *
 * We make this explicit with std::stack<TreeNode*>:
 * - Push = "schedule this node for processing"
 * - Pop = "process the next scheduled node"
 *
 * Stack (LIFO) gives us DFS behavior:
 * - We go deep before going wide
 * - Matches recursive call pattern
 *
 * Alternative: std::queue would give BFS (level-order) inversion
 * Both are correct since every node must be visited once
 *
 * MEMORY ADVANTAGE:
 * - Each stack element: 8 bytes (one pointer)
 * - Each recursive frame: 32-64 bytes (return addr, params, locals)
 * - Iterative uses ~4-8x less memory for same depth
 */
TreeNode* invertTreeIterative(TreeNode* root) {
    if (!root) return nullptr;

    std::stack<TreeNode*> s;  // Explicit stack replaces call stack
    s.push(root);  // Initialize with root node

    int step = 0;
    while (!s.empty()) {
        /*
         * Stack operations:
         * - top(): O(1) - returns reference to top element
         * - pop(): O(1) - removes top element (doesn't return it!)
         * - push(): O(1) amortized - adds element to top
         *
         * std::stack is typically implemented as std::deque adapter
         */
        TreeNode* node = s.top();
        s.pop();

        std::cout << "Step " << ++step << ": Pop node " << node->val << ", swap its children\n";

        // Same swap operation as recursive version
        std::swap(node->left, node->right);

        /*
         * Push children for later processing
         *
         * Order matters for traversal order (not for correctness):
         * - Push left first -> process right first (LIFO)
         * - Push right first -> process left first
         *
         * Either order produces correct inversion
         */
        if (node->left) {
            std::cout << "  Push left child " << node->left->val << "\n";
            s.push(node->left);
        }
        if (node->right) {
            std::cout << "  Push right child " << node->right->val << "\n";
            s.push(node->right);
        }
    }

    return root;
}

/*
 * Deep copy a tree (used to demonstrate both methods on same input)
 *
 * Post-order construction: create children before connecting to parent
 * This is tail-recursive pattern - could be optimized by compiler
 */
TreeNode* copyTree(TreeNode* root) {
    if (!root) return nullptr;
    TreeNode* node = new TreeNode(root->val);
    node->left = copyTree(root->left);
    node->right = copyTree(root->right);
    return node;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format: n\\n val1 val2 ... valn (level-order, -1 for null)\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;

    std::vector<int> vals(n);
    for (int i = 0; i < n; ++i) {
        fin >> vals[i];
    }

    TreeNode* root = buildTree(vals);
    TreeNode* root2 = copyTree(root);  // Copy for second demo

    std::cout << "=== INVERT BINARY TREE ===\n";
    std::cout << "(Both recursive AND iterative implementations shown)\n\n";

    std::cout << "Original tree:\n";
    printTree(root);

    // === RECURSIVE ===
    std::cout << "\n━━━ METHOD 1: RECURSIVE ━━━\n";
    std::cout << "Code: swap(left, right); recurse on both\n\n";
    invertTreeRecursive(root);

    std::cout << "\nInverted (recursive):\n";
    printTree(root);

    // === ITERATIVE ===
    std::cout << "\n━━━ METHOD 2: ITERATIVE (Stack) ━━━\n";
    std::cout << "Code: while stack not empty: pop, swap, push children\n\n";

    // Reset for iterative demo
    root2 = copyTree(buildTree(vals));  // Fresh copy
    invertTreeIterative(root2);

    std::cout << "\nInverted (iterative):\n";
    printTree(root2);

    std::cout << "\n=== KEY INTERVIEW POINTS ===\n";
    std::cout << "1. Both methods are O(n) time, O(h) space\n";
    std::cout << "2. Recursive uses call stack implicitly\n";
    std::cout << "3. Iterative uses explicit stack (same idea!)\n";
    std::cout << "4. Converting recursive→iterative: replace call stack with explicit stack\n";

    return 0;
}
