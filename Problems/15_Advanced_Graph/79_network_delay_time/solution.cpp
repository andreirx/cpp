/*******************************************************************************
 * PROBLEM 79: Network Delay Time (LeetCode 743)
 *
 * CORE INSIGHT:
 * Single-source shortest path problem. Run Dijkstra from source k, then return
 * the maximum distance to any node. This represents the time until the LAST
 * node receives the signal. If any node is unreachable, return -1.
 *
 * UNDER THE HOOD - Why Max of Shortest Paths:
 * Signal propagates in parallel along all paths simultaneously:
 * - Node v receives signal at time = shortest_path(k, v)
 * - ALL nodes have received = max over all shortest paths
 * - Any unreachable node = system never fully propagates = -1
 *
 * DIJKSTRA RECAP:
 * 1. Initialize dist[source] = 0, all others = infinity
 * 2. Use min-heap ordered by distance
 * 3. Always process the node with smallest known distance
 * 4. For each neighbor, relax: if new path shorter, update and push
 * 5. Skip outdated heap entries (distance > current best)
 *
 * WHY DIJKSTRA WORKS HERE:
 * - All edge weights are non-negative (0 <= wi <= 100)
 * - Greedy property holds: when we pop a node, its distance is final
 * - No need for Bellman-Ford since no negative edges
 *
 * COMPLEXITY:
 * - Time: O((V + E) log V) where V = n, E = times.length
 * - Space: O(V + E) for adjacency list and distance array
 *
 * 1-INDEXED NODES:
 * Problem uses nodes 1..n, not 0..n-1. We allocate arrays of size n+1
 * and ignore index 0.
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <climits>
#include <sstream>
#include <algorithm>

// Helper to print adjacency list
void printGraph(const std::vector<std::vector<std::pair<int,int>>>& adj) {
    std::cout << "Adjacency List:\n";
    for (size_t u = 1; u < adj.size(); ++u) {
        std::cout << "  " << u << " -> ";
        for (size_t i = 0; i < adj[u].size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << adj[u][i].first << "(t=" << adj[u][i].second << ")";
        }
        if (adj[u].empty()) std::cout << "(none)";
        std::cout << "\n";
    }
}

// Helper to print distance array (1-indexed)
void printDistances(const std::vector<int>& dist, int n, const std::string& label) {
    std::cout << label << ": [";
    for (int i = 1; i <= n; ++i) {
        if (i > 1) std::cout << ", ";
        if (dist[i] == INT_MAX) std::cout << "INF";
        else std::cout << dist[i];
    }
    std::cout << "]\n";
}

/**
 * networkDelayTime - Compute time for signal to reach all nodes
 *
 * @param times: Edge list where times[i] = {u, v, w} means edge u->v with weight w
 * @param n: Number of nodes (1 to n)
 * @param k: Source node
 * @return: Minimum time for all nodes to receive signal, or -1 if impossible
 */
int networkDelayTime(const std::vector<std::vector<int>>& times, int n, int k) {
    // Build adjacency list (1-indexed, so size n+1)
    // adj[u] contains pairs {v, weight} for edge u -> v
    std::vector<std::vector<std::pair<int,int>>> adj(n + 1);

    for (const auto& t : times) {
        int u = t[0];
        int v = t[1];
        int w = t[2];
        adj[u].push_back({v, w});
    }

    std::cout << "\n";
    printGraph(adj);

    // Distance array: dist[i] = shortest time from k to node i
    // Initialize all to infinity except source
    std::vector<int> dist(n + 1, INT_MAX);

    // Min-heap: {distance, node}
    // std::greater makes smallest distance come out first
    std::priority_queue<
        std::pair<int, int>,
        std::vector<std::pair<int, int>>,
        std::greater<std::pair<int, int>>
    > pq;

    // Start from source node k
    dist[k] = 0;
    pq.push({0, k});

    std::cout << "\n=== DIJKSTRA'S ALGORITHM ===\n";
    std::cout << "Source node: " << k << "\n\n";

    int step = 0;
    while (!pq.empty()) {
        // Extract node with minimum distance
        int d = pq.top().first;   // Current distance to u
        int u = pq.top().second;  // Current node
        pq.pop();

        std::cout << "Step " << ++step << ": Pop node " << u << " with distance " << d << "\n";

        // Skip outdated entries
        // This happens when we pushed multiple entries for same node
        // (because we push new entries instead of decrease-key)
        if (d > dist[u]) {
            std::cout << "  -> Skipping (outdated: current dist[" << u << "] = " << dist[u] << ")\n\n";
            continue;
        }

        std::cout << "  Processing neighbors of " << u << ":\n";

        if (adj[u].empty()) {
            std::cout << "    (no outgoing edges)\n";
        }

        // Relaxation: try to improve path to each neighbor
        for (const auto& edge : adj[u]) {
            int v = edge.first;   // Neighbor
            int w = edge.second;  // Edge weight (travel time)

            std::cout << "    Edge " << u << " -> " << v << " (time " << w << "): ";

            // Can we reach v faster through u?
            if (dist[u] + w < dist[v]) {
                int oldDist = dist[v];
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});

                if (oldDist == INT_MAX) {
                    std::cout << "RELAXED (INF -> " << dist[v] << ")\n";
                } else {
                    std::cout << "RELAXED (" << oldDist << " -> " << dist[v] << ")\n";
                }
            } else {
                std::cout << "no improvement (dist[" << v << "] = ";
                if (dist[v] == INT_MAX) std::cout << "INF";
                else std::cout << dist[v];
                std::cout << ")\n";
            }
        }

        printDistances(dist, n, "  Current distances");
        std::cout << "\n";
    }

    // Find maximum distance (the last node to receive signal)
    // Also check if all nodes are reachable
    int maxDist = 0;
    int farthestNode = k;

    for (int i = 1; i <= n; ++i) {
        if (dist[i] == INT_MAX) {
            // Node i is unreachable from source k
            std::cout << "Node " << i << " is UNREACHABLE from source " << k << "\n";
            return -1;
        }
        if (dist[i] > maxDist) {
            maxDist = dist[i];
            farthestNode = i;
        }
    }

    std::cout << "All nodes reachable!\n";
    std::cout << "Farthest node: " << farthestNode << " at distance " << maxDist << "\n";

    return maxDist;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open file " << argv[1] << "\n";
        return 1;
    }

    // Input format:
    // Line 1: n k (number of nodes, source node)
    // Line 2: m (number of edges)
    // Next m lines: u v w (edge from u to v with weight w)

    int n, k;
    fin >> n >> k;

    int m;
    fin >> m;

    std::vector<std::vector<int>> times(m, std::vector<int>(3));

    std::cout << "=== INPUT ===\n";
    std::cout << "Nodes: " << n << ", Source: " << k << ", Edges: " << m << "\n";
    std::cout << "Edge list:\n";

    for (int i = 0; i < m; ++i) {
        fin >> times[i][0] >> times[i][1] >> times[i][2];
        std::cout << "  " << times[i][0] << " -> " << times[i][1]
                  << " (time " << times[i][2] << ")\n";
    }

    int result = networkDelayTime(times, n, k);

    std::cout << "\n=== RESULT ===\n";
    if (result == -1) {
        std::cout << "Network delay time: -1 (not all nodes reachable)\n";
    } else {
        std::cout << "Network delay time: " << result << "\n";
    }

    return 0;
}
