/**
 * Max Area of Island - DFS with Area Accumulation
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * This extends "Number of Islands" by tracking area during DFS traversal.
 * The key insight is that DFS naturally explores ALL cells of an island,
 * so we can count cells as we visit them.
 *
 * Area accumulation pattern:
 *   area = 1 (current cell) + dfs(up) + dfs(down) + dfs(left) + dfs(right)
 *
 * Each recursive call returns the area of its subtree, bubbling up to give
 * total island area. This is the standard "divide and conquer on graphs"
 * pattern - solve subproblems (neighbor areas) and combine results.
 *
 * WHY DFS over BFS for this problem?
 * - DFS makes area accumulation elegant via return values
 * - BFS would need explicit counter variable in the loop
 * - Both are correct; DFS is more natural for "compute aggregate" problems
 *
 * ============================================================================
 * UNDER THE HOOD: Return Value Propagation
 * ============================================================================
 * When dfs returns, the return value propagates through the call stack:
 *
 *   dfs(0,0)
 *   |  area = 1
 *   |  area += dfs(up)    -> returns 0 (out of bounds)
 *   |  area += dfs(down)  -> enters dfs(1,0)
 *   |           |  area = 1
 *   |           |  area += dfs(...)  -> recursive calls
 *   |           |  return area  ----> value stored in register (rax on x86-64)
 *   |  area now includes subtree
 *   |  return area
 *
 * Stack frame during recursion:
 *   [dfs(0,0) frame] <- area = 1 + results from children
 *       |
 *       v
 *   [dfs(1,0) frame] <- area = 1 + results from its children
 *       |
 *       v
 *   [dfs(2,0) frame] <- base case or continues deeper
 *
 * The return value uses the ABI-specified register (rax on x86-64, r0 on ARM).
 * No heap allocation needed - just register/stack operations.
 *
 * ============================================================================
 * UNDER THE HOOD: Grid Marking Strategy
 * ============================================================================
 * We use value '2' to mark visited cells instead of a separate visited matrix:
 *   - 0 = water (original)
 *   - 1 = unvisited land (original)
 *   - 2 = visited land (our marker)
 *
 * Why integers instead of chars here?
 * - Using int grid allows cleaner marking (2 vs '#')
 * - No char-to-int conversion needed
 * - Trade-off: 4 bytes per cell vs 1 byte (memory vs simplicity)
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(M * N)
 *   - Each cell visited exactly once in main loop
 *   - Each cell processed at most once in DFS (marking prevents revisits)
 *   - Total work: 2 * M * N = O(M * N)
 *
 * Space: O(M * N) worst case for recursion stack
 *   - Occurs when entire grid is one snake-like island
 *   - Best case: O(1) if all water
 *   - Average case for "blobby" islands: O(sqrt(M * N))
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>  // For std::max (not used in this version, but commonly needed)

/**
 * printGrid - Visual representation of grid state
 *
 * Uses Unicode characters for better visual distinction:
 * - Filled square for unvisited land
 * - Circle for visited land
 * - Dot for water
 */
void printGrid(const std::vector<std::vector<int>>& grid) {
    for (const auto& row : grid) {
        std::cout << "  ";
        for (int cell : row) {
            if (cell == 1) std::cout << "# ";       // Unvisited land
            else if (cell == 2) std::cout << "@ ";  // Visited land
            else std::cout << ". ";                 // Water
        }
        std::cout << "\n";
    }
}

/**
 * dfs - Explore island and return its area
 *
 * HOW IT WORKS:
 * 1. Base case checks: bounds, water, already visited -> return 0
 * 2. Mark current cell as visited (change 1 to 2)
 * 3. Recursively compute area of all 4 neighbor subtrees
 * 4. Return 1 (this cell) + sum of neighbor areas
 *
 * WHY return 0 for base cases?
 * - Zero is the additive identity: area + 0 = area
 * - Invalid cells contribute nothing to the count
 * - This makes the accumulation formula clean: 1 + sum(neighbors)
 *
 * @param depth: Recursion depth for indentation in debug output
 * @return: Area of the connected component starting from (r,c)
 */
