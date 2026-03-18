/**
 * Redundant Connection - Union-Find Cycle Detection
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * A tree with n nodes has exactly n-1 edges.
 * This graph has n edges = tree + 1 extra edge.
 * The extra edge must create a cycle.
 *
 * Using Union-Find, process edges in order:
 * - If two nodes are NOT connected: union them (edge is needed)
 * - If two nodes ARE connected: this edge creates a cycle (redundant!)
 *
 * The first edge we find that creates a cycle is the answer.
 * Since we process in order, it's automatically the "last" edge that could
 * be removed (edges before it are already part of the tree structure).
 *
 * ============================================================================
 * UNDER THE HOOD: Why This Edge is "Last"
 * ============================================================================
 * Consider cycle 1-2-3-1 with edges added in order:
 *
 *   Edge [1,2]: 1 and 2 not connected -> unite
 *   Edge [2,3]: 2 and 3 not connected -> unite
 *   Edge [3,1]: find(3)=find(1) -> ALREADY CONNECTED!
 *
 * The cycle exists, and [3,1] is the edge that "completed" it.
 * Any edge in the cycle could be removed, but [3,1] is last in input.
 *
 * Our algorithm finds this naturally: earlier edges build the tree,
 * the redundant edge is found when it tries to connect already-connected nodes.
 *
 * ============================================================================
 * UNDER THE HOOD: 1-Indexed Nodes
 * ============================================================================
 * Problem uses nodes labeled 1 to n, not 0 to n-1.
 * Options:
 *   1. Use arrays of size n+1, ignore index 0
 *   2. Subtract 1 from all node values
 *
 * We use option 1 for clarity - parent[1..n] are the actual nodes.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(n * alpha(n)) where n = number of edges
 *   - Process n edges
 *   - Each find/union is O(alpha(n)) with optimizations
 *   - alpha(n) <= 4 for all practical n (inverse Ackermann)
 *
 * Space: O(n)
 *   - Parent array: n+1 entries
 *   - Rank array: n+1 entries
 */

#include <iostream>
#include <fstream>
#include <vector>

/**
 * UnionFind - Disjoint Set Union with path compression and union by rank
 *
 * This implementation is 1-indexed to match the problem's node labels.
 */
class UnionFind {
private:
    std::vector<int> parent;
    std::vector<int> rank_;

public:
    /**
     * Constructor: Initialize n nodes (1-indexed)
     *
     * Allocate n+1 elements so parent[1..n] are valid.
     * parent[0] is unused.
     */
    explicit UnionFind(int n) : parent(n + 1), rank_(n + 1, 0) {
        for (int i = 0; i <= n; i++) {
            parent[i] = i;  // Each node is its own root
        }
    }

    /**
     * find - Get root of x's component with path compression
     *
     * PATH COMPRESSION: After finding root, update parent[x] to point
     * directly to root. This flattens the tree for future queries.
     */
    int find(int x) {
        if (parent[x] != x) {
            int root = find(parent[x]);
            if (parent[x] != root) {
                std::cout << "      Path compression: " << x << " -> " << root
                          << " (was " << parent[x] << ")\n";
            }
            parent[x] = root;  // Path compression
        }
        return parent[x];
    }

    /**
     * unite - Attempt to merge components of x and y
     *
     * Returns: true if merge happened, false if already same component
     *
     * UNION BY RANK: Attach smaller tree under larger tree.
     * This keeps trees balanced, ensuring O(log n) height.
     */
    bool unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);

        std::cout << "    find(" << x << ") = " << rootX
                  << ", find(" << y << ") = " << rootY << "\n";

        if (rootX == rootY) {
            std::cout << "    ALREADY CONNECTED! This edge creates a cycle.\n";
            return false;  // Already in same component - CYCLE!
        }

        // Union by rank
        if (rank_[rootX] < rank_[rootY]) {
            std::swap(rootX, rootY);
        }
        parent[rootY] = rootX;
        if (rank_[rootX] == rank_[rootY]) {
            rank_[rootX]++;
        }

        std::cout << "    United: parent[" << rootY << "] = " << rootX << "\n";
        return true;
    }

    /**
     * printState - Debug visualization
     */
    void printState(int n) const {
        std::cout << "    parent: [";
        for (int i = 1; i <= n; i++) {
            std::cout << parent[i];
            if (i < n) std::cout << ", ";
        }
        std::cout << "]\n";
    }
};

/**
 * findRedundantConnection - Find the edge that creates a cycle
 *
 * ALGORITHM:
 * 1. Create Union-Find for n nodes
 * 2. Process each edge in order:
 *    - If unite() returns false, nodes already connected -> CYCLE
 *    - Return this edge as the redundant one
 * 3. (Should not reach end if input is valid)
 */
std::vector<int> findRedundantConnection(std::vector<std::vector<int>>& edges) {
    int n = edges.size();  // n edges means n nodes in this problem

    UnionFind uf(n);

    std::cout << "=== PROCESSING EDGES ===\n\n";

    for (size_t i = 0; i < edges.size(); i++) {
        int a = edges[i][0];
        int b = edges[i][1];

        std::cout << "Edge " << i + 1 << ": [" << a << ", " << b << "]\n";

        if (!uf.unite(a, b)) {
            // unite() returned false: nodes already connected
            // This edge creates a cycle - it's the redundant one!
            std::cout << "\n*** REDUNDANT EDGE FOUND: [" << a << ", " << b << "] ***\n";
            return edges[i];
        }

        uf.printState(n);
        std::cout << "\n";
    }

    // Should not reach here if input is valid
    // (Problem guarantees exactly one extra edge)
    return {};
}

/**
 * printGraph - Visualize the input graph
 */
void printGraph(const std::vector<std::vector<int>>& edges) {
    std::cout << "Graph edges:\n";
    for (size_t i = 0; i < edges.size(); i++) {
        std::cout << "  " << edges[i][0] << " -- " << edges[i][1] << "\n";
    }
    std::cout << "\n";
}

/**
 * main - Parse input and run algorithm
 *
 * Input format:
 *   Line 1: n (number of edges, also number of nodes)
 *   Following n lines: a b (edge between nodes a and b)
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format: n\\n edge pairs (1-indexed)\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open file " << argv[1] << "\n";
        return 1;
    }

    int n;
    fin >> n;

    std::vector<std::vector<int>> edges(n, std::vector<int>(2));
    for (int i = 0; i < n; i++) {
        fin >> edges[i][0] >> edges[i][1];
    }

    std::cout << "=== REDUNDANT CONNECTION ===\n";
    std::cout << "Nodes: " << n << ", Edges: " << n << " (tree would have " << n-1 << ")\n\n";

    printGraph(edges);

    std::vector<int> result = findRedundantConnection(edges);

    std::cout << "\n=== FINAL RESULT ===\n";
    if (!result.empty()) {
        std::cout << "Redundant edge to remove: [" << result[0] << ", " << result[1] << "]\n";
        std::cout << "Removing this edge will make the graph a valid tree.\n";
    } else {
        std::cout << "No redundant edge found (invalid input).\n";
    }

    return 0;
}
