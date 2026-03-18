/*******************************************************************************
 * PROBLEM 82: Swim in Rising Water (LeetCode 778)
 *
 * CORE INSIGHT:
 * Find minimum time t such that a path exists from (0,0) to (n-1,n-1) using
 * only cells with elevation <= t. Equivalent to minimizing maximum cell value
 * on any path.
 *
 * TWO APPROACHES:
 * 1. Binary Search + BFS: Search for minimum t, check connectivity with BFS
 * 2. Dijkstra Minimax: Track maximum elevation so far, minimize it
 *
 * This solution implements BOTH approaches for educational comparison.
 *
 * UNDER THE HOOD - Binary Search:
 * Property: If reachable at time t, also reachable at time t+1 (monotonic)
 * This allows binary search on the answer.
 *
 * UNDER THE HOOD - Dijkstra:
 * State: (max_elevation_so_far, row, col)
 * The "distance" is the minimum possible maximum elevation to reach a cell.
 * When we pop from heap, we have the optimal max-elevation for that cell.
 *
 * KEY DIFFERENCE FROM "PATH WITH MINIMUM EFFORT":
 * - Minimum Effort: cost = max of |height differences| (edge weights)
 * - Swim in Water: cost = max of cell values (node weights)
 *
 * COMPLEXITY:
 * - Both approaches: O(N^2 log N)
 * - Space: O(N^2) for visited/distance grid
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <tuple>
#include <climits>
#include <algorithm>

// Direction arrays for 4-connected neighbors
const int DR[] = {-1, 1, 0, 0};
const int DC[] = {0, 0, -1, 1};

// Helper to print the grid
void printGrid(const std::vector<std::vector<int>>& grid) {
    std::cout << "Elevation grid:\n";
    for (size_t r = 0; r < grid.size(); ++r) {
        std::cout << "  ";
        for (size_t c = 0; c < grid[r].size(); ++c) {
            std::cout << grid[r][c];
            if (c < grid[r].size() - 1) std::cout << "\t";
        }
        std::cout << "\n";
    }
}

/**
 * canReach - BFS to check if destination is reachable at given water level
 *
 * @param grid: Elevation grid
 * @param maxTime: Current water level (time)
 * @return: True if path exists using only cells with elevation <= maxTime
 */
bool canReach(const std::vector<std::vector<int>>& grid, int maxTime) {
    int n = grid.size();

    // Can't start if start cell is too high
    if (grid[0][0] > maxTime) {
        return false;
    }

    std::vector<std::vector<bool>> visited(n, std::vector<bool>(n, false));
    std::queue<std::pair<int, int>> q;

    q.push(std::make_pair(0, 0));
    visited[0][0] = true;

    while (!q.empty()) {
        int r = q.front().first;
        int c = q.front().second;
        q.pop();

        // Reached destination
        if (r == n - 1 && c == n - 1) {
            return true;
        }

        // Check 4 neighbors
        for (int i = 0; i < 4; ++i) {
            int nr = r + DR[i];
            int nc = c + DC[i];

            if (nr >= 0 && nr < n && nc >= 0 && nc < n &&
                !visited[nr][nc] && grid[nr][nc] <= maxTime) {
                visited[nr][nc] = true;
                q.push(std::make_pair(nr, nc));
            }
        }
    }

    return false;
}

/**
 * swimInWater_BinarySearch - Binary search + BFS approach
 */
int swimInWater_BinarySearch(const std::vector<std::vector<int>>& grid) {
    int n = grid.size();

    // Lower bound: must be able to start and end
    int lo = std::max(grid[0][0], grid[n-1][n-1]);
    // Upper bound: maximum possible elevation
    int hi = n * n - 1;

    std::cout << "\n=== BINARY SEARCH + BFS APPROACH ===\n";
    std::cout << "Search range: [" << lo << ", " << hi << "]\n\n";

    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        bool reachable = canReach(grid, mid);

        std::cout << "Testing t=" << mid << ": " << (reachable ? "REACHABLE" : "NOT REACHABLE") << "\n";

        if (reachable) {
            hi = mid;  // Try smaller time
        } else {
            lo = mid + 1;  // Need more time
        }
    }

    std::cout << "\nMinimum time found: " << lo << "\n";
    return lo;
}

