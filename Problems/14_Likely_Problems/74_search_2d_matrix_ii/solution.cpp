/**
 * Search a 2D Matrix II - Staircase Search
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Unlike "Search a 2D Matrix" (Problem 43), this matrix is NOT a flattened
 * sorted array. Each row and column is sorted independently.
 *
 * KEY OBSERVATION: The top-right corner has a unique property:
 *   - It's the LARGEST in its row (everything left is smaller)
 *   - It's the SMALLEST in its column (everything below is larger)
 *
 * This means:
 *   - If target > current: target must be BELOW (go down)
 *   - If target < current: target must be LEFT (go left)
 *
 * Each step eliminates an entire row or column.
 *
 * ============================================================================
 * WHY TOP-LEFT DOESN'T WORK
 * ============================================================================
 *
 * At (0, 0):
 *   - Going right: values INCREASE
 *   - Going down: values INCREASE
 *
 * If target > current, we don't know which direction to go.
 * Both have larger values. No elimination possible.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time: O(m + n)
 *   - row increases at most m times
 *   - col decreases at most n times
 *   - Total: at most m + n steps
 *
 * Space: O(1)
 *   - Only two integer variables
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>

/**
 * Print matrix with current position highlighted
 */
void printMatrix(const std::vector<std::vector<int>>& matrix, int row, int col) {
    int m = matrix.size();
    int n = matrix[0].size();

    for (int i = 0; i < m; ++i) {
        std::cout << "  [";
        for (int j = 0; j < n; ++j) {
            if (i == row && j == col) {
                std::cout << "[" << matrix[i][j] << "]";  // Current position
            } else {
                // Pad for alignment
                if (matrix[i][j] < 10) std::cout << " ";
                std::cout << matrix[i][j];
            }
            if (j < n - 1) std::cout << ", ";
        }
        std::cout << "]\n";
    }
}

bool searchMatrix(std::vector<std::vector<int>>& matrix, int target) {
    /**
     * EDGE CASE: Empty matrix
     */
    if (matrix.empty() || matrix[0].empty()) {
        std::cout << "Empty matrix\n";
        return false;
    }

    int m = matrix.size();
    int n = matrix[0].size();

    /**
     * START AT TOP-RIGHT CORNER
     *
     * Why top-right?
     *   - Largest in row (everything left is smaller)
     *   - Smallest in column (everything below is larger)
     *   - One direction increases, one decreases
     *   - Can always eliminate row OR column
     *
     * Bottom-left also works (mirror logic).
     */
    int row = 0;
    int col = n - 1;

    std::cout << "\n=== STAIRCASE SEARCH ===\n";
    std::cout << "Target: " << target << "\n";
    std::cout << "Starting at top-right corner: (" << row << ", " << col << ")\n\n";

    int step = 0;

    /**
     * MAIN LOOP: Staircase traversal
     *
     * Loop invariant: If target exists, it's in submatrix [row..m-1][0..col]
     *
     * Termination:
     *   - row increases (can't exceed m)
     *   - col decreases (can't go below 0)
     *   - At most m + n iterations
     */
    while (row < m && col >= 0) {
        int current = matrix[row][col];

        std::cout << "Step " << step++ << ": Position (" << row << ", " << col
                  << ") = " << current << "\n";
        printMatrix(matrix, row, col);

        if (current == target) {
            /**
             * FOUND TARGET
             */
            std::cout << "  FOUND! Target " << target << " at (" << row << ", " << col << ")\n";
            return true;

        } else if (current > target) {
            /**
             * CURRENT > TARGET: Eliminate current column
             *
             * Why? Everything BELOW current in this column is >= current > target.
             * Target can't be in this column. Go LEFT.
             */
            std::cout << "  " << current << " > " << target << " → go LEFT (eliminate column " << col << ")\n\n";
            col--;

        } else {
            /**
             * CURRENT < TARGET: Eliminate current row
             *
             * Why? Everything LEFT of current in this row is <= current < target.
             * Target can't be in this row. Go DOWN.
             */
            std::cout << "  " << current << " < " << target << " → go DOWN (eliminate row " << row << ")\n\n";
            row++;
        }
    }

    /**
     * NOT FOUND
     *
     * Exited loop means either:
     *   - row >= m: went past bottom (target larger than all in search path)
     *   - col < 0: went past left edge (target smaller than all in search path)
     */
    std::cout << "NOT FOUND: Exited search area\n";
    return false;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format:\n";
        std::cerr << "  m n\n";
        std::cerr << "  matrix[0][0] matrix[0][1] ... matrix[0][n-1]\n";
        std::cerr << "  ...\n";
        std::cerr << "  matrix[m-1][0] ... matrix[m-1][n-1]\n";
        std::cerr << "  target\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Cannot open file: " << argv[1] << "\n";
        return 1;
    }

    int m, n;
    fin >> m >> n;

    std::vector<std::vector<int>> matrix(m, std::vector<int>(n));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            fin >> matrix[i][j];
        }
    }

    int target;
    fin >> target;

    std::cout << "=== SEARCH A 2D MATRIX II ===\n";
    std::cout << "Matrix (" << m << " x " << n << "):\n";
    printMatrix(matrix, -1, -1);  // No highlight

    bool found = searchMatrix(matrix, target);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Target " << target << ": " << (found ? "FOUND" : "NOT FOUND") << "\n";

    return 0;
}
