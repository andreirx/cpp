/**
 * Critical Connections in a Network - Tarjan's Bridge-Finding Algorithm
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * A bridge is an edge whose removal disconnects the graph.
 *
 * Tarjan's algorithm finds all bridges in O(V + E) using DFS with timestamps:
 *   - disc[u] = discovery time (when u was first visited)
 *   - low[u] = lowest disc time reachable from u's subtree
 *
 * Bridge condition: Edge (u,v) is a bridge if low[v] > disc[u]
 *   - This means v cannot reach u or any ancestor without edge (u,v)
 *   - v's only path to the "upper" part of graph is through (u,v)
 *
 * ============================================================================
 * UNDER THE HOOD: Discovery Time vs Low-Link
 * ============================================================================
 * Discovery Time (disc[u]):
 *   Timestamp when node u is first visited during DFS.
 *   Increases monotonically as DFS progresses.
 *
 *   Example:
 *     DFS order: 0 -> 1 -> 2 -> 3
 *     disc:      0    1    2    3
 *
 * Low-Link Value (low[u]):
 *   Minimum disc time reachable from u's subtree (including u).
 *
 *   Computed as minimum of:
 *     1. disc[u] (u itself)
 *     2. disc[v] for back edges (u,v) where v is already visited
 *     3. low[v] for tree edges (u,v) where v is child
 *
 *   Example with cycle 0-1-2-0:
 *     Node 2 has back edge to 0.
 *     low[2] = min(disc[2], disc[0]) = min(2, 0) = 0
 *     Then low[1] = min(disc[1], low[2]) = min(1, 0) = 0
 *     Then low[0] = min(disc[0], low[1]) = 0
 *
 * ============================================================================
 * UNDER THE HOOD: Why Parent Check Matters
 * ============================================================================
 * In an undirected graph, edge (u,v) appears in both directions:
 *   adj[u] contains v
 *   adj[v] contains u
 *
 * When we DFS from u to v:
 *   - v sees u in its neighbor list
 *   - But u->v and v->u is the SAME edge, not a back edge!
 *   - We must skip the parent to avoid false back edges
 *
 * Without parent check: Every edge would be counted as having a back edge,
 * and we'd incorrectly conclude no bridges exist.
 *
 * ============================================================================
 * UNDER THE HOOD: Why low[v] > disc[u] Means Bridge
 * ============================================================================
 * Consider edge (u,v) in DFS tree where u is parent of v.
 *
 * low[v] > disc[u] means:
 *   - The lowest point v can reach has disc time > disc[u]
 *   - v cannot reach u through any other path
 *   - v cannot reach any ancestor of u through back edges
 *   - Edge (u,v) is the ONLY path from v's subtree to rest of graph
 *
 * low[v] <= disc[u] means:
 *   - v (or descendant) has a back edge to u or higher
 *   - Alternative path exists
 *   - Edge (u,v) is NOT critical
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(V + E)
 *   - DFS visits each vertex exactly once
 *   - Each edge examined twice (once from each endpoint)
 *
 * Space: O(V + E)
 *   - Adjacency list: O(E)
 *   - disc, low, visited arrays: O(V)
 *   - Recursion stack: O(V) worst case
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

class BridgeFinder {
private:
    int n;                                  // Number of nodes
    std::vector<std::vector<int>> adj;      // Adjacency list
    std::vector<int> disc;                  // Discovery time
    std::vector<int> low;                   // Low-link value
    std::vector<bool> visited;              // Visited flag
    std::vector<std::vector<int>> bridges;  // Result: list of bridges
    int timer;                              // Global timestamp

    /**
     * dfs - Tarjan's DFS for bridge finding
     *
     * @param u       Current node
     * @param parent  Parent node in DFS tree (-1 for root)
     *
     * For each neighbor v of u:
     *   - If unvisited: tree edge, recurse, update low[u], check bridge
     *   - If visited and not parent: back edge, update low[u]
     *   - If visited and is parent: skip (same edge we came from)
     */
    void dfs(int u, int parent) {
        // Initialize discovery time and low-link value
        disc[u] = low[u] = timer++;
        visited[u] = true;

        std::cout << "Visit " << u << ": disc[" << u << "]=" << disc[u]
                  << ", low[" << u << "]=" << low[u] << "\n";

        for (int v : adj[u]) {
            if (!visited[v]) {
                // TREE EDGE: v is unvisited child
                std::cout << "  Tree edge: " << u << " -> " << v << "\n";

                dfs(v, u);

                // After returning, update low[u] from child's low value
                // v might have found a back edge to ancestor of u
                int oldLow = low[u];
                low[u] = std::min(low[u], low[v]);
                if (low[u] != oldLow) {
                    std::cout << "  Update low[" << u << "] = min(" << oldLow
                              << ", low[" << v << "]=" << low[v] << ") = " << low[u] << "\n";
                }

                // BRIDGE CHECK: Is (u,v) a bridge?
                // If low[v] > disc[u], v cannot reach u or ancestors
                if (low[v] > disc[u]) {
                    std::cout << "  *** BRIDGE FOUND: (" << u << ", " << v << ") ***\n";
                    std::cout << "      low[" << v << "]=" << low[v] << " > disc["
                              << u << "]=" << disc[u] << "\n";
                    bridges.push_back({u, v});
                } else {
                    std::cout << "  Edge (" << u << ", " << v << ") is NOT a bridge: low["
                              << v << "]=" << low[v] << " <= disc[" << u << "]=" << disc[u] << "\n";
                }

            } else if (v != parent) {
                // BACK EDGE: v is already visited and not parent
                // This means u can reach v (which was discovered earlier)
                std::cout << "  Back edge: " << u << " -> " << v
                          << " (disc[" << v << "]=" << disc[v] << ")\n";

                // Update low[u]: we can reach v directly
                // Note: Use disc[v], not low[v], for correctness
                int oldLow = low[u];
                low[u] = std::min(low[u], disc[v]);
                if (low[u] != oldLow) {
                    std::cout << "  Update low[" << u << "] = min(" << oldLow
                              << ", disc[" << v << "]=" << disc[v] << ") = " << low[u] << "\n";
                }

            } else {
                // v == parent: This is the edge we came from, skip it
                std::cout << "  Skip parent edge: " << u << " -> " << v << "\n";
            }
        }

        std::cout << "Return from " << u << ": final low[" << u << "]=" << low[u] << "\n\n";
    }

