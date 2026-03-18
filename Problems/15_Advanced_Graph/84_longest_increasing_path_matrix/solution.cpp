/**
 * Longest Increasing Path in a Matrix - DFS with Memoization
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * The matrix forms an implicit DAG (Directed Acyclic Graph):
 * - Each cell is a node
 * - Edges go from smaller values to larger adjacent values
 * - "Strictly increasing" guarantees NO CYCLES
 *
 * Since it's a DAG, we can use DFS with memoization:
 * - memo[i][j] = longest path starting from cell (i,j)
 * - Once computed, never recompute
 * - Each cell processed exactly once: O(m*n)
 *
 * WHY NO VISITED ARRAY?
 * In normal DFS, we need visited[] to prevent infinite loops.
 * Here, we only move to STRICTLY LARGER values.
 * We can NEVER return to a cell we came from.
 * Therefore, no cycles, no need for visited tracking.
 * The memo array implicitly serves this purpose: if memo[i][j] != 0,
 * we've already fully explored that cell.
 *
 * ============================================================================
 * UNDER THE HOOD: Direction Arrays
 * ============================================================================
 * Instead of 4 separate if-statements, we use direction arrays:
 *
 *   int dx[] = {0, 0, 1, -1};  // row changes
 *   int dy[] = {1, -1, 0, 0};  // col changes
 *
 *   dx[0]=0,  dy[0]=1   -> right
 *   dx[1]=0,  dy[1]=-1  -> left
 *   dx[2]=1,  dy[2]=0   -> down
 *   dx[3]=-1, dy[3]=0   -> up
 *
 * This pattern is universal for grid traversal problems.
 *
 * ============================================================================
 * UNDER THE HOOD: Memoization vs Tabulation
 * ============================================================================
 * Memoization (top-down):
 *   - Start from any cell, recurse to neighbors
 *   - Cache results as we compute
 *   - Natural for graph problems
 *
 * Tabulation (bottom-up):
 *   - Would need topological order of cells
 *   - More complex for grids with varying entry points
 *
 * Memoization is preferred here because:
 *   1. We don't know the best starting cell upfront
 *   2. Natural recursion follows path structure
 *   3. Code is cleaner and more intuitive
 *
 * ============================================================================
 * UNDER THE HOOD: Recursion Stack Depth
 * ============================================================================
 * Worst case: a path visiting all m*n cells
 * Stack depth: O(m*n)
 *
 * For very large grids (200x200 = 40000), this could cause stack overflow.
 * Mitigation options:
 *   1. Increase stack size (ulimit -s)
 *   2. Use iterative approach with explicit stack
 *   3. Use topological sort BFS (no recursion)
 *
 * In practice, paths rarely visit all cells, so this is usually fine.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(m * n)
 *   - Each cell visited at most once due to memoization
 *   - Each cell has at most 4 neighbors to check
 *   - Total: O(4 * m * n) = O(m * n)
 *
 * Space: O(m * n)
 *   - Memoization table: m * n entries
 *   - Recursion stack: O(m * n) worst case
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

// Direction arrays for 4-connectivity grid traversal
// Right, Left, Down, Up
const int dx[] = {0, 0, 1, -1};
const int dy[] = {1, -1, 0, 0};
const char* dirNames[] = {"right", "left", "down", "up"};

/**
 * dfs - Compute longest increasing path starting from cell (i, j)
 *
 * HOW IT WORKS:
 * 1. Check if already computed (memo[i][j] != 0)
 * 2. If not, explore all 4 directions
 * 3. For each valid neighbor with LARGER value, recurse
 * 4. Take maximum of all paths, add 1 for current cell
 * 5. Store in memo and return
 *
 * BASE CASE: If no larger neighbors exist, return 1 (cell itself)
 *
 * RECURSION: maxPath = 1 + max(dfs(all larger neighbors))
 */
