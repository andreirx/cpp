/**
 * Number of Islands - DFS Grid Traversal
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * A 2D grid is an implicit graph where each cell is a node and adjacent cells
 * (up/down/left/right) are connected by edges. An "island" is a connected
 * component of '1' cells. We count islands by:
 *   1. Scan grid left-to-right, top-to-bottom
 *   2. When we hit an unvisited '1', we found a NEW island - increment count
 *   3. DFS to mark ALL connected '1' cells as visited (so we don't count again)
 *
 * WHY DFS over BFS?
 * - DFS is simpler for "flood fill" style problems - no queue needed
 * - Recursion naturally explores all reachable cells
 * - BFS would work identically but requires explicit queue management
 * - DFS has risk of stack overflow on huge grids (see iterative alternative)
 *
 * ============================================================================
 * UNDER THE HOOD: DFS Recursion Stack
 * ============================================================================
 * When dfs(i,j) calls dfs(i-1,j), the CPU:
 *   1. Pushes return address onto the call stack
 *   2. Pushes parameters (i, j, m, n) - often in registers, spilled if needed
 *   3. Allocates stack frame for local variables (indent string in our case)
 *
 * Stack frame layout (approximate, compiler-dependent):
 *   [Higher addresses]
 *   | Return address     |  8 bytes (64-bit)
 *   | Saved frame pointer|  8 bytes
 *   | Parameter: i       |  4 bytes (int)
 *   | Parameter: j       |  4 bytes (int)
 *   | Parameter: m       |  4 bytes (int)
 *   | Parameter: n       |  4 bytes (int)
 *   | Local: indent str  |  sizeof(std::string) = ~32 bytes
 *   [Lower addresses - stack grows down]
 *
 * For a 1000x1000 grid of all 1s, worst case recursion depth = 1,000,000
 * Each frame ~64 bytes = 64MB stack needed (default stack ~8MB = OVERFLOW)
 * Solution: Use iterative DFS with explicit stack, or increase stack limit.
 *
 * ============================================================================
 * UNDER THE HOOD: Grid Memory Layout
 * ============================================================================
 * vector<vector<char>> grid is NOT contiguous in memory:
 *
 *   grid (outer vector):
 *   +--------+--------+--------+
 *   | row0*  | row1*  | row2*  |  <- array of pointers to inner vectors
 *   +--------+--------+--------+
 *       |        |        |
 *       v        v        v
 *   [1,0,1,1] [0,1,0,0] [1,1,1,0]  <- each row is separate heap allocation
 *
 * Cache implications:
 * - Accessing grid[i][j] requires: outer vector lookup + inner vector lookup
 * - Row traversal is cache-friendly (contiguous within row)
 * - Column traversal causes cache misses (jumping between heap allocations)
 * - For performance-critical code, use vector<char> with manual indexing
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(M * N)
 *   - Each cell visited at most twice: once in main scan, once in DFS
 *   - DFS from a cell marks it immediately, preventing revisits
 *
 * Space: O(M * N) worst case
 *   - Recursion depth can reach M*N for snake-like island pattern
 *   - In practice, for reasonably shaped islands: O(min(M,N)) average
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>

/**
 * printGrid - Visualization helper for debugging
 *
 * The optional highlight parameters let us show which cell we're currently
 * examining, which helps trace the algorithm visually.
 */
void printGrid(const std::vector<std::vector<char>>& grid, int highlightR = -1, int highlightC = -1) {
    // Print column headers for easy coordinate reading
    std::cout << "  ";
    for (size_t j = 0; j < grid[0].size(); ++j) std::cout << " " << j;
    std::cout << "\n";

    for (size_t i = 0; i < grid.size(); ++i) {
        std::cout << "  " << i;  // Row number
        for (size_t j = 0; j < grid[0].size(); ++j) {
            // Bracket notation [X] highlights current cell being processed
            if (i == static_cast<size_t>(highlightR) && j == static_cast<size_t>(highlightC)) {
                std::cout << "[" << grid[i][j] << "]";
            } else {
                std::cout << " " << grid[i][j];
            }
        }
        std::cout << "\n";
    }
}

// Global state for visualization (in production, pass as parameters)
int islandCount = 0;
int dfsDepth = 0;

/**
 * dfs - Depth-First Search to mark all connected land cells
 *
 * HOW IT WORKS:
 * 1. Base case: Out of bounds OR water OR already visited -> return
 * 2. Mark current cell as visited (change '1' to '#')
 * 3. Recursively visit all 4 neighbors (up, down, left, right)
 *
 * WHY we modify the grid instead of using separate visited array:
 * - Saves O(M*N) space for visited matrix
 * - Trade-off: destroys input data (acceptable for this problem)
 * - In interviews, ask: "Can I modify the input?" before doing this
 *
 * WHY the specific neighbor order (up, down, left, right)?
 * - Order doesn't affect correctness - all will be visited eventually
 * - Affects the visual traversal pattern in debug output
 * - Some interviewers may ask about this - explain it's arbitrary
 */
