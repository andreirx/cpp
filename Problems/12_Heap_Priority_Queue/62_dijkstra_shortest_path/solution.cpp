/*******************************************************************************
 * PROBLEM 62: Dijkstra's Shortest Path Algorithm
 *
 * CORE INSIGHT:
 * Greedy algorithm that finds shortest paths from source to all nodes in a
 * weighted graph with NON-NEGATIVE edge weights. Uses a min-heap to always
 * process the closest unvisited node first.
 *
 * UNDER THE HOOD - Why Min-Heap:
 * Dijkstra needs to repeatedly find the unfinished node with smallest distance.
 * - Naive approach: Linear scan O(V) per extraction, total O(V^2)
 * - Min-heap: O(log V) per extraction
 * - For sparse graphs (E << V^2), heap version O((V+E) log V) wins
 * - For dense graphs (E ~ V^2), simple O(V^2) may be competitive
 *
 * RELAXATION - The Core Operation:
 * For edge (u, v) with weight w:
 *   if dist[u] + w < dist[v]:
 *       dist[v] = dist[u] + w
 *       push(dist[v], v) to heap
 *
 * "Relaxation" loosens the upper bound on path length. We discovered a shorter
 * route to v through u.
 *
 * WHY DIJKSTRA WORKS (Greedy Correctness):
 * When we pop node u with distance d from the heap:
 * - All edges have non-negative weight
 * - Any other path to u must go through some unprocessed node v
 * - v is in the heap with dist[v] >= d (heap property)
 * - Path through v costs >= dist[v] >= d
 * - So current d is optimal for u
 *
 * This breaks with negative edges: a longer path through an unprocessed node
 * might become shorter after adding a negative edge.
 *
 * STALE ENTRIES IN HEAP:
 * We may push the same node multiple times with different distances.
 * When we pop a node:
 * - If popped distance > current dist[node], it's stale (outdated)
 * - Skip it; we already found a better path
 * - Alternative: Use decrease-key (Fibonacci heap), but harder to implement
 *
 * HEAP OPERATIONS IN DIJKSTRA:
 * - push({distance, node}): O(log V)
 * - pop() top: O(log V)
 * - Total operations: At most E pushes (one per edge relaxation)
 * - Total heap work: O(E log V)
 *
 * COMPLEXITY:
 * - Time: O((V + E) log V) with binary heap
 * - Space: O(V + E) for adjacency list + O(V) for distance array + O(E) heap
 *
 * VARIATIONS:
 * - Single target: Stop when target is popped (first pop = optimal)
 * - All pairs: Run V times or use Floyd-Warshall O(V^3)
 * - Negative weights: Use Bellman-Ford O(VE) instead
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <climits>
#include <iomanip>

void printGraph(const std::vector<std::vector<std::pair<int,int>>>& adj) {
    std::cout << "Adjacency List:\n";
    for (size_t u = 0; u < adj.size(); ++u) {
        std::cout << "  " << u << " -> ";
        for (size_t i = 0; i < adj[u].size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << adj[u][i].first << "(w=" << adj[u][i].second << ")";
        }
        std::cout << "\n";
    }
}

void printDistances(const std::vector<int>& dist, const std::string& label) {
    std::cout << label << ": [";
    for (size_t i = 0; i < dist.size(); ++i) {
        if (i > 0) std::cout << ", ";
        if (dist[i] == INT_MAX) std::cout << "INF";
        else std::cout << dist[i];
    }
    std::cout << "]\n";
}

std::vector<int> dijkstra(int n, std::vector<std::vector<std::pair<int,int>>>& adj, int src) {
    std::vector<int> dist(n, INT_MAX);

    // Min-heap: {distance, node}
    // std::greater makes it a min-heap ordered by first element (distance)
    // We want smallest distance at top
    std::priority_queue<
        std::pair<int, int>,
        std::vector<std::pair<int, int>>,
        std::greater<std::pair<int, int>>
    > pq;

    dist[src] = 0;
    pq.push({0, src});

    std::cout << "\n=== DIJKSTRA'S ALGORITHM ===\n";
    std::cout << "Source: " << src << "\n\n";

    int step = 0;
    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        std::cout << "Step " << ++step << ": Pop node " << u << " with distance " << d << "\n";

        // Skip outdated entries (stale heap entries from earlier relaxations)
        if (d > dist[u]) {
            std::cout << "  -> Skipping (outdated: current dist[" << u << "] = " << dist[u] << ")\n\n";
            continue;
        }

        std::cout << "  Processing neighbors of " << u << ":\n";

        // Relaxation: Try to improve distance to each neighbor
        for (const auto& edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;

            std::cout << "    Edge " << u << " -> " << v << " (weight " << w << "): ";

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

        printDistances(dist, "  Current distances");
        std::cout << "\n";
    }

    return dist;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int n, m, src;
    fin >> n >> m >> src;

    std::vector<std::vector<std::pair<int, int>>> adj(n);

    std::cout << "=== INPUT ===\n";
    std::cout << "Nodes: " << n << ", Edges: " << m << ", Source: " << src << "\n";
    std::cout << "Edges:\n";

    for (int i = 0; i < m; ++i) {
        int u, v, w;
        fin >> u >> v >> w;
        adj[u].push_back({v, w});
        std::cout << "  " << u << " -> " << v << " (weight " << w << ")\n";
    }

    std::cout << "\n";
    printGraph(adj);

    std::vector<int> dist = dijkstra(n, adj, src);

    std::cout << "=== RESULT ===\n";
    std::cout << "Shortest distances from node " << src << ":\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "  Node " << i << ": ";
        if (dist[i] == INT_MAX) {
            std::cout << "unreachable (-1)\n";
        } else {
            std::cout << dist[i] << "\n";
        }
    }

    // Output in array format
    std::cout << "\nResult array: [";
    for (int i = 0; i < n; ++i) {
        if (i > 0) std::cout << ", ";
        if (dist[i] == INT_MAX) std::cout << "-1";
        else std::cout << dist[i];
    }
    std::cout << "]\n";

    return 0;
}