int dfs(int i, int j,
        const std::vector<std::vector<int>>& matrix,
        std::vector<std::vector<int>>& memo,
        int depth) {

    int m = matrix.size();
    int n = matrix[0].size();

    // Indentation for visualization
    std::string indent(depth * 2, ' ');

    // MEMOIZATION CHECK: Already computed?
    if (memo[i][j] != 0) {
        std::cout << indent << "Cell (" << i << "," << j << ") value="
                  << matrix[i][j] << " -> cached result: " << memo[i][j] << "\n";
        return memo[i][j];
    }

    std::cout << indent << "Exploring cell (" << i << "," << j << ") value="
              << matrix[i][j] << "\n";

    // Minimum path length is 1 (the cell itself)
    int maxLen = 1;

    // TRY ALL 4 DIRECTIONS
    for (int d = 0; d < 4; d++) {
        int ni = i + dx[d];
        int nj = j + dy[d];

        // BOUNDARY CHECK
        if (ni < 0 || ni >= m || nj < 0 || nj >= n) {
            continue;  // Out of bounds
        }

        // STRICTLY INCREASING CHECK
        // Only proceed if neighbor is LARGER than current
        if (matrix[ni][nj] > matrix[i][j]) {
            std::cout << indent << "  -> " << dirNames[d] << " to (" << ni << "," << nj
                      << ") value=" << matrix[ni][nj] << " (larger)\n";

            // RECURSE: Get longest path from neighbor
            int pathLen = 1 + dfs(ni, nj, matrix, memo, depth + 1);

            // UPDATE MAX
            if (pathLen > maxLen) {
                maxLen = pathLen;
                std::cout << indent << "  Updated max length to " << maxLen << "\n";
            }
        }
    }

    // MEMOIZE: Store result for this cell
    memo[i][j] = maxLen;
    std::cout << indent << "Memoize: cell (" << i << "," << j << ") -> " << maxLen << "\n";

    return maxLen;
}

/**
 * longestIncreasingPath - Main function to find longest path
 *
 * ALGORITHM:
 * 1. Create memo table initialized to 0
 * 2. For each cell, compute longest path starting there
 * 3. Track global maximum
 * 4. Return maximum path length
 *
 * WHY START FROM EVERY CELL?
 * We don't know which cell starts the longest path.
 * The longest path could start from any local minimum.
 * But memoization ensures we don't redo work.
 */
int longestIncreasingPath(std::vector<std::vector<int>>& matrix) {
    if (matrix.empty() || matrix[0].empty()) {
        return 0;
    }

    int m = matrix.size();
    int n = matrix[0].size();

    // MEMOIZATION TABLE
    // memo[i][j] = longest increasing path starting from (i,j)
    // 0 means not computed yet
    std::vector<std::vector<int>> memo(m, std::vector<int>(n, 0));

    std::cout << "=== COMPUTING LONGEST PATHS ===\n\n";

    int result = 0;
    int bestI = 0, bestJ = 0;

    // TRY EACH CELL AS STARTING POINT
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            std::cout << "--- Starting DFS from (" << i << "," << j << ") ---\n";

            int len = dfs(i, j, matrix, memo, 0);

            if (len > result) {
                result = len;
                bestI = i;
                bestJ = j;
                std::cout << "*** New best: " << result << " starting from ("
                          << i << "," << j << ") ***\n";
            }
            std::cout << "\n";
        }
    }

    // PRINT MEMO TABLE
    std::cout << "=== MEMOIZATION TABLE ===\n";
    std::cout << "memo[i][j] = longest path starting from (i,j)\n\n";
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            std::cout << memo[i][j] << " ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";

    // RECONSTRUCT BEST PATH (for visualization)
    std::cout << "=== RECONSTRUCTING BEST PATH ===\n";
    std::cout << "Starting from (" << bestI << "," << bestJ << ")\n";
    std::cout << "Path: ";

    int ci = bestI, cj = bestJ;
    while (true) {
        std::cout << matrix[ci][cj];

        // Find next cell in path (neighbor with memo value = current - 1)
        bool found = false;
        for (int d = 0; d < 4 && !found; d++) {
            int ni = ci + dx[d];
            int nj = cj + dy[d];

            if (ni >= 0 && ni < m && nj >= 0 && nj < n) {
                if (matrix[ni][nj] > matrix[ci][cj] &&
                    memo[ni][nj] == memo[ci][cj] - 1) {
                    std::cout << " -> ";
                    ci = ni;
                    cj = nj;
                    found = true;
                }
            }
        }

        if (!found) break;  // Reached end of path
    }
    std::cout << "\n";

    return result;
}

/**
 * printMatrix - Display the input matrix
 */
void printMatrix(const std::vector<std::vector<int>>& matrix) {
    std::cout << "Matrix:\n";
    for (const auto& row : matrix) {
        for (int val : row) {
            std::cout << val << " ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

/**
 * main - Parse input and run algorithm
 *
 * Input format:
 *   Line 1: rows cols
 *   Following lines: matrix values
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format: rows cols\\n matrix values\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open file " << argv[1] << "\n";
        return 1;
    }

    int m, n;
    fin >> m >> n;

    std::vector<std::vector<int>> matrix(m, std::vector<int>(n));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            fin >> matrix[i][j];
        }
    }

    std::cout << "=== LONGEST INCREASING PATH IN MATRIX ===\n\n";
    printMatrix(matrix);

    int result = longestIncreasingPath(matrix);

    std::cout << "\n=== FINAL RESULT ===\n";
    std::cout << "Longest increasing path length: " << result << "\n";

    return 0;
}