void dfs(std::vector<std::vector<char>>& grid, int i, int j, int m, int n) {
    // BOUNDARY CHECK: Prevent array index out of bounds
    // These checks MUST come first before accessing grid[i][j]
    // Order matters: check bounds before checking grid value
    if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] != '1') {
        return;
    }

    // Indentation shows recursion depth in debug output
    std::string indent(dfsDepth * 2, ' ');
    std::cout << indent << "DFS visiting (" << i << "," << j << ") - marking as visited\n";

    // MARK AS VISITED: Using '#' instead of '0' for visualization
    // This prevents infinite loops - without marking, we'd revisit forever
    // The grid itself serves as our "visited" set
    grid[i][j] = '#';

    dfsDepth++;  // Track recursion depth for visualization

    // EXPLORE ALL 4 NEIGHBORS
    // Each call will either:
    // - Return immediately (out of bounds, water, or visited)
    // - Recursively explore that cell's neighbors
    dfs(grid, i - 1, j, m, n);  // up    (row decreases)
    dfs(grid, i + 1, j, m, n);  // down  (row increases)
    dfs(grid, i, j - 1, m, n);  // left  (column decreases)
    dfs(grid, i, j + 1, m, n);  // right (column increases)

    dfsDepth--;  // Unwind recursion depth tracking

    // NOTE: No return value needed - we're just marking cells
    // The "result" is the modified grid with '#' markers
}

/**
 * numIslands - Main algorithm entry point
 *
 * HOW IT WORKS:
 * 1. Iterate through every cell in row-major order
 * 2. When we find '1' (unvisited land):
 *    - This is a NEW island we haven't seen before
 *    - Increment island counter
 *    - DFS to mark ALL connected land cells as visited
 * 3. After DFS, all cells of this island are marked '#'
 * 4. Continue scanning - any '1' we find is a different island
 *
 * WHY row-major order (left-to-right, top-to-bottom)?
 * - Any order works - we just need to visit every cell once
 * - Row-major is cache-friendly for row-contiguous memory
 */
int numIslands(std::vector<std::vector<char>>& grid) {
    // Edge case: empty grid has no islands
    if (grid.empty() || grid[0].empty()) return 0;

    int m = grid.size();       // Number of rows
    int n = grid[0].size();    // Number of columns
    int count = 0;             // Island counter

    std::cout << "\n=== SCANNING GRID FOR ISLANDS ===\n";
    std::cout << "Legend: 1=land, 0=water, #=visited land\n\n";

    // Main scanning loop - O(M*N) iterations
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            // Found unvisited land - this is a new island!
            if (grid[i][j] == '1') {
                ++count;
                std::cout << "--- Found new island #" << count << " at (" << i << "," << j << ") ---\n";
                std::cout << "Starting DFS to mark entire island:\n";

                // DFS will mark all connected '1' cells as '#'
                // After this call, the entire island is "visited"
                dfs(grid, i, j, m, n);

                std::cout << "\nGrid after marking island #" << count << ":\n";
                printGrid(grid);
                std::cout << "\n";
            }
            // If grid[i][j] is '0' or '#', skip - water or already counted
        }
    }

    // Cleanup: Convert '#' back to '0' for clean final display
    // In interview, you might skip this if input modification is allowed
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (grid[i][j] == '#') grid[i][j] = '0';
        }
    }

    return count;
}

/**
 * main - File I/O and orchestration
 *
 * Input format:
 *   Line 1: m n (rows cols)
 *   Next m lines: n space-separated 0s and 1s
 */
int main(int argc, char* argv[]) {
    // Command-line argument validation
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format: m n\\n grid (m rows, n cols)\n";
        return 1;
    }

    // File stream automatically closes when fin goes out of scope (RAII)
    std::ifstream fin(argv[1]);
    int m, n;
    fin >> m >> n;

    // 2D vector initialization: m rows, each containing n chars
    // Memory allocation: outer vector on stack, data on heap
    std::vector<std::vector<char>> grid(m, std::vector<char>(n));

    // Read grid values
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            int val;
            fin >> val;  // Read as int to handle whitespace
            grid[i][j] = '0' + val;  // Convert 0/1 to '0'/'1' char
        }
    }

    std::cout << "=== NUMBER OF ISLANDS ===\n";
    std::cout << "Initial grid (" << m << "x" << n << "):\n";
    printGrid(grid);

    int result = numIslands(grid);

    std::cout << "=== FINAL RESULT ===\n";
    std::cout << "Total islands found: " << result << "\n";

    return 0;
}