/**
 * swimInWater_Dijkstra - Dijkstra minimax approach
 */
int swimInWater_Dijkstra(const std::vector<std::vector<int>>& grid) {
    int n = grid.size();

    // dist[r][c] = minimum possible max-elevation to reach (r,c)
    std::vector<std::vector<int>> dist(n, std::vector<int>(n, INT_MAX));

    // Min-heap: {max_elevation_so_far, row, col}
    std::priority_queue<
        std::tuple<int, int, int>,
        std::vector<std::tuple<int, int, int>>,
        std::greater<std::tuple<int, int, int>>
    > pq;

    // Start at (0,0) with max-elevation = grid[0][0]
    dist[0][0] = grid[0][0];
    pq.push(std::make_tuple(grid[0][0], 0, 0));

    std::cout << "\n=== DIJKSTRA MINIMAX APPROACH ===\n";
    std::cout << "Start: (0,0) with elevation " << grid[0][0] << "\n\n";

    int step = 0;
    while (!pq.empty()) {
        int maxElev = std::get<0>(pq.top());
        int r = std::get<1>(pq.top());
        int c = std::get<2>(pq.top());
        pq.pop();

        std::cout << "Step " << ++step << ": Pop (" << r << "," << c
                  << ") with max_elevation " << maxElev << "\n";

        // Early termination: reached destination
        if (r == n - 1 && c == n - 1) {
            std::cout << "  -> DESTINATION REACHED!\n";
            return maxElev;
        }

        // Skip outdated entries
        if (maxElev > dist[r][c]) {
            std::cout << "  -> Skipping (outdated)\n\n";
            continue;
        }

        std::cout << "  Checking neighbors:\n";

        // Process 4 neighbors
        for (int i = 0; i < 4; ++i) {
            int nr = r + DR[i];
            int nc = c + DC[i];

            if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                // New max = max of current path max and neighbor's elevation
                int newMax = std::max(maxElev, grid[nr][nc]);

                std::cout << "    (" << nr << "," << nc << "): elev=" << grid[nr][nc]
                          << ", newMax=max(" << maxElev << "," << grid[nr][nc] << ")=" << newMax;

                if (newMax < dist[nr][nc]) {
                    dist[nr][nc] = newMax;
                    pq.push(std::make_tuple(newMax, nr, nc));
                    std::cout << " -> UPDATED\n";
                } else {
                    std::cout << " -> no improvement (dist=" << dist[nr][nc] << ")\n";
                }
            }
        }
        std::cout << "\n";
    }

    return dist[n-1][n-1];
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
    // Line 1: n (grid size)
    // Next n lines: n integers each (elevations)

    int n;
    fin >> n;

    std::vector<std::vector<int>> grid(n, std::vector<int>(n));

    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            fin >> grid[r][c];
        }
    }

    std::cout << "=== INPUT ===\n";
    std::cout << "Grid size: " << n << " x " << n << "\n";
    printGrid(grid);

    // Run both approaches
    int result1 = swimInWater_BinarySearch(grid);

    std::cout << "\n" << std::string(50, '-') << "\n";

    int result2 = swimInWater_Dijkstra(grid);

    std::cout << "\n=== RESULTS ===\n";
    std::cout << "Binary Search + BFS: " << result1 << "\n";
    std::cout << "Dijkstra Minimax:    " << result2 << "\n";

    if (result1 == result2) {
        std::cout << "Both approaches agree!\n";
    } else {
        std::cout << "WARNING: Results differ! (bug in implementation)\n";
    }

    return 0;
}
