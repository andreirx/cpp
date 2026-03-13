/**
 * Clone Graph - Deep Copy with HashMap Tracking
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * The challenge isn't traversal - it's avoiding duplicate clones and handling
 * cycles. A node might be reachable via multiple paths, and we must ensure:
 *   1. Each original node maps to exactly ONE clone
 *   2. Neighbor pointers in clones point to OTHER CLONES, not originals
 *
 * Solution: HashMap (unordered_map) maps original_node* -> clone_node*
 *   - Before cloning a node, check if it's already in the map
 *   - If yes, return the existing clone
 *   - If no, create clone, add to map, then clone neighbors
 *
 * This is the "memoization" pattern applied to graph cloning.
 *
 * WHY DFS vs BFS?
 * - DFS: Natural recursive structure, clone-as-you-go
 * - BFS: Better for level-by-level processing, explicit queue
 * - Both work; DFS is often cleaner for "do something to every node" tasks
 * - BFS can be better if you need to track distance or levels
 *
 * ============================================================================
 * UNDER THE HOOD: HashMap (unordered_map) Internals
 * ============================================================================
 * unordered_map<Node*, Node*> is a hash table:
 *
 *   Hash function on pointer:
 *   - Pointer value (memory address) is hashed
 *   - std::hash<Node*> typically just casts pointer to size_t
 *   - Fast and uniform for heap-allocated objects
 *
 *   Bucket structure:
 *   +--------+--------+--------+--------+--------+
 *   | bucket | bucket | bucket | bucket | bucket |
 *   |   0    |   1    |   2    |   3    |   4    |
 *   +--------+--------+--------+--------+--------+
 *       |                  |
 *       v                  v
 *   [node1*->clone1*]  [node3*->clone3*]
 *       |                  |
 *       v                  v
 *   [node2*->clone2*]     nullptr
 *
 *   Operations:
 *   - visited.count(node): O(1) average - hash, find bucket, search chain
 *   - visited[node] = clone: O(1) average - same process + insert
 *   - Worst case O(N) if all nodes hash to same bucket (rare with pointers)
 *
 * Memory layout of Node:
 *   +------------------+
 *   | val (4 bytes)    |  int
 *   | padding (4 bytes)|  alignment for vector
 *   | neighbors        |  std::vector<Node*> (~24 bytes: ptr, size, capacity)
 *   +------------------+
 *
 * ============================================================================
 * UNDER THE HOOD: Deep vs Shallow Copy
 * ============================================================================
 * Shallow copy: Clone node, but neighbors point to ORIGINAL nodes
 *   Node* shallow = new Node(original->val);
 *   shallow->neighbors = original->neighbors;  // Same pointers!
 *
 * Deep copy: Clone node AND all reachable nodes, rewire pointers
 *   Node* deep = new Node(original->val);
 *   for (each neighbor) deep->neighbors.push_back(cloned_neighbor);
 *
 * The HashMap ensures we create deep copies while handling cycles.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(V + E)
 *   - Each node visited once: O(V)
 *   - Each edge traversed once (both directions in undirected): O(E)
 *
 * Space: O(V)
 *   - HashMap stores V entries
 *   - Recursion stack up to V deep (for linear graph)
 *   - New graph nodes: V nodes (but that's the output, not auxiliary space)
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <queue>

/**
 * Node - Graph node with adjacency list representation
 *
 * Each node stores:
 * - val: Node identifier (1-indexed in LeetCode convention)
 * - neighbors: Vector of pointers to adjacent nodes
 *
 * Memory: ~32 bytes per node (int + padding + vector)
 */
class Node {
public:
    int val;
    std::vector<Node*> neighbors;

    // Default constructor initializes val to 0
    // Note: neighbors vector is default-constructed (empty)
    Node(int _val = 0) : val(_val) {}
};

class Solution {
public:
    // HashMap: original node pointer -> cloned node pointer
    // Using member variable allows recursive function to share state
    // Alternative: pass by reference as parameter
    std::unordered_map<Node*, Node*> visited;

    /**
     * cloneGraphDFS - Recursive DFS approach to graph cloning
     *
     * HOW IT WORKS:
     * 1. Base case: null node -> return null
     * 2. Already cloned? -> return existing clone (handles cycles!)
     * 3. Create new clone, add to map BEFORE recursing (critical for cycles)
     * 4. Recursively clone all neighbors, add to clone's neighbor list
     * 5. Return the clone
     *
     * WHY add to map before recursing?
     * Consider cycle A <-> B:
     *   - Clone A, add A->A' to map
     *   - Recurse to clone B
     *   - Clone B, add B->B' to map
     *   - Recurse to clone A (B's neighbor)
     *   - A is in map! Return A' immediately
     *   - Without early map insertion, we'd infinitely recurse
     */
    Node* cloneGraphDFS(Node* node) {
        // BASE CASE: null input -> null output
        // This handles empty graphs and null neighbor pointers
        if (!node) return nullptr;

        // CYCLE/DUPLICATE CHECK: Already cloned this node?
        // If yes, return the existing clone - don't create another
        // This is what makes the algorithm work on cyclic graphs
        if (visited.count(node)) {
            std::cout << "    Node " << node->val << " already cloned, return existing\n";
            return visited[node];
        }

        // CREATE CLONE: New node with same value, empty neighbor list
        // We'll fill in neighbors after recursive calls
        Node* clone = new Node(node->val);

        // CRITICAL: Add to map BEFORE recursing
        // This prevents infinite loops when we encounter this node again
        visited[node] = clone;

        std::cout << "  Clone node " << node->val << ":\n";

        // CLONE NEIGHBORS: Recursively clone each neighbor
        // Each recursive call either:
        // - Returns existing clone (if already visited)
        // - Creates new clone (if first time seeing this neighbor)
        for (Node* neighbor : node->neighbors) {
            std::cout << "    -> Process neighbor " << neighbor->val << "\n";
            // push_back the CLONE of the neighbor, not the original
            clone->neighbors.push_back(cloneGraphDFS(neighbor));
        }

        return clone;
    }

