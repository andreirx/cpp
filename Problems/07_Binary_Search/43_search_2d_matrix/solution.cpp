/**
 * Search a 2D Matrix
 * 
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * This problem has TWO classic solutions depending on the matrix properties:
 *
 * TYPE 1: "Sorted Matrix" - Each row sorted, first element > last of previous row
 *   - Treat as flattened 1D array, pure binary search O(log(m*n))
 *   - index i maps to matrix[i/n][i%n]
 *
 * TYPE 2: "Search Matrix II" - Each row sorted, each column sorted
 *   - Use STAIRCASE SEARCH from top-right or bottom-left O(m+n)
 *   - This solution implements Type 2 (more general version)
 *
 * STAIRCASE SEARCH from top-right (row=0, col=n-1):
 *   - Current element is LARGEST in its row, SMALLEST in its column
 *   - If target < current: eliminate column (go left)
 *   - If target > current: eliminate row (go down)
 *   - Each step eliminates one row OR one column
 *
 * WHY top-right (or bottom-left)?
 *   - These corners have a decisive property: one direction increases, one decreases
 *   - Top-left: going right OR down both increase - can't decide which way
 *   - Bottom-right: going left OR up both decrease - can't decide which way
 *   - Top-right: going left decreases, going down increases - always one valid choice
 *
 * ==============================================================================
 * UNDER THE HOOD: Why This Works
 * ==============================================================================
 * At position (row, col):
 *   - All elements in row to the LEFT are smaller (row is sorted)
 *   - All elements in column BELOW are larger (column is sorted)
 *
 * From top-right corner:
 *   - If target < matrix[row][col]: target can't be in this column (all below are larger)
 *     -> Eliminate entire column, move left
 *   - If target > matrix[row][col]: target can't be in this row (all left are smaller)
 *     -> Eliminate entire row, move down
 *
 * This is NOT binary search (doesn't halve search space each step).
 * It's a two-pointer technique on a 2D structure.
 *
 * ==============================================================================
 * WHEN TO USE BINARY SEARCH INSTEAD
 * ==============================================================================
 * If the matrix is TYPE 1 (each row starts after previous row ends):
 *   [1,  3,  5,  7]
 *   [10, 11, 16, 20]
 *   [23, 30, 34, 60]
 *
 * You can treat it as sorted 1D array:
 *   index = mid
 *   row = mid / num_cols
 *   col = mid % num_cols
 *   value = matrix[row][col]
 *
 * This gives O(log(m*n)) which is better than O(m+n) for large matrices.
 *
 * ==============================================================================
 * LOOP INVARIANT
 * ==============================================================================
 * At each step:
 *   - If target exists, it's in the submatrix [row..m-1][0..col]
 *   - We've eliminated all rows above 'row' and all columns after 'col'
 *
 * Termination:
 *   - Found: matrix[row][col] == target
 *   - Not found: row >= m (eliminated all rows) or col < 0 (eliminated all columns)
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * TIME: O(m + n)
 *   - Each step moves left OR down (never both, never backwards)
 *   - Maximum steps: m (down moves) + n (left moves)
 *   - Unlike binary search, this is LINEAR in matrix dimensions
 *
 *   COMPARISON:
 *   - Staircase: O(m + n)
 *   - Binary search on flattened (if applicable): O(log(m*n)) = O(log m + log n)
 *   - For m=n=1000: Staircase=2000 steps, Binary=20 steps
 *   - Use binary search when matrix structure allows it
 *
 * SPACE: O(1)
 *   - Only storing row, col pointers
 *
 * ==============================================================================
 * EDGE CASES
 * ==============================================================================
 * 1. Empty matrix: return false immediately
 * 2. Single element: single comparison
 * 3. Target smaller than all: move left until col < 0
 * 4. Target larger than all: move down until row >= m
 * 5. Target in corner: found in 1 step (if top-right) or m+n-1 steps (if bottom-left)
 */

#include <iostream>
#include <fstream>
#include <vector>

void printMatrix(const std::vector<std::vector<int>>& matrix, int row, int col) {
    for (size_t i = 0; i < matrix.size(); ++i) {
        std::cout << "  ";
        for (size_t j = 0; j < matrix[i].size(); ++j) {
            if (static_cast<int>(i) == row && static_cast<int>(j) == col) {
                std::cout << "[" << matrix[i][j] << "]";
            } else {
                std::cout << " " << matrix[i][j] << " ";
            }
        }
        std::cout << "\n";
    }
}

bool searchMatrix(std::vector<std::vector<int>>& matrix, int target) {
    // Edge case: empty matrix
    if (matrix.empty() || matrix[0].empty()) return false;

    int m = matrix.size();     // rows
    int n = matrix[0].size();  // columns

    // Start from top-right corner
    // WHY top-right? At (row, col):
    //   - Going LEFT decreases value (row is sorted left-to-right)
    //   - Going DOWN increases value (column is sorted top-to-bottom)
    // This gives us a DECISIVE comparison at each step
    int row = 0, col = n - 1;
    int step = 0;

    std::cout << "\n=== STAIRCASE SEARCH ===\n";
    std::cout << "Start: top-right corner (" << row << ", " << col << ")\n";
    std::cout << "Rule: if target < current, go LEFT; if target > current, go DOWN\n\n";

    // LOOP INVARIANT: If target exists, it's in submatrix [row..m-1][0..col]
    while (row < m && col >= 0) {
        std::cout << "Step " << ++step << ": Position (" << row << ", " << col << ") = " << matrix[row][col] << "\n";
        printMatrix(matrix, row, col);

        if (matrix[row][col] == target) {
            std::cout << "  FOUND!\n";
            return true;
        } else if (target < matrix[row][col]) {
            // Target is SMALLER than current
            // All elements BELOW current are LARGER (column is sorted)
            // -> Entire column is eliminated
            // -> Move LEFT to smaller values
            std::cout << "  " << target << " < " << matrix[row][col] << " -> go LEFT (eliminate column " << col << ")\n\n";
            col--;
        } else {
            // Target is LARGER than current
            // All elements to LEFT of current are SMALLER (row is sorted)
            // -> Entire row is eliminated
            // -> Move DOWN to larger values
            std::cout << "  " << target << " > " << matrix[row][col] << " -> go DOWN (eliminate row " << row << ")\n\n";
            row++;
        }
    }

    // Exited loop: either row >= m or col < 0
    // All rows or all columns eliminated, target not found
    std::cout << "Out of bounds (row=" << row << ", col=" << col << ") - target not found\n";
    return false;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int m, n, target;
    fin >> m >> n >> target;

    std::vector<std::vector<int>> matrix(m, std::vector<int>(n));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            fin >> matrix[i][j];

    std::cout << "=== SEARCH 2D MATRIX ===\n";
    std::cout << "Matrix (" << m << "x" << n << "):\n";
    printMatrix(matrix, -1, -1);
    std::cout << "Target: " << target << "\n";

    bool found = searchMatrix(matrix, target);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Target " << target << (found ? " FOUND" : " NOT FOUND") << "\n";

    return 0;
}
