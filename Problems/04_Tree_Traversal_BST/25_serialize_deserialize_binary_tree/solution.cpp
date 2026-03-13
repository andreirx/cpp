/*
 * ============================================================================
 * SERIALIZE AND DESERIALIZE BINARY TREE - Problem 25
 * ============================================================================
 *
 * CORE INSIGHT:
 * To fully reconstruct a binary tree, we need:
 * 1. Node values in a specific traversal order
 * 2. Information about tree structure (where nulls are)
 *
 * Preorder traversal with explicit null markers is sufficient because:
 * - Preorder visits root first, then recursively left and right
 * - Null markers indicate absence of children
 * - Together, they uniquely define tree structure
 *
 * ============================================================================
 * WHY PREORDER WITH NULLS WORKS:
 * ============================================================================
 *
 * Consider tree:    1
 *                 /   \
 *                2     3
 *                     / \
 *                    4   5
 *
 * Preorder with nulls: "1,2,null,null,3,4,null,null,5,null,null"
 *
 * Deserialization process:
 * Token "1" → create node 1
 *   Token "2" → create node 2 as left child of 1
 *     Token "null" → 2's left child is null
 *     Token "null" → 2's right child is null
 *   Token "3" → create node 3 as right child of 1
 *     Token "4" → create node 4 as left child of 3
 *       Token "null" → 4's left child is null
 *       Token "null" → 4's right child is null
 *     Token "5" → create node 5 as right child of 3
 *       Token "null" → 5's left child is null
 *       Token "null" → 5's right child is null
 *
 * The recursive nature of preorder matches tree structure naturally.
 * Each non-null token creates a node, then processes its two children.
 *
 * ============================================================================
 * ALTERNATIVE: LEVEL ORDER WITH NULLS
 * ============================================================================
 *
 * Level order: "1,2,3,null,null,4,5,null,null,null,null"
 *
 * Also works but:
 * - Requires queue-based reconstruction
 * - More complex index tracking
 * - Harder to implement correctly
 *
 * Preorder is preferred for interviews:
 * - Simpler recursive implementation
 * - Natural correspondence between serialization and deserialization
 *
 * ============================================================================
 * UNDER THE HOOD - STRING BUILDING:
 * ============================================================================
 *
 * std::string concatenation with += operator:
 * - Each += may reallocate if capacity exceeded
 * - Amortized O(1) per append (doubling strategy)
 * - Total: O(n) for n characters
 *
 * Alternative: std::stringstream
 * - Stream interface for building strings
 * - Often more efficient for many small writes
 * - But adds complexity
 *
 * For interview: direct string concatenation is acceptable and clear.
 *
 * TOKEN PARSING:
 * - Using comma delimiter
 * - std::getline with custom delimiter
 * - Queue for consuming tokens in order
 *
 * ============================================================================
 * RECURSION PATTERN IN DESERIALIZATION:
 * ============================================================================
 *
 * The queue of tokens is shared across all recursive calls.
 * Each call consumes tokens from the front.
 *
 * Token consumption order matches serialization order:
 * - deserializeHelper() pops token for current node
 * - Recurses for left child (pops tokens for entire left subtree)
 * - Recurses for right child (pops tokens for entire right subtree)
 * - Returns node with children attached
 *
 * This works because:
 * - Preorder: root → left subtree → right subtree
 * - Token queue has same order: root, left subtree tokens, right subtree tokens
 *
 * ============================================================================
 * COMPLEXITY ANALYSIS:
 * ============================================================================
 *
 * Serialization:
 * - Time: O(n) - visit each node once
 * - Space: O(n) - output string size
 * - Plus O(h) for recursion stack
 *
 * Deserialization:
 * - Time: O(n) - process each token once
 * - Space: O(n) - queue of tokens
 * - Plus O(h) for recursion stack
 *
 * ============================================================================
 * EDGE CASES TO CONSIDER:
 * ============================================================================
 *
 * 1. Empty tree → "null" or empty string
 * 2. Single node → "1,null,null"
 * 3. Skewed tree → many nulls (e.g., right-only: "1,null,2,null,3,null,null")
 * 4. Negative values → handle minus sign in parsing
 * 5. Values with multiple digits → already handled by string conversion
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <queue>
#include <sstream>
#include <string>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Codec {
public:
    /*
     * SERIALIZE: Tree → String
     *
     * Traversal: Preorder (root, left, right)
     * Format: comma-separated values, "null" for nullptr
     *
     * The result string uniquely encodes tree structure
     */
    std::string serialize(TreeNode* root) {
        std::cout << "\n=== SERIALIZE (Preorder) ===\n";
        std::string result;
        serializeHelper(root, result, 0);
        return result;
    }

    /*
     * Recursive serialization helper
     *
     * HOW RECURSION WORKS:
     * 1. Process current node (append to string)
     * 2. Recursively process left subtree
     * 3. Recursively process right subtree
     *
     * The string 's' is passed by reference - all recursive calls
     * append to the SAME string object, building result in preorder.
     *
     * Stack frame contents:
     * - node: TreeNode* (8 bytes)
     * - s: std::string& (8 bytes - reference is a pointer internally)
     * - depth: int (4 bytes)
     * - indent: std::string (24+ bytes for small string optimization)
     */
    void serializeHelper(TreeNode* node, std::string& s, int depth) {
        std::string indent(depth * 2, ' ');

        /*
         * Base case: null node
         * Append "null," to mark absence of node
         * This is crucial for reconstruction - tells us where children don't exist
         */
        if (!node) {
            s += "null,";
            std::cout << indent << "null\n";
            return;  // Don't recurse further (null has no children)
        }

        /*
         * Process current node
         * std::to_string converts int to string representation
         * Handles negative numbers correctly
         */
        std::cout << indent << node->val << "\n";
        s += std::to_string(node->val) + ",";

        /*
         * Recurse on children
         * Order matters: left then right (preorder invariant)
         *
         * After these calls complete, 's' contains:
         * - This node's value
         * - Entire left subtree (recursively serialized)
         * - Entire right subtree (recursively serialized)
         */
        serializeHelper(node->left, s, depth + 1);
        serializeHelper(node->right, s, depth + 1);
    }

    /*
     * DESERIALIZE: String → Tree
     *
     * Parse the serialized string and reconstruct tree
     * Uses queue for ordered token consumption
     */
    TreeNode* deserialize(const std::string& data) {
        std::cout << "\n=== DESERIALIZE ===\n";
        std::cout << "Data: " << data << "\n\n";

        /*
         * Parse string into queue of tokens
         *
         * std::queue ensures FIFO access - tokens consumed in order
         * This matches preorder: first token is root, then left subtree tokens, etc.
         */
        std::queue<std::string> tokens;
        std::stringstream ss(data);
        std::string token;

        /*
         * std::getline with ',' delimiter
         * Splits "1,2,null,null,3" into ["1", "2", "null", "null", "3"]
         */
        while (std::getline(ss, token, ',')) {
            if (!token.empty()) tokens.push(token);
        }

        return deserializeHelper(tokens, 0);
    }

    /*
     * Recursive deserialization helper
     *
     * HOW RECURSION RECONSTRUCTS THE TREE:
     *
     * Token queue state corresponds to remaining tree to build.
     * Each call:
     * 1. Pops front token (this node's value or "null")
     * 2. If "null", returns nullptr (leaf boundary)
     * 3. Otherwise, creates node and recurses for children
     *
     * The queue is passed by reference - all recursive calls
     * consume from the SAME queue, ensuring correct order.
     *
     * KEY INSIGHT:
     * After deserializeHelper(left) returns, the queue front
     * is positioned at the first token of right subtree.
     * This is because left subtree consumed exactly its tokens.
     */
    TreeNode* deserializeHelper(std::queue<std::string>& tokens, int depth) {
        if (tokens.empty()) return nullptr;

        std::string indent(depth * 2, ' ');

        /*
         * Consume next token from queue
         * front() + pop() pattern (pop doesn't return value)
         */
        std::string val = tokens.front();
        tokens.pop();

        std::cout << indent << "Token: " << val;

        /*
         * Check for null marker
         * This indicates absence of node at this position
         */
        if (val == "null") {
            std::cout << " -> nullptr\n";
            return nullptr;  // No node here, no children to process
        }

        /*
         * Create node with parsed value
         * std::stoi converts string to int (handles negative numbers)
         */
        std::cout << " -> create node\n";
        TreeNode* node = new TreeNode(std::stoi(val));

        /*
         * Recursively build children
         *
         * Order matches serialization: left then right
         *
         * After left child call:
         * - node->left points to reconstructed left subtree (or nullptr)
         * - Queue has consumed all left subtree tokens
         * - Queue front is now first token of right subtree
         *
         * After right child call:
         * - node->right points to reconstructed right subtree (or nullptr)
         * - Queue has consumed all right subtree tokens
         * - Queue front is parent's next sibling (or empty)
         */
        std::cout << indent << "  Left:\n";
        node->left = deserializeHelper(tokens, depth + 2);

        std::cout << indent << "  Right:\n";
        node->right = deserializeHelper(tokens, depth + 2);

        return node;  // Return fully constructed subtree
    }
};

/*
 * Print tree in level order for verification
 * Includes null markers to show full structure
 */
void printTree(TreeNode* root) {
    if (!root) return;

    std::queue<TreeNode*> q;
    q.push(root);

    std::cout << "Level order: ";
    while (!q.empty()) {
        TreeNode* node = q.front();
        q.pop();

        if (node) {
            std::cout << node->val << " ";
            q.push(node->left);   // May push nullptr
            q.push(node->right);  // May push nullptr
        } else {
            std::cout << "null ";
        }
    }
    std::cout << "\n";
}

/*
 * Build tree from level-order input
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

    std::cout << "=== SERIALIZE/DESERIALIZE BINARY TREE ===\n";
    std::cout << "Original tree: ";
    printTree(root);

    Codec codec;

    std::string serialized = codec.serialize(root);
    std::cout << "\nSerialized: " << serialized << "\n";

    TreeNode* deserialized = codec.deserialize(serialized);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Deserialized tree: ";
    printTree(deserialized);

    return 0;
}
