/*******************************************************************************
 * Unique Paths - 2D Grid DP
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * To reach cell (i,j), you must come from either:
 *   - Cell (i-1, j) - came from above (moved down)
 *   - Cell (i, j-1) - came from left (moved right)
 *
 * The number of paths to (i,j) is the SUM of paths to these two cells.
 * This is the 2D extension of the Climbing Stairs pattern.
 *
 * STATE DEFINITION:
 *   dp[i][j] = number of unique paths from (0,0) to (i,j)
 *
 * =============================================================================
 * WHY THIS IS DP (Proving the Properties)
 * =============================================================================
 * OPTIMAL SUBSTRUCTURE:
 *   Any path to (i,j) must pass through either (i-1,j) or (i,j-1).
 *   The number of paths = sum of paths to predecessors (counting).
 *
 * OVERLAPPING SUBPROBLEMS:
 *   To compute dp[2][2], we need dp[1][2] and dp[2][1].
 *   To compute dp[2][3], we need dp[1][3] and dp[2][2].
 *   dp[2][2] is used multiple times in naive recursion.
 *
 * =============================================================================
 * RECURRENCE RELATION
 * =============================================================================
 *   dp[i][j] = dp[i-1][j] + dp[i][j-1]   for i,j >= 1
 *
 * BASE CASES:
 *   dp[0][j] = 1 for all j (first row: can only come from left)
 *   dp[i][0] = 1 for all i (first column: can only come from above)
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * 2D DP:
 *   Time:  O(m * n) - fill each cell once
 *   Space: O(m * n) - full 2D table
 *
 * Space Optimized:
 *   Time:  O(m * n) - same
 *   Space: O(n) - only need current row
 *
 * =============================================================================
 * UNDER THE HOOD: Memory Layout
 * =============================================================================
 * 2D DP table: vector<vector<int>> dp(m, vector<int>(n))
 *   Memory: m * n * sizeof(int) bytes
 *   Layout: Row-major order (C++ default)
 *           dp[0][0], dp[0][1], ..., dp[0][n-1],
 *           dp[1][0], dp[1][1], ..., dp[1][n-1],
 *           ...
 *   Cache behavior: Good if iterating row by row (sequential access)
 *
 * 1D Optimized: vector<int> dp(n)
 *   Memory: n * sizeof(int) bytes
 *   Key insight: dp[i][j] only depends on dp[i-1][j] (same column, prev row)
 *                and dp[i][j-1] (prev column, same row)
 *   We process row by row. For row i:
 *     - dp[j] initially holds dp[i-1][j] (prev row value)
 *     - dp[j-1] already holds dp[i][j-1] (current row, computed earlier)
 *     - dp[j] += dp[j-1] updates to dp[i][j]
 *
 * =============================================================================
 * ITERATION ORDER
 * =============================================================================
 * Process row by row, left to right within each row.
 *
 * Why this order?
 *   dp[i][j] needs dp[i-1][j] (above) and dp[i][j-1] (left).
 *   Row-by-row, left-to-right ensures both are computed before needed.
 *
 * For space-optimized:
 *   Same order. When computing dp[j]:
 *   - dp[j] holds the "above" value (from previous row iteration)
 *   - dp[j-1] holds the "left" value (already updated this row)
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>

int uniquePaths(int m, int n) {
    // 2D DP table: dp[i][j] = paths to reach (i,j)
    // Initialize entire table to 1 for base cases (first row/column)
    // Memory: m * n * 4 bytes = 4mn bytes
    std::vector<std::vector<int>> dp(m, std::vector<int>(n, 1));

    std::cout << "\n=== DP APPROACH ===\n";
    std::cout << "dp[i][j] = ways to reach (i,j)\n";
    std::cout << "Transition: dp[i][j] = dp[i-1][j] + dp[i][j-1]\n";
    std::cout << "Base: first row and column are all 1\n\n";

    std::cout << "Building DP table:\n";

    // Fill table: row by row, left to right
    // Start from (1,1) since row 0 and column 0 are base cases
    for (int i = 1; i < m; ++i) {
        for (int j = 1; j < n; ++j) {
            // RECURRENCE: paths to (i,j) = paths to (i-1,j) + paths to (i,j-1)
            // dp[i-1][j] = paths coming from above
            // dp[i][j-1] = paths coming from left
            dp[i][j] = dp[i-1][j] + dp[i][j-1];
            std::cout << "dp[" << i << "][" << j << "] = dp[" << i-1 << "][" << j << "] + dp[" << i << "][" << j-1 << "] = "
                      << dp[i-1][j] << " + " << dp[i][j-1] << " = " << dp[i][j] << "\n";
        }
    }

    // Display final table
    std::cout << "\nFinal DP table:\n";
    for (int i = 0; i < m; ++i) {
        std::cout << "  ";
        for (int j = 0; j < n; ++j) {
            std::cout << dp[i][j] << "\t";
        }
        std::cout << "\n";
    }

    // Answer is paths to bottom-right corner
    return dp[m-1][n-1];
}

// Space optimized O(n) - uses 1D array
int uniquePathsOptimized(int m, int n) {
    // 1D DP: dp[j] represents current row's value at column j
    // After processing each row, dp[j] holds dp[current_row][j]
    // Memory: n * 4 bytes
    std::vector<int> dp(n, 1);  // Initialize to 1 (base case for row 0)

    std::cout << "\n=== SPACE OPTIMIZED O(n) ===\n";
    std::cout << "Only need previous row, stored in 1D array\n\n";

    // Process row by row
    for (int i = 1; i < m; ++i) {
        std::cout << "Row " << i << ": ";

        // Process columns left to right
        // dp[0] stays 1 (first column base case)
        for (int j = 1; j < n; ++j) {
            // SPACE OPTIMIZATION TRICK:
            // Before update: dp[j] = dp[i-1][j] (value from previous row)
            // After update of dp[j-1]: dp[j-1] = dp[i][j-1] (current row, left)
            // So: dp[j] += dp[j-1] computes dp[i-1][j] + dp[i][j-1] = dp[i][j]
            dp[j] += dp[j-1];
            std::cout << dp[j] << " ";
        }
        std::cout << "\n";
    }

    return dp[n-1];
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int m, n;
    fin >> m >> n;

    std::cout << "=== UNIQUE PATHS ===\n";
    std::cout << "Grid: " << m << " x " << n << "\n";
    std::cout << "Start: top-left, End: bottom-right\n";
    std::cout << "Can only move right or down\n";

    int result1 = uniquePaths(m, n);
    int result2 = uniquePathsOptimized(m, n);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Unique paths (2D DP): " << result1 << "\n";
    std::cout << "Unique paths (1D DP): " << result2 << "\n";

    return 0;
}
