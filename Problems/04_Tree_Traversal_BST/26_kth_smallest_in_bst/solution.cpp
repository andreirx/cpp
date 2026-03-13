/*
 * ============================================================================
 * KTH SMALLEST ELEMENT IN BST - Problem 26
 * ============================================================================
 *
 * CORE INSIGHT:
 * The BST property guarantees that inorder traversal visits nodes in sorted
 * (ascending) order. Therefore, the kth smallest element is simply the kth
 * node visited during inorder traversal.
 *
 * BST Property: left.val < node.val < right.val (recursively)
 * Inorder: left → node → right
 * Combined: visits in ascending order
 *
 * This transforms a search problem into a counting problem.
 *
 * ============================================================================
 * WHY INORDER GIVES SORTED ORDER:
 * ============================================================================
 *
 * Consider BST:      5
 *                  /   \
 *                 3     7
 *                / \   / \
 *               2   4 6   8
 *              /
 *             1
 *
 * Inorder traversal visits:
 * 1. Leftmost node first (1)
 * 2. Its parent (2)
 * 3. Continue up and right...
 *
 * Order: 1,2,3,4,5,6,7,8 (sorted!)
 *
 * Mathematical proof (by induction):
 * - Base: Single node is trivially sorted
 * - Inductive: Assume left subtree gives sorted sequence L, right gives R
 *   - All elements in L < root (BST property)
 *   - All elements in R > root (BST property)
 *   - Inorder visits L, then root, then R
 *   - Result: sorted(L) ++ [root] ++ sorted(R) = sorted sequence
 *
 * ============================================================================
 * UNDER THE HOOD - ITERATIVE INORDER STACK:
 * ============================================================================
 *
 * The iterative pattern simulates recursion:
 *
 * Recursive inorder:
 *   void inorder(node) {
 *     if (!node) return;
 *     inorder(node->left);    // Phase 1: go left
 *     visit(node);            // Phase 2: process
 *     inorder(node->right);   // Phase 3: go right
 *   }
 *
 * Iterative translation:
 *   while (curr || !stack.empty()) {
 *     while (curr) {          // Phase 1: go left, pushing
 *       stack.push(curr);
 *       curr = curr->left;
 *     }
 *     curr = stack.pop();     // Phase 2: process
 *     visit(curr);
 *     curr = curr->right;     // Phase 3: go right
 *   }
 *
 * Stack represents "pending right subtrees to process"
 * Each node is pushed when going left, popped when processed
 *
 * Stack state evolution for above BST:
 *
 * push 5,3,2,1    Stack: [5,3,2,1]    curr=null
 * pop 1, visit    Stack: [5,3,2]      curr=null (1->right)
 * pop 2, visit    Stack: [5,3]        curr=null (2->right)
 * pop 3, visit    Stack: [5]          curr=4 (3->right)
 * push 4          Stack: [5,4]        curr=null
 * pop 4, visit    Stack: [5]          curr=null
 * pop 5, visit    Stack: []           curr=7 (5->right)
 * push 7,6        Stack: [7,6]        curr=null
 * ... continues
 *
 * ============================================================================
 * EARLY TERMINATION OPTIMIZATION:
 * ============================================================================
 *
 * Naive approach: Complete inorder, return kth element
 * - Time: O(n) always
 * - Space: O(n) to store all elements
 *
 * Optimized approach: Count during traversal, stop at k
 * - Time: O(h + k) where h = height
 *   - O(h) to reach leftmost
 *   - O(k) to visit k nodes
 * - Space: O(h) for stack
 *
 * For k << n, the optimized version is significantly faster.
 * For k = 1 (minimum), we only traverse to leftmost: O(h)
 * For k = n (maximum), we traverse everything: O(n)
 *
 * ============================================================================
 * RECURSIVE VS ITERATIVE:
 * ============================================================================
 *
 * RECURSIVE with early termination:
 * - Cleaner code
 * - Uses pass-by-reference for count and result
 * - Still uses O(h) stack space
 * - Hard to truly "stop" - must check condition at each level
 *
 * ITERATIVE with counter:
 * - More explicit control flow
 * - Can literally break out of loop
 * - Same O(h) space for explicit stack
 * - Often preferred in interviews for control clarity
 *
 * ============================================================================
 * COMPLEXITY ANALYSIS:
 * ============================================================================
 *
 * Time: O(H + k)
 * - H traversal to reach smallest element
 * - k iterations to reach kth smallest
 * - Worst case: O(n) when k = n or tree is skewed
 * - Best case (balanced, k=1): O(log n)
 *
 * Space: O(H) where H = height
 * - Stack stores ancestors of current node
 * - Maximum depth reached before first visit: H
 * - Balanced tree: O(log n)
 * - Skewed tree: O(n)
 *
 * ============================================================================
 * FOLLOW-UP: FREQUENT QUERIES
 * ============================================================================
 *
 * If kth smallest is queried frequently on the same BST:
 *
 * Approach 1: Augmented BST
 * - Each node stores size of its subtree
 * - Can binary search to kth element in O(log n)
 *
 * Approach 2: Balanced BST with order statistics
 * - Use Red-Black or AVL tree
 * - O(log n) for kth smallest
 * - O(log n) for insert/delete
 *
 * Approach 3: Cache sorted array
 * - One-time O(n) traversal
 * - O(1) for any kth query
 * - O(n) extra space
 * - Invalidated on tree modification
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <queue>
#include <sstream>
#include <vector>
#include <stack>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

/*
 * ITERATIVE INORDER SOLUTION
 *
 * Uses explicit stack to simulate recursive inorder traversal.
 * Counts visited nodes and stops at kth.
 *
 * WHY ITERATIVE IS PREFERRED HERE:
 * - Can break out of loop immediately when k found
 * - No need to "propagate" early termination through recursion
 * - Clear control flow for interviewers to follow
 */
