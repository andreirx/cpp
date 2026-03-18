/**
 * Min Cost to Connect All Points - Kruskal's MST
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * n points on a 2D plane, cost = Manhattan distance between points.
 * Connect all points with minimum total cost.
 *
 * This is Minimum Spanning Tree on a complete graph.
 * Every pair of points has an edge. We need to pick n-1 edges that:
 *   1. Connect all points (spanning)
 *   2. Have minimum total weight (minimum)
 *   3. Form no cycles (tree)
 *
 * ============================================================================
 * KRUSKAL'S ALGORITHM
 * ============================================================================
 * 1. Generate all n*(n-1)/2 edges with Manhattan distances
 * 2. Sort edges by weight (ascending)
 * 3. For each edge (lightest first):
 *    - If endpoints in different components -> add edge, merge components
 *    - If same component -> skip (would create cycle)
 * 4. Stop when n-1 edges added
 *
 * WHY IT WORKS (Cut Property):
 * For any cut of the graph, the minimum weight crossing edge is in some MST.
 * When Kruskal's picks the cheapest edge connecting two components, that edge
 * crosses the cut between those components and is the cheapest such edge.
 * The cut property guarantees it belongs to an MST.
 *
 * ============================================================================
 * UNION-FIND AS KRUSKAL'S ENGINE
 * ============================================================================
 * Kruskal's needs two operations:
 *   - "Are u and v in the same component?" -> find(u) == find(v)
 *   - "Merge the components of u and v"    -> unite(u, v)
 *
 * Union-Find with path compression + union by rank gives both in O(alpha(n)),
 * which is effectively constant.
 *
 * This is the same Union-Find used in Problem 86 (Redundant Connection),
 * but here we're building the MST rather than detecting a cycle.
 *
 * ============================================================================
 * CONNECTION TO PROBLEM 81 (Path with Minimum Effort)
 * ============================================================================
 * Graph theory result: the minimax path between any two nodes lies on the MST.
 *
 * Problem 81's Kruskal's approach: sort edges, add until source-dest connected.
 * The last edge's weight = minimax answer.
 *
 * This problem: sort edges, add until ALL nodes connected.
 * The sum of all added edges' weights = MST cost.
 *
 * Same skeleton. Different stopping condition. Different extraction.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time:  O(n^2 log n)
 *   - Generate edges: O(n^2)
 *   - Sort: O(n^2 log n)   <-- dominates
 *   - Union-Find ops: O(n^2 * alpha(n)) ~ O(n^2)
 *
 * Space: O(n^2) for edge list
 *
 * NOTE: Prim's with adjacency matrix scan (no heap) achieves O(n^2) on this
 * complete graph, avoiding the sort entirely. Kruskal's is used here for its
 * pedagogical value and its connection to Problem 81 and Problem 86.
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <tuple>
#include <cstdlib>

/**
 * UnionFind - Disjoint Set Union with path compression and union by rank
 *
 * 0-indexed (unlike Problem 86 which is 1-indexed, matching each problem's
 * node labeling convention).
 */
class UnionFind {
private:
    std::vector<int> parent;
    std::vector<int> rank_;
    int components;

public:
    explicit UnionFind(int n) : parent(n), rank_(n, 0), components(n) {
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    /**
     * find - Get root with path compression (iterative two-pass)
     *
     * Iterative version avoids stack overflow on deep trees.
     * Path halving: parent[x] = parent[parent[x]] during traversal.
     */
    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];  // path halving
            x = parent[x];
        }
        return x;
    }

    /**
     * unite - Merge components. Returns true if merge happened.
     *
     * Union by rank keeps trees balanced.
     * Tracks component count for early termination.
     */
    bool unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);

        if (rootX == rootY) return false;

        if (rank_[rootX] < rank_[rootY]) {
            std::swap(rootX, rootY);
        }
        parent[rootY] = rootX;
        if (rank_[rootX] == rank_[rootY]) {
            rank_[rootX]++;
        }
        components--;
        return true;
    }

    int getComponents() const { return components; }

    void printState(int n) const {
        std::cout << "    Components: " << components << "  parent: [";
        for (int i = 0; i < n; i++) {
            std::cout << parent[i];
            if (i < n - 1) std::cout << ", ";
        }
        std::cout << "]\n";
    }
};

/**
 * minCostConnectPoints - Find MST cost using Kruskal's
 *
 * ALGORITHM:
 * 1. Generate all edges (complete graph: n*(n-1)/2 edges)
 * 2. Sort by Manhattan distance
 * 3. Greedily add cheapest non-cycle-creating edge
 * 4. Stop when n-1 edges added (MST complete)
 */
int minCostConnectPoints(std::vector<std::vector<int>>& points) {
    int n = points.size();
    if (n <= 1) return 0;

    // --- Phase 1: Generate all edges ---
    // Edge = (weight, point_i, point_j)
    std::vector<std::tuple<int, int, int>> edges;
    edges.reserve(n * (n - 1) / 2);

    std::cout << "=== GENERATING EDGES ===\n";
    std::cout << "Points: " << n << ", Edges: " << n * (n - 1) / 2 << "\n\n";

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int dist = std::abs(points[i][0] - points[j][0])
                     + std::abs(points[i][1] - points[j][1]);
            edges.push_back(std::make_tuple(dist, i, j));
        }
    }

    // --- Phase 2: Sort edges by weight ---
    std::sort(edges.begin(), edges.end());

    std::cout << "Sorted edges:\n";
    for (size_t i = 0; i < edges.size(); i++) {
        std::cout << "  w=" << std::get<0>(edges[i])
                  << "  (" << std::get<1>(edges[i])
                  << "," << std::get<2>(edges[i]) << ")\n";
    }
    std::cout << "\n";

    // --- Phase 3: Kruskal's greedy selection ---
    UnionFind uf(n);
    int totalCost = 0;
    int edgesUsed = 0;

    std::cout << "=== KRUSKAL'S ALGORITHM ===\n\n";

    for (size_t i = 0; i < edges.size(); i++) {
        int w = std::get<0>(edges[i]);
        int u = std::get<1>(edges[i]);
        int v = std::get<2>(edges[i]);

        std::cout << "Edge (" << u << "," << v << ") weight " << w << ": ";

        if (uf.unite(u, v)) {
            totalCost += w;
            edgesUsed++;
            std::cout << "ADDED (edge " << edgesUsed << "/" << n - 1
                      << ", running cost=" << totalCost << ")\n";
            uf.printState(n);

            if (edgesUsed == n - 1) {
                std::cout << "\n    MST complete! All " << n << " points connected.\n";
                break;
            }
        } else {
            std::cout << "SKIPPED (would create cycle)\n";
        }
        std::cout << "\n";
    }

    return totalCost;
}

/**
 * main - Parse input and run Kruskal's MST
 *
 * Input format:
 *   Line 1: n (number of points)
 *   Following n lines: x y (coordinates of each point)
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format: n\\n x y pairs\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open file " << argv[1] << "\n";
        return 1;
    }

    int n;
    fin >> n;

    std::vector<std::vector<int>> points(n, std::vector<int>(2));
    for (int i = 0; i < n; i++) {
        fin >> points[i][0] >> points[i][1];
    }

    std::cout << "=== MIN COST TO CONNECT ALL POINTS ===\n";
    std::cout << "Points:\n";
    for (int i = 0; i < n; i++) {
        std::cout << "  " << i << ": (" << points[i][0]
                  << ", " << points[i][1] << ")\n";
    }
    std::cout << "\n";

    int result = minCostConnectPoints(points);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Minimum cost to connect all points: " << result << "\n";

    return 0;
}
