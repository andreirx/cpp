/**
 * Number of Connected Components - Union-Find (Disjoint Set Union)
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * Start with n components (each node is its own component).
 * Each edge either:
 *   1. Connects nodes in DIFFERENT components -> merge, count--
 *   2. Connects nodes in SAME component -> no change
 *
 * Union-Find tracks component membership efficiently:
 *   - find(x): Which component is x in?
 *   - union(x, y): Merge components of x and y
 *
 * After processing all edges, remaining count = number of components.
 *
 * ============================================================================
 * UNDER THE HOOD: Union-Find Data Structure
 * ============================================================================
 * Each node has a "parent" pointer. Follow parents to find "root".
 * Nodes with same root are in same component.
 *
 *   parent[i] = parent of node i
 *   root = node where parent[root] == root
 *
 * Example evolution:
 *
 *   Initial (n=4):
 *     parent = [0, 1, 2, 3]
 *     Each node is its own root.
 *
 *   After union(0, 1):
 *     parent = [1, 1, 2, 3]
 *     0 -> 1 (1 is root of {0,1})
 *
 *   After union(1, 2):
 *     parent = [1, 2, 2, 3]
 *     0 -> 1 -> 2 (2 is root of {0,1,2})
 *
 *   find(0): follow 0 -> 1 -> 2, return 2
 *   find(1): follow 1 -> 2, return 2
 *   Same root = same component!
 *
 * ============================================================================
 * UNDER THE HOOD: Path Compression
 * ============================================================================
 * Problem: Long chains make find() slow.
 *
 *   0 -> 1 -> 2 -> 3 -> 4 -> 5
 *   find(0) traverses entire chain: O(n)
 *
 * Solution: During find(), point all nodes directly to root.
 *
 *   After find(0) with path compression:
 *   0 -> 5
 *   1 -> 5
 *   2 -> 5
 *   3 -> 5
 *   4 -> 5
 *
 *   Now find(0) is O(1)!
 *
 * Implementation:
 *   int find(int x) {
 *       if (parent[x] != x) {
 *           parent[x] = find(parent[x]);  // Recursive flatten
 *       }
 *       return parent[x];
 *   }
 *
 * ============================================================================
 * UNDER THE HOOD: Union by Rank
 * ============================================================================
 * Problem: Without care, trees can become unbalanced.
 *
 *   union(0,1), union(1,2), union(2,3), union(3,4):
 *   Could create: 0 -> 1 -> 2 -> 3 -> 4 (linear chain)
 *
 * Solution: Always attach smaller tree under larger tree.
 *
 *   rank[i] = upper bound on height of tree rooted at i
 *
 *   union(x, y):
 *     rx = find(x), ry = find(y)
 *     if rank[rx] > rank[ry]:
 *       parent[ry] = rx    // Attach smaller under larger
 *     else if rank[rx] < rank[ry]:
 *       parent[rx] = ry
 *     else:
 *       parent[ry] = rx    // Same rank, attach either way
 *       rank[rx]++         // Tree got taller
 *
 * This guarantees tree height is O(log n) even without path compression.
 * With BOTH optimizations: O(alpha(n)) per operation, where alpha is
 * the inverse Ackermann function - essentially constant for all practical n.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(n + E * alpha(n)) where alpha(n) <= 4 for n < 10^80
 *   - Initialize parent/rank: O(n)
 *   - Process E edges: E * O(alpha(n)) = essentially O(E)
 *
 * Space: O(n)
 *   - parent array: n entries
 *   - rank array: n entries
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <utility>

/**
 * UnionFind - Disjoint Set Union data structure
 *
 * This class encapsulates the Union-Find operations with both
 * path compression and union by rank optimizations.
 */
class UnionFind {
private:
    std::vector<int> parent;  // parent[i] = parent of node i
    std::vector<int> rank_;   // rank_[i] = upper bound on tree height

public:
    /**
     * Constructor: Initialize n disjoint sets
     *
     * Each node starts as its own parent (self-loop indicates root).
     * All ranks start at 0 (single-node trees have height 0).
     */
    UnionFind(int n) : parent(n), rank_(n, 0) {
        for (int i = 0; i < n; i++) {
            parent[i] = i;  // Each node is its own root
        }
    }

    /**
     * find - Get the root (representative) of x's component
     *
     * PATH COMPRESSION: After finding root, make all nodes on the
     * path point directly to root. This flattens the tree.
     *
     * HOW IT WORKS:
     *   1. If x is root (parent[x] == x), return x
     *   2. Otherwise, recursively find root of parent
     *   3. Update parent[x] to point directly to root
     *   4. Return root
     *
     * Visual example:
     *   Before find(0): 0 -> 1 -> 2 -> 3 (3 is root)
     *   After find(0):  0 -> 3, 1 -> 3, 2 -> 3
     */
    int find(int x) {
        if (parent[x] != x) {
            std::cout << "    find(" << x << "): " << x << " -> " << parent[x];
            parent[x] = find(parent[x]);  // Path compression
            std::cout << ", compressed to -> " << parent[x] << "\n";
        }
        return parent[x];
    }