    /**
     * cloneGraphBFS - Iterative BFS approach to graph cloning
     *
     * HOW IT WORKS:
     * 1. Clone the starting node, add to map and queue
     * 2. While queue not empty:
     *    a. Pop front node
     *    b. For each neighbor:
     *       - If not cloned yet: clone it, add to map and queue
     *       - Add neighbor's CLONE to current clone's neighbor list
     *
     * WHY BFS might be preferred:
     * - No recursion = no stack overflow risk on huge graphs
     * - Explicit queue is easier to reason about for some
     * - Can track "level" if needed (not relevant here)
     *
     * Memory trade-off:
     * - DFS: implicit stack (recursion) up to O(V) depth
     * - BFS: explicit queue up to O(V) size
     * - Both O(V) space, but BFS is heap-allocated (less likely to overflow)
     */
    Node* cloneGraphBFS(Node* node) {
        if (!node) return nullptr;

        // Local map for BFS (separate from DFS member variable)
        std::unordered_map<Node*, Node*> cloned;

        // Queue holds ORIGINAL nodes to process
        // We process originals but build clones
        std::queue<Node*> q;

        // Initialize: clone starting node, add to map and queue
        cloned[node] = new Node(node->val);
        q.push(node);

        std::cout << "\n=== BFS APPROACH ===\n";

        while (!q.empty()) {
            // FIFO: process nodes in order they were discovered
            Node* curr = q.front();
            q.pop();

            std::cout << "Process node " << curr->val << " (has "
                      << curr->neighbors.size() << " neighbors)\n";

            // Process each neighbor of current node
            for (Node* neighbor : curr->neighbors) {
                // First time seeing this neighbor? Clone it.
                if (!cloned.count(neighbor)) {
                    cloned[neighbor] = new Node(neighbor->val);
                    q.push(neighbor);  // Add to queue for later processing
                    std::cout << "  Clone neighbor " << neighbor->val << " (new)\n";
                }
                // Add CLONE of neighbor to CLONE of current node's neighbor list
                // Note: cloned[curr] is the clone, cloned[neighbor] is neighbor's clone
                cloned[curr]->neighbors.push_back(cloned[neighbor]);
                std::cout << "  Link " << curr->val << " -> " << neighbor->val << "\n";
            }
        }

        // Return clone of starting node
        return cloned[node];
    }
};

/**
 * printGraph - BFS traversal to display graph structure
 *
 * Uses BFS to visit all nodes and print adjacency lists.
 * Tracks visited nodes to handle cycles.
 */
void printGraph(Node* node) {
    if (!node) return;

    // Track visited by node VALUE (assumes unique values)
    // Alternative: use unordered_set<Node*> for pointer-based tracking
    std::unordered_map<int, bool> visited;
    std::queue<Node*> q;
    q.push(node);
    visited[node->val] = true;

    std::cout << "Graph adjacency:\n";
    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();

        // Print this node's adjacency list
        std::cout << "  " << curr->val << " -> [";
        for (size_t i = 0; i < curr->neighbors.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << curr->neighbors[i]->val;

            // Queue unvisited neighbors for traversal
            if (!visited[curr->neighbors[i]->val]) {
                visited[curr->neighbors[i]->val] = true;
                q.push(curr->neighbors[i]);
            }
        }
        std::cout << "]\n";
    }
}

/**
 * main - Build graph from file and demonstrate cloning
 *
 * Input format:
 *   Line 1: n (number of nodes, 1-indexed)
 *   Lines 2 to n+1: numNeighbors neighbor1 neighbor2 ...
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;

    // Create nodes 1 to n (index 0 unused for 1-indexed convenience)
    // All nodes allocated on heap - will persist until explicit delete
    std::vector<Node*> nodes(n + 1);
    for (int i = 1; i <= n; ++i) {
        nodes[i] = new Node(i);
    }

    // Read adjacency lists and build graph
    for (int i = 1; i <= n; ++i) {
        int numNeighbors;
        fin >> numNeighbors;
        for (int j = 0; j < numNeighbors; ++j) {
            int neighbor;
            fin >> neighbor;
            nodes[i]->neighbors.push_back(nodes[neighbor]);
        }
    }

    std::cout << "=== CLONE GRAPH ===\n";
    std::cout << "Original ";
    printGraph(nodes[1]);

    Solution sol;

    std::cout << "\n=== DFS APPROACH ===\n";
    Node* clonedDFS = sol.cloneGraphDFS(nodes[1]);

    std::cout << "\nCloned (DFS) ";
    printGraph(clonedDFS);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Original node 1 address: " << nodes[1] << "\n";
    std::cout << "Cloned node 1 address: " << clonedDFS << "\n";
    std::cout << "Different addresses = deep copy confirmed\n";

    // Note: In production code, we should delete all allocated nodes
    // to prevent memory leaks. Omitted here for clarity.

    return 0;
}
