/*******************************************************************************
 * PROBLEM 81: Path with Minimum Effort (LeetCode 1631)
 *
 * CORE INSIGHT:
 * Dijkstra with modified cost function. Instead of minimizing SUM of edge
 * weights, we minimize the MAXIMUM edge weight on the path. This is called
 * a "minimax" or "bottleneck" shortest path.
 *
 * UNDER THE HOOD - Why Max Instead of Sum:
 * The "effort" is defined as the maximum height difference along the path.
 * - Edge weight = |height[next] - height[current]|
 * - Path effort = max of all edge weights on path
 * - Goal: minimize this maximum
 *
 * MODIFIED RELAXATION:
 * Standard: dist[v] = min(dist[v], dist[u] + weight(u,v))
 * Minimax:  dist[v] = min(dist[v], max(dist[u], weight(u,v)))
 *
 * WHY DIJKSTRA STILL WORKS:
 * - When we pop (effort, cell), effort is optimal for reaching cell
 * - Any other path has effort >= current (heap property)
 * - Adding more edges can only increase max (never decrease)
 * - First pop of destination = optimal answer (early termination)
 *
 * COMPLEXITY:
 * - Time: O(M * N * log(M * N)) - each cell processed once, heap ops
 * - Space: O(M * N) - distance grid and heap
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <tuple>
#include <climits>
#include <cstdlib>  // abs for int
#include <algorithm>

// Direction arrays for 4-connected neighbors
const int DR[] = {-1, 1, 0, 0};
const int DC[] = {0, 0, -1, 1};
const char* DIR_NAMES[] = {"up", "down", "left", "right"};

// Helper to print the grid
void printGrid(const std::vector<std::vector<int>>& heights) {
    std::cout << "Height grid:\n";
    for (size_t r = 0; r < heights.size(); ++r) {
        std::cout << "  ";
        for (size_t c = 0; c < heights[r].size(); ++c) {
            std::cout << heights[r][c];
            if (c < heights[r].size() - 1) std::cout << " ";
        }
        std::cout << "\n";
    }
}

// Helper to print distance grid
void printDistances(const std::vector<std::vector<int>>& dist) {
    std::cout << "Distance (minimum effort) grid:\n";
    for (size_t r = 0; r < dist.size(); ++r) {
        std::cout << "  ";
        for (size_t c = 0; c < dist[r].size(); ++c) {
            if (dist[r][c] == INT_MAX) std::cout << "INF";
            else std::cout << dist[r][c];
            if (c < dist[r].size() - 1) std::cout << " ";
        }
        std::cout << "\n";
    }
}

/**
 * minimumEffortPath - Find path minimizing maximum height difference
 *
 * @param heights: 2D grid of cell heights
 * @return: Minimum effort (maximum height diff on optimal path)
 */
int minimumEffortPath(const std::vector<std::vector<int>>& heights) {
    int rows = heights.size();
    int cols = heights[0].size();

    // Special case: 1x1 grid
    if (rows == 1 && cols == 1) {
        return 0;
    }

    // dist[r][c] = minimum effort (max edge weight) to reach (r, c)
    std::vector<std::vector<int>> dist(rows, std::vector<int>(cols, INT_MAX));

    // Min-heap: {effort, row, col}
    // We use std::tuple and std::greater for min-heap ordering
    std::priority_queue<
        std::tuple<int, int, int>,
        std::vector<std::tuple<int, int, int>>,
        std::greater<std::tuple<int, int, int>>
    > pq;

    // Start at (0, 0) with effort 0
    dist[0][0] = 0;
    pq.push(std::make_tuple(0, 0, 0));

    std::cout << "\n=== DIJKSTRA (MINIMAX VARIANT) ===\n";
    std::cout << "Start: (0, 0), Target: (" << (rows - 1) << ", " << (cols - 1) << ")\n\n";

    int step = 0;
    while (!pq.empty()) {
        // Extract minimum effort cell
        int effort = std::get<0>(pq.top());
        int r = std::get<1>(pq.top());
        int c = std::get<2>(pq.top());
        pq.pop();

        std::cout << "Step " << ++step << ": Pop (" << r << "," << c
                  << ") with effort " << effort << "\n";

        // Early termination: reached destination
        if (r == rows - 1 && c == cols - 1) {
            std::cout << "  -> DESTINATION REACHED!\n";
            return effort;
        }

        // Skip outdated entries
        if (effort > dist[r][c]) {
            std::cout << "  -> Skipping (outdated: dist[" << r << "][" << c
                      << "] = " << dist[r][c] << ")\n\n";
            continue;
        }

        std::cout << "  Processing 4 neighbors:\n";

        // Process all 4 neighbors
        for (int i = 0; i < 4; ++i) {
            int nr = r + DR[i];
            int nc = c + DC[i];

            // Check bounds
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                // Edge weight = absolute height difference
                int edgeWeight = std::abs(heights[nr][nc] - heights[r][c]);

                // Key difference: max instead of sum
                // New effort = max of current effort and this edge
                int newEffort = std::max(effort, edgeWeight);

                std::cout << "    " << DIR_NAMES[i] << " to (" << nr << "," << nc
                          << "): edge=" << edgeWeight
                          << ", newEffort=max(" << effort << "," << edgeWeight
                          << ")=" << newEffort;

                if (newEffort < dist[nr][nc]) {
                    int oldDist = dist[nr][nc];
                    dist[nr][nc] = newEffort;
                    pq.push(std::make_tuple(newEffort, nr, nc));

                    if (oldDist == INT_MAX) {
                        std::cout << " -> UPDATED (INF -> " << newEffort << ")\n";
                    } else {
                        std::cout << " -> UPDATED (" << oldDist << " -> " << newEffort << ")\n";
                    }
                } else {
                    std::cout << " -> no improvement (dist=" << dist[nr][nc] << ")\n";
                }
            }
        }

        std::cout << "\n";
    }

    // Should not reach here if destination is reachable
    return dist[rows - 1][cols - 1];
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
    // Line 1: rows cols
    // Next rows lines: heights for each row

    int rows, cols;
    fin >> rows >> cols;

    std::vector<std::vector<int>> heights(rows, std::vector<int>(cols));

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            fin >> heights[r][c];
        }
    }

    std::cout << "=== INPUT ===\n";
    std::cout << "Grid size: " << rows << " x " << cols << "\n";
    printGrid(heights);

    int result = minimumEffortPath(heights);

    std::cout << "=== RESULT ===\n";
    std::cout << "Minimum effort path: " << result << "\n";

    return 0;
}