public:
    /**
     * Constructor: Initialize data structures
     */
    explicit BridgeFinder(int n) : n(n), adj(n), disc(n, -1), low(n, -1),
                                    visited(n, false), timer(0) {}

    /**
     * addEdge - Add undirected edge to graph
     */
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    /**
     * findBridges - Find all bridges in the graph
     *
     * Returns vector of bridges, each bridge is [u, v].
     */
    std::vector<std::vector<int>> findBridges() {
        std::cout << "=== TARJAN'S BRIDGE-FINDING ALGORITHM ===\n\n";

        // Run DFS from each unvisited node (handles disconnected graphs)
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                std::cout << "Starting DFS from node " << i << "\n";
                std::cout << "================================\n";
                dfs(i, -1);  // -1 indicates no parent (root)
            }
        }

        // Print final arrays
        std::cout << "\n=== FINAL VALUES ===\n";
        std::cout << "disc: [";
        for (int i = 0; i < n; i++) {
            std::cout << disc[i];
            if (i < n - 1) std::cout << ", ";
        }
        std::cout << "]\n";

        std::cout << "low:  [";
        for (int i = 0; i < n; i++) {
            std::cout << low[i];
            if (i < n - 1) std::cout << ", ";
        }
        std::cout << "]\n";

        return bridges;
    }
};

/**
 * main - Parse input and run algorithm
 *
 * Input format:
 *   Line 1: n (nodes) e (edges)
 *   Following e lines: a b (edge between a and b)
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format: n e\\n edge pairs (0-indexed)\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open file " << argv[1] << "\n";
        return 1;
    }

    int n, e;
    fin >> n >> e;

    BridgeFinder bf(n);

    std::cout << "=== CRITICAL CONNECTIONS (BRIDGES) ===\n";
    std::cout << "Nodes: " << n << ", Edges: " << e << "\n\n";

    std::cout << "Graph edges:\n";
    for (int i = 0; i < e; i++) {
        int a, b;
        fin >> a >> b;
        bf.addEdge(a, b);
        std::cout << "  " << a << " -- " << b << "\n";
    }
    std::cout << "\n";

    std::vector<std::vector<int>> bridges = bf.findBridges();

    std::cout << "\n=== FINAL RESULT ===\n";
    std::cout << "Number of bridges: " << bridges.size() << "\n";

    if (bridges.empty()) {
        std::cout << "No critical connections found.\n";
        std::cout << "The graph remains connected even if any single edge is removed.\n";
    } else {
        std::cout << "Critical connections (bridges):\n";
        for (const auto& bridge : bridges) {
            std::cout << "  [" << bridge[0] << ", " << bridge[1] << "]\n";
        }
        std::cout << "\nRemoving any of these edges will disconnect the network.\n";
    }

    return 0;
}
