/**
 * Pacific Atlantic Water Flow - Reverse DFS from Ocean Borders
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * The naive approach (DFS from every cell to check if it reaches both oceans)
 * has terrible complexity: O((M*N)^2) - for each cell, potentially traverse
 * the entire grid.
 *
 * REVERSE THINKING: Instead of asking "can water flow FROM this cell TO ocean?"
 * ask "can water flow TO this cell FROM ocean?"
 *
 * Water flows downhill (high to low), so reverse flow goes uphill (low to high).
 * Starting from ocean edges, DFS "uphill" to find all reachable cells.
 *
 * Algorithm:
 * 1. DFS from Pacific edges (top row + left column), mark reachable cells
 * 2. DFS from Atlantic edges (bottom row + right column), mark reachable cells
 * 3. Answer = intersection of both sets (cells marked by both DFS traversals)
 *
 * WHY DFS over BFS?
 * - Both work equally well for reachability problems
 * - DFS is simpler to implement recursively
 * - BFS has slight memory advantage for wide, shallow graphs
 * - For grid problems, difference is negligible
 *
 * ============================================================================
 * UNDER THE HOOD: Bidirectional Reachability Matrices
 * ============================================================================
 * We maintain two boolean matrices:
 *
 *   pacific[m][n]:  true if Pacific Ocean can "reverse flow" to (i,j)
 *   atlantic[m][n]: true if Atlantic Ocean can "reverse flow" to (i,j)
 *
 * Memory layout of vector<vector<bool>>:
 * - Each inner vector is a separate heap allocation
 * - vector<bool> is a SPECIAL case: packed bits, not separate bools
 * - 8 cells per byte instead of 1 bool per byte
 * - Access requires bit manipulation (slightly slower, much smaller)
 *
 * vector<bool> internals:
 *   +--------+--------+--------+...
 *   |01101001|10110010|00101100|...  <- bits packed into bytes
 *   +--------+--------+--------+...
 *    ^
 *    [0][0-7] stored in first byte
 *
 * operator[] returns a proxy object that handles bit manipulation.
 *
 * ============================================================================
 * UNDER THE HOOD: Reverse Flow DFS
 * ============================================================================
 * Normal water flow: height[curr] >= height[neighbor] (flows downhill)
 * Reverse flow:      height[curr] >= prevHeight (can receive from lower)
 *
 * The prevHeight parameter represents the height we're flowing FROM.
 * We can only "reverse flow" if current height >= prevHeight (going uphill).
 *
 * DFS recursion tree example (5 is ocean edge):
 *   dfs(0,0) height=5, prev=0  -> can enter (5 >= 0)
 *     dfs(-1,0) -> out of bounds, return
 *     dfs(1,0) height=3, prev=5 -> cannot enter (3 < 5)
 *     dfs(0,1) height=7, prev=5 -> can enter (7 >= 5)
 *       dfs(0,2) height=8, prev=7 -> can enter (8 >= 7)
 *         ...
 *
 * ============================================================================
 * UNDER THE HOOD: Edge Initialization
 * ============================================================================
 * Pacific borders (water can flow TO Pacific from these):
 *   - Top row: cells (0, 0), (0, 1), ..., (0, n-1)
 *   - Left column: cells (0, 0), (1, 0), ..., (m-1, 0)
 *   - Note: (0,0) is counted twice but DFS handles it (already visited)
 *
 * Atlantic borders:
 *   - Bottom row: cells (m-1, 0), (m-1, 1), ..., (m-1, n-1)
 *   - Right column: cells (0, n-1), (1, n-1), ..., (m-1, n-1)
 *
 * Starting with prevHeight=0 allows any cell to be reached from border
 * (all heights are positive, so height >= 0 is always true).
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(M * N)
 *   - Pacific DFS: visits each cell at most once O(M*N)
 *   - Atlantic DFS: visits each cell at most once O(M*N)
 *   - Final intersection: O(M*N)
 *   - Total: 3 * O(M*N) = O(M*N)
 *
 * Space: O(M * N)
 *   - Two boolean matrices: 2 * M * N bits = O(M*N)
 *   - Recursion stack: O(M*N) worst case
 *   - Result vector: O(M*N) worst case (all cells in answer)
 */

#include <iostream>
#include <fstream>
#include <vector>

/**
 * printMatrix - Visualize heights with Pacific/Atlantic reachability
 *
 * Shows each cell's height and which oceans can reach it:
 * - P = Pacific can reach
 * - A = Atlantic can reach
 * - . = Ocean cannot reach
 */
void printMatrix(const std::vector<std::vector<int>>& matrix,
                 const std::vector<std::vector<bool>>& pacific,
                 const std::vector<std::vector<bool>>& atlantic) {
    int m = matrix.size(), n = matrix[0].size();
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            char p = pacific[i][j] ? 'P' : '.';
            char a = atlantic[i][j] ? 'A' : '.';
            std::cout << matrix[i][j] << "(" << p << a << ") ";
        }
        std::cout << "\n";
    }
}