int kthSmallest(TreeNode* root, int k) {
    std::cout << "\n=== ITERATIVE INORDER ===\n";
    std::cout << "Inorder gives sorted order for BST\n";
    std::cout << "Stop at kth element\n\n";

    std::stack<TreeNode*> stk;  // Explicit stack replaces call stack
    TreeNode* curr = root;      // Current node being explored
    int count = 0;              // Number of nodes visited so far

    /*
     * Loop continues while:
     * - curr is not null (still exploring leftward), OR
     * - stack is not empty (have ancestors to backtrack to)
     *
     * These conditions ensure we visit all nodes (but we'll exit early)
     */
    while (curr || !stk.empty()) {
        /*
         * PHASE 1: Go left as far as possible
         *
         * This pushes the "path to leftmost unvisited node"
         * In BST, leftmost = smallest in current subtree
         *
         * Stack grows with each left step
         * When curr becomes null, we've reached a leaf's left child
         */
        while (curr) {
            std::cout << "Push " << curr->val << " to stack, go left\n";
            stk.push(curr);
            curr = curr->left;  // Keep going left
        }

        /*
         * PHASE 2: Process current node (pop from stack)
         *
         * After going left as far as possible:
         * - Stack top is the leftmost unvisited node
         * - Its left subtree is either empty or fully processed
         * - This is the INORDER VISIT moment
         */
        curr = stk.top();
        stk.pop();
        count++;  // This is the count-th smallest element

        std::cout << "Visit #" << count << ": " << curr->val;

        /*
         * CHECK: Have we found the kth smallest?
         *
         * If count == k, we've visited exactly k nodes in sorted order
         * The current node IS the kth smallest - return immediately
         *
         * This early exit is the key optimization
         * We don't need to visit remaining n-k nodes
         */
        if (count == k) {
            std::cout << " * Found kth smallest!\n";
            return curr->val;
        }
        std::cout << "\n";

        /*
         * PHASE 3: Move to right subtree
         *
         * After visiting a node, its right subtree comes next in inorder
         * If right is null, loop continues with stack (backtrack to ancestor)
         * If right exists, next iteration will go left from there
         */
        curr = curr->right;
    }

    // Should never reach here if k <= n
    return -1;
}

/*
 * RECURSIVE INORDER SOLUTION with early termination
 *
 * Uses pass-by-reference parameters to share state across calls:
 * - count: number of nodes visited so far
 * - result: stores answer when found
 *
 * HOW EARLY TERMINATION WORKS:
 * We check count >= k before each recursive call.
 * Once kth is found, count becomes k, and all subsequent calls return early.
 *
 * Note: This doesn't truly "break" out - it just avoids more work.
 * All active stack frames still need to unwind.
 */
void inorderRecursive(TreeNode* node, int k, int& count, int& result) {
    /*
     * Early exit conditions:
     * - null node: nothing to process
     * - count >= k: already found result, skip remaining
     */
    if (!node || count >= k) return;

    /*
     * Inorder: Left, Visit, Right
     *
     * Recurse left first - processes all smaller values
     */
    inorderRecursive(node->left, k, count, result);

    /*
     * Visit current node (only if not yet found k)
     *
     * Increment count - this node is the count-th smallest
     */
    count++;
    std::cout << "  Visit #" << count << ": " << node->val << "\n";

    if (count == k) {
        result = node->val;  // Store result (passed by reference)
        std::cout << "  * Found!\n";
        return;  // Don't process right subtree
    }

    /*
     * Recurse right - processes all larger values (still smaller than ancestors)
     */
    inorderRecursive(node->right, k, count, result);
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

    int k;
    fin >> k;

    std::cout << "=== KTH SMALLEST IN BST ===\n";
    std::cout << "K = " << k << "\n";

    int result = kthSmallest(root, k);

    std::cout << "\n=== RECURSIVE APPROACH ===\n";
    int count = 0, result2 = -1;
    inorderRecursive(root, k, count, result2);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Kth smallest: " << result << "\n";

    return 0;
}
