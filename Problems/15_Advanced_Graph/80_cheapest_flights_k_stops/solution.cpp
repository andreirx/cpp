/*******************************************************************************
 * PROBLEM 80: Cheapest Flights Within K Stops (LeetCode 787)
 *
 * CORE INSIGHT:
 * Bellman-Ford with exactly K+1 iterations. Each Bellman-Ford iteration adds
 * one more edge to potential paths. K stops = K+1 edges (src to dst through
 * K intermediate cities).
 *
 * WHY NOT DIJKSTRA:
 * Standard Dijkstra greedily commits to minimum cost paths. But here, a MORE
 * EXPENSIVE path with FEWER STOPS might be required. Dijkstra doesn't track
 * edge count, so it can't handle the stop constraint.
 *
 * UNDER THE HOOD - Bellman-Ford Iteration Property:
 * After iteration i, we have computed shortest paths using at most i+1 edges.
 * - Iteration 0: Paths with 1 edge (direct flights)
 * - Iteration 1: Paths with at most 2 edges (1 stop)
 * - Iteration k: Paths with at most k+1 edges (k stops)
 *
 * CRITICAL: TEMP ARRAY ISOLATION
 * We must use a temporary array and only read from the previous iteration's
 * values. Otherwise, we might use an update from the SAME iteration, which
 * means we're adding 2+ edges in one iteration, violating the edge count.
 *
 * COMPLEXITY:
 * - Time: O(K * E) - K+1 iterations, each processes E edges
 * - Space: O(V) - distance array
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <climits>
#include <algorithm>

// Helper to print distance array
void printDistances(const std::vector<int>& dist, const std::string& label) {
    std::cout << label << ": [";
    for (size_t i = 0; i < dist.size(); ++i) {
        if (i > 0) std::cout << ", ";
        if (dist[i] == INT_MAX) std::cout << "INF";
        else std::cout << dist[i];
    }
    std::cout << "]\n";
}

/**
 * findCheapestPrice - Find cheapest route with at most K stops
 *
 * @param n: Number of cities (0-indexed)
 * @param flights: Edge list where flights[i] = {from, to, price}
 * @param src: Source city
 * @param dst: Destination city
 * @param k: Maximum number of intermediate stops
 * @return: Minimum cost, or -1 if no valid route
 */
int findCheapestPrice(int n, const std::vector<std::vector<int>>& flights,
                      int src, int dst, int k) {
    // dist[i] = minimum cost to reach city i within current edge limit
    std::vector<int> dist(n, INT_MAX);
    dist[src] = 0;

    std::cout << "\n=== BELLMAN-FORD WITH K+1 ITERATIONS ===\n";
    std::cout << "K stops = " << k << " -> " << (k + 1) << " edges max\n\n";

    printDistances(dist, "Initial distances");
    std::cout << "\n";

    // K stops means at most K+1 edges
    // Run exactly K+1 iterations of Bellman-Ford
    for (int iteration = 0; iteration <= k; ++iteration) {
        std::cout << "=== Iteration " << iteration << " (paths with up to "
                  << (iteration + 1) << " edge" << (iteration == 0 ? "" : "s") << ") ===\n";

        // CRITICAL: Create a copy to read from
        // This ensures we don't use updates from the SAME iteration
        // which would add multiple edges in one round
        std::vector<int> temp = dist;

        bool anyUpdate = false;

        for (const auto& flight : flights) {
            int u = flight[0];  // From city
            int v = flight[1];  // To city
            int w = flight[2];  // Price

            // Can only relax if source is reachable
            // Check INT_MAX to prevent overflow
            if (dist[u] != INT_MAX) {
                int newCost = dist[u] + w;
                if (newCost < temp[v]) {
                    std::cout << "  Relax " << u << " -> " << v << " (price " << w << "): ";
                    if (temp[v] == INT_MAX) {
                        std::cout << "INF -> " << newCost << "\n";
                    } else {
                        std::cout << temp[v] << " -> " << newCost << "\n";
                    }
                    temp[v] = newCost;
                    anyUpdate = true;
                }
            }
        }

        if (!anyUpdate) {
            std::cout << "  No updates in this iteration\n";
        }

        dist = temp;
        printDistances(dist, "After iteration");
        std::cout << "\n";
    }

    return dist[dst] == INT_MAX ? -1 : dist[dst];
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
    // Line 1: n src dst k (number of cities, source, destination, max stops)
    // Line 2: m (number of flights)
    // Next m lines: from to price

    int n, src, dst, k;
    fin >> n >> src >> dst >> k;

    int m;
    fin >> m;

    std::vector<std::vector<int>> flights(m, std::vector<int>(3));

    std::cout << "=== INPUT ===\n";
    std::cout << "Cities: " << n << ", Source: " << src
              << ", Destination: " << dst << ", Max stops: " << k << "\n";
    std::cout << "Flights (" << m << "):\n";

    for (int i = 0; i < m; ++i) {
        fin >> flights[i][0] >> flights[i][1] >> flights[i][2];
        std::cout << "  " << flights[i][0] << " -> " << flights[i][1]
                  << " (price " << flights[i][2] << ")\n";
    }

    int result = findCheapestPrice(n, flights, src, dst, k);

    std::cout << "=== RESULT ===\n";
    if (result == -1) {
        std::cout << "No route from " << src << " to " << dst
                  << " with at most " << k << " stops\n";
    } else {
        std::cout << "Cheapest price from " << src << " to " << dst
                  << " with at most " << k << " stops: " << result << "\n";
    }

    return 0;
}