/**
 * dfs - Reverse-flow DFS to mark reachable cells
 *
 * HOW IT WORKS:
 * 1. Check bounds - out of bounds means can't flow there
 * 2. Check if already visited - prevent infinite loops
 * 3. Check height constraint - reverse flow only goes uphill
 * 4. Mark current cell as reachable
 * 5. Recursively explore all 4 neighbors
 *
 * WHY prevHeight parameter?
 * - Encodes the "reverse flow" constraint
 * - Current height must be >= height we came from
 * - Initial call uses prevHeight=0 (ocean level)
 *
 * @param heights: The elevation grid
 * @param visited: Reachability matrix being filled (pacific or atlantic)
 * @param r, c: Current cell coordinates
 * @param prevHeight: Height of the cell we're flowing FROM
 */
void dfs(std::vector<std::vector<int>>& heights,
         std::vector<std::vector<bool>>& visited,
         int r, int c, int prevHeight) {

    int m = heights.size(), n = heights[0].size();

    // BOUNDS CHECK: Stay within grid
    if (r < 0 || r >= m || c < 0 || c >= n) return;

    // CYCLE PREVENTION: Already marked as reachable
    if (visited[r][c]) return;

    // FLOW CONSTRAINT: Reverse flow only goes uphill or level
    // Water flows downhill, so reverse flow requires current >= previous
    if (heights[r][c] < prevHeight) return;

    // MARK REACHABLE: This cell can receive water from the ocean
    // (via reverse flow logic, this means water from here CAN reach ocean)
    visited[r][c] = true;

    // EXPLORE NEIGHBORS: Continue reverse-flow search
    // Pass current height as the new prevHeight for neighbors
    dfs(heights, visited, r - 1, c, heights[r][c]);  // Up
    dfs(heights, visited, r + 1, c, heights[r][c]);  // Down
    dfs(heights, visited, r, c - 1, heights[r][c]);  // Left
    dfs(heights, visited, r, c + 1, heights[r][c]);  // Right
}

/**
 * pacificAtlantic - Find cells that can reach both oceans
 *
 * HOW IT WORKS:
 * 1. Initialize two M x N boolean matrices (all false)
 * 2. DFS from Pacific borders, marking reachable cells in pacific[][]
 * 3. DFS from Atlantic borders, marking reachable cells in atlantic[][]
 * 4. Find intersection: cells where pacific[i][j] AND atlantic[i][j]
 *
 * WHY two separate traversals instead of one combined?
 * - Cleaner logic: each DFS has single responsibility
 * - Intersection at end is O(M*N) trivial scan
 * - Trying to track both in one DFS is error-prone
 */
std::vector<std::vector<int>> pacificAtlantic(std::vector<std::vector<int>>& heights) {
    // Edge case: empty grid
    if (heights.empty()) return {};

    int m = heights.size(), n = heights[0].size();

    // REACHABILITY MATRICES: Initialized to false
    // vector<bool> uses bit-packing: ~(M*N/8) bytes each
    std::vector<std::vector<bool>> pacific(m, std::vector<bool>(n, false));
    std::vector<std::vector<bool>> atlantic(m, std::vector<bool>(n, false));

    std::cout << "\n=== REVERSE DFS FROM OCEANS ===\n";
    std::cout << "Pacific: top and left edges\n";
    std::cout << "Atlantic: bottom and right edges\n\n";

    // PACIFIC DFS: Start from top row and left column
    // prevHeight=0 allows entry to any cell (all heights > 0)
    std::cout << "DFS from Pacific (top row):\n";
    for (int c = 0; c < n; ++c) {
        dfs(heights, pacific, 0, c, 0);  // Top row, all columns
    }
    std::cout << "DFS from Pacific (left column):\n";
    for (int r = 0; r < m; ++r) {
        dfs(heights, pacific, r, 0, 0);  // Left column, all rows
    }

    // ATLANTIC DFS: Start from bottom row and right column
    std::cout << "\nDFS from Atlantic (bottom row):\n";
    for (int c = 0; c < n; ++c) {
        dfs(heights, atlantic, m - 1, c, 0);  // Bottom row
    }
    std::cout << "DFS from Atlantic (right column):\n";
    for (int r = 0; r < m; ++r) {
        dfs(heights, atlantic, r, n - 1, 0);  // Right column
    }

    std::cout << "\nReachability matrix:\n";
    std::cout << "(P=Pacific reachable, A=Atlantic reachable)\n";
    printMatrix(heights, pacific, atlantic);

    // FIND INTERSECTION: Cells reachable from both oceans
    std::vector<std::vector<int>> result;
    std::cout << "\n=== CELLS REACHING BOTH ===\n";
    for (int r = 0; r < m; ++r) {
        for (int c = 0; c < n; ++c) {
            // Both flags true means water can flow to both oceans
            if (pacific[r][c] && atlantic[r][c]) {
                std::cout << "  (" << r << ", " << c << ") height=" << heights[r][c] << "\n";
                result.push_back({r, c});
            }
        }
    }

    return result;
}

/**
 * main - Parse input and run algorithm
 *
 * Input format:
 *   Line 1: m n (dimensions)
 *   Lines 2 to m+1: n space-separated heights
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int m, n;
    fin >> m >> n;

    // Read height matrix
    std::vector<std::vector<int>> heights(m, std::vector<int>(n));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            fin >> heights[i][j];
        }
    }

    std::cout << "=== PACIFIC ATLANTIC WATER FLOW ===\n";
    std::cout << "Heights:\n";
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cout << heights[i][j] << " ";
        }
        std::cout << "\n";
    }

    auto result = pacificAtlantic(heights);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Cells that can reach both oceans: " << result.size() << "\n";

    return 0;
}