    /**
     * unite - Merge components containing x and y
     *
     * UNION BY RANK: Attach smaller tree under larger tree root.
     * This keeps trees balanced, limiting height to O(log n).
     *
     * Returns: true if merge happened, false if already same component
     *
     * HOW IT WORKS:
     *   1. Find roots of both nodes
     *   2. If same root, already connected - return false
     *   3. Attach smaller-rank tree under larger-rank tree
     *   4. If equal rank, increment the new root's rank
     *   5. Return true (successful merge)
     */
    bool unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);

        std::cout << "  unite(" << x << ", " << y << "): ";
        std::cout << "root[" << x << "]=" << rootX << ", root[" << y << "]=" << rootY;

        if (rootX == rootY) {
            std::cout << " -> SAME COMPONENT (no merge)\n";
            return false;  // Already in same component
        }

        // Union by rank: attach smaller tree under larger
        if (rank_[rootX] < rank_[rootY]) {
            parent[rootX] = rootY;
            std::cout << " -> attach " << rootX << " under " << rootY << "\n";
        } else if (rank_[rootX] > rank_[rootY]) {
            parent[rootY] = rootX;
            std::cout << " -> attach " << rootY << " under " << rootX << "\n";
        } else {
            // Equal rank: arbitrarily pick rootX as new root
            parent[rootY] = rootX;
            rank_[rootX]++;
            std::cout << " -> attach " << rootY << " under " << rootX
                      << ", rank[" << rootX << "]++ = " << rank_[rootX] << "\n";
        }

        return true;  // Successfully merged
    }

    /**
     * printState - Debug visualization of current Union-Find state
     */
    void printState() const {
        std::cout << "  parent: [";
        for (size_t i = 0; i < parent.size(); i++) {
            std::cout << parent[i];
            if (i < parent.size() - 1) std::cout << ", ";
        }
        std::cout << "]  rank: [";
        for (size_t i = 0; i < rank_.size(); i++) {
            std::cout << rank_[i];
            if (i < rank_.size() - 1) std::cout << ", ";
        }
        std::cout << "]\n";
    }
};

/**
 * countComponents - Count connected components using Union-Find
 *
 * ALGORITHM:
 * 1. Start with n components (each node isolated)
 * 2. Process each edge:
 *    - If unite() returns true, merged two components -> count--
 *    - If unite() returns false, already connected -> no change
 * 3. Return final count
 *
 * WHY THIS WORKS:
 * - Initially: n isolated nodes = n components
 * - Each successful union merges exactly 2 components into 1
 * - Final count = n - (number of successful unions)
 */
int countComponents(int n, std::vector<std::pair<int, int>>& edges) {
    UnionFind uf(n);
    int components = n;  // Start with n components

    std::cout << "=== INITIAL STATE ===\n";
    std::cout << "Components: " << components << "\n";
    uf.printState();

    std::cout << "\n=== PROCESSING EDGES ===\n";

    for (size_t i = 0; i < edges.size(); i++) {
        int a = edges[i].first;
        int b = edges[i].second;

        std::cout << "\nEdge " << i + 1 << ": (" << a << ", " << b << ")\n";

        if (uf.unite(a, b)) {
            components--;
            std::cout << "  Components reduced to: " << components << "\n";
        }

        uf.printState();
    }

    return components;
}

/**
 * main - Parse input and run algorithm
 *
 * Input format:
 *   Line 1: n (number of nodes) e (number of edges)
 *   Following e lines: a b (edge between a and b)
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format: n e\\n edge pairs\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open file " << argv[1] << "\n";
        return 1;
    }

    int n, e;
    fin >> n >> e;

    std::vector<std::pair<int, int>> edges(e);
    for (int i = 0; i < e; i++) {
        fin >> edges[i].first >> edges[i].second;
    }

    std::cout << "=== NUMBER OF CONNECTED COMPONENTS ===\n";
    std::cout << "Nodes: " << n << ", Edges: " << e << "\n\n";

    int result = countComponents(n, edges);

    std::cout << "\n=== FINAL RESULT ===\n";
    std::cout << "Number of connected components: " << result << "\n";

    // Visualize components
    std::cout << "\nComponent membership (by root):\n";
    UnionFind uf(n);
    for (const auto& edge : edges) {
        uf.unite(edge.first, edge.second);
    }
    std::cout << "  ";
    for (int i = 0; i < n; i++) {
        std::cout << "Node " << i << " -> Component " << uf.find(i) << "\n  ";
    }

    return 0;
}