int dfs(std::vector<std::vector<int>>& grid, int r, int c, int depth = 0) {
    int m = grid.size();
    int n = grid[0].size();

    // BASE CASE: Invalid cell returns 0 (contributes no area)
    // Order of checks matters for short-circuit evaluation:
    // 1. Bounds check first (prevents array access violation)
    // 2. Then value check (only after we know indices are valid)
    if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] != 1) {
        return 0;
    }

    // Debug visualization: indentation shows call depth
    std::string indent(depth * 2, ' ');
    std::cout << indent << "Visit (" << r << "," << c << ")\n";

    // MARK AS VISITED: Critical for correctness
    // Without this, we'd have infinite recursion A->B->A->B->...
    // Using 2 instead of 0 lets us distinguish "visited" from "water"
    grid[r][c] = 2;

    // AREA ACCUMULATION: 1 (this cell) + area from all neighbors
    // The recursive calls return 0 for invalid cells, so we can
    // blindly add all 4 directions without checking validity here
    int area = 1;
    area += dfs(grid, r - 1, c, depth + 1);  // Up:    row decreases
    area += dfs(grid, r + 1, c, depth + 1);  // Down:  row increases
    area += dfs(grid, r, c - 1, depth + 1);  // Left:  column decreases
    area += dfs(grid, r, c + 1, depth + 1);  // Right: column increases

    // Debug: show accumulated area at this node
    std::cout << indent << "  Area from (" << r << "," << c << "): " << area << "\n";

    return area;
}

/**
 * maxAreaOfIsland - Main algorithm
 *
 * HOW IT WORKS:
 * 1. Scan every cell in the grid
 * 2. When we find unvisited land (1), DFS to get that island's area
 * 3. Track maximum area seen across all islands
 * 4. DFS marks visited cells, so each island counted exactly once
 *
 * WHY track maxArea instead of storing all areas?
 * - We only need the maximum, not all values
 * - Storing all would need O(number of islands) extra space
 * - Single variable tracking is O(1) space for result
 */
int maxAreaOfIsland(std::vector<std::vector<int>>& grid) {
    int maxArea = 0;
    int m = grid.size();
    int n = grid[0].size();

    std::cout << "\n=== DFS EXPLORATION ===\n";
    std::cout << "# = unvisited land, @ = visited, . = water\n\n";

    // Scan every cell - O(M*N) total iterations
    for (int r = 0; r < m; ++r) {
        for (int c = 0; c < n; ++c) {
            // Found new island - explore it
            if (grid[r][c] == 1) {
                std::cout << "Starting new island at (" << r << "," << c << "):\n";

                // DFS returns total area of this island
                // All cells of this island are now marked as 2
                int area = dfs(grid, r, c);
                std::cout << "Island area: " << area << "\n";

                // Update maximum if this island is larger
                if (area > maxArea) {
                    maxArea = area;
                    std::cout << ">> NEW MAX AREA!\n";
                }

                std::cout << "\nGrid state:\n";
                printGrid(grid);
                std::cout << "\n";
            }
        }
    }

    return maxArea;
}

/**
 * main - File I/O and orchestration
 *
 * Input format:
 *   Line 1: m n (dimensions)
 *   Lines 2 to m+1: n space-separated integers (0 or 1)
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int m, n;
    fin >> m >> n;

    // Initialize 2D grid - all zeros initially, then read values
    std::vector<std::vector<int>> grid(m, std::vector<int>(n));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            fin >> grid[i][j];

    std::cout << "=== MAX AREA OF ISLAND ===\n";
    std::cout << "Initial grid (" << m << "x" << n << "):\n";
    printGrid(grid);

    int result = maxAreaOfIsland(grid);

    std::cout << "=== RESULT ===\n";
    std::cout << "Maximum island area: " << result << "\n";

    return 0;
}
