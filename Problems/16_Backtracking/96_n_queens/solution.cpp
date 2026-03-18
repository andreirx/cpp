/**
 * N-Queens - Constraint Satisfaction Backtracking
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * Place n queens on an n*n chessboard such that no two queens attack each other.
 * Queens attack along rows, columns, and diagonals.
 *
 * Key optimization: Place exactly one queen per row.
 * This reduces search space from 2^(n^2) to n^n (still large, but manageable).
 *
 * Constraint checking in O(1) using sets:
 * - Column set: track which columns have queens
 * - Main diagonal set: track (row - col) values (constant along \ diagonals)
 * - Anti-diagonal set: track (row + col) values (constant along / diagonals)
 *
 * ============================================================================
 * UNDER THE HOOD: Diagonal Indexing
 * ============================================================================
 * Why row - col for main diagonals?
 *
 *    col: 0  1  2  3
 * row 0:  A  B  C  D      A,E,I,M are on same \ diagonal
 * row 1:  E  F  G  H      Their row-col values: 0-0=0, 1-1=0, 2-2=0, 3-3=0
 * row 2:  I  J  K  L
 * row 3:  M  N  O  P      B,F,J,N: 0-1=-1, 1-2=-1, 2-3=-1
 *
 * Why row + col for anti-diagonals?
 *
 *    D,G,J,M are on same / diagonal
 *    Their row+col values: 0+3=3, 1+2=3, 2+1=3, 3+0=3
 *
 * This indexing scheme gives O(1) conflict checking.
 *
 * ============================================================================
 * UNDER THE HOOD: State Representation
 * ============================================================================
 * We don't store the full board during backtracking.
 * Instead, we store queens[row] = column for each row with a queen.
 *
 * Memory comparison for n=8:
 * - Full board: 8*8 = 64 chars = 64 bytes
 * - Column array: 8 ints = 32 bytes
 * - Plus 3 sets with at most 8 elements each
 *
 * The board is only constructed when we find a solution.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(n!) - at most n choices for row 0, n-2 for row 1, etc.
 * Space: O(n) - recursion depth n, three sets of size n, solution array
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_set>

// Global for visualization
int recursionDepth = 0;
int solutionCount = 0;

/**
 * buildBoard - Construct board string representation from queen positions
 *
 * @param queens Array where queens[row] = column of queen in that row
 * @param n      Board size
 * @return Vector of strings representing the board
 */
std::vector<std::string> buildBoard(const std::vector<int>& queens, int n) {
    std::vector<std::string> board;
    for (int row = 0; row < n; ++row) {
        std::string rowStr(n, '.');  // Initialize with all empty
        rowStr[queens[row]] = 'Q';   // Place queen at stored column
        board.push_back(rowStr);
    }
    return board;
}

/**
 * printBoard - Visualization helper
 */
void printBoard(const std::vector<std::string>& board) {
    std::cout << "  ";
    for (size_t i = 0; i < board.size(); ++i) std::cout << " " << i;
    std::cout << "\n";
    for (size_t i = 0; i < board.size(); ++i) {
        std::cout << "  " << i;
        for (char c : board[i]) {
            std::cout << " " << c;
        }
        std::cout << "\n";
    }
}

/**
 * backtrack - Core recursive function for N-Queens
 *
 * @param row     Current row being processed (0 to n-1)
 * @param n       Board size
 * @param queens  queens[i] = column of queen in row i
 * @param cols    Set of columns that have queens
 * @param diag1   Set of (row-col) values for main diagonals with queens
 * @param diag2   Set of (row+col) values for anti-diagonals with queens
 * @param result  Accumulator for valid board configurations
 *
 * HOW IT WORKS:
 * 1. Base case: row == n means all queens placed successfully
 * 2. For each column in current row:
 *    - Check if placement is valid (no conflicts)
 *    - If valid: place queen, recurse, remove queen
 */
void backtrack(int row, int n, std::vector<int>& queens,
               std::unordered_set<int>& cols,
               std::unordered_set<int>& diag1,
               std::unordered_set<int>& diag2,
               std::vector<std::vector<std::string>>& result) {

    std::string indent(recursionDepth * 2, ' ');

    // BASE CASE: All n queens placed successfully
    if (row == n) {
        solutionCount++;
        std::vector<std::string> board = buildBoard(queens, n);
        result.push_back(board);

        std::cout << indent << "SOLUTION #" << solutionCount << " FOUND!\n";
        printBoard(board);
        std::cout << "\n";
        return;
    }

    std::cout << indent << "Processing row " << row << "\n";

    // Try placing queen in each column of this row
    for (int col = 0; col < n; ++col) {

        // Calculate diagonal indices
        int d1 = row - col;  // Main diagonal index
        int d2 = row + col;  // Anti-diagonal index

        // CHECK CONSTRAINTS
        // 1. Column not occupied
        // 2. Main diagonal not occupied
        // 3. Anti-diagonal not occupied
        if (cols.count(col) || diag1.count(d1) || diag2.count(d2)) {
            std::cout << indent << "  Column " << col << " blocked (";
            if (cols.count(col)) std::cout << "col ";
            if (diag1.count(d1)) std::cout << "diag1 ";
            if (diag2.count(d2)) std::cout << "diag2";
            std::cout << ")\n";
            continue;
        }

        std::cout << indent << "  Placing queen at (" << row << "," << col << ")\n";

        // PLACE QUEEN: Update all constraint sets
        queens[row] = col;
        cols.insert(col);
        diag1.insert(d1);
        diag2.insert(d2);

        recursionDepth++;

        // EXPLORE: Move to next row
        backtrack(row + 1, n, queens, cols, diag1, diag2, result);

        recursionDepth--;

        // REMOVE QUEEN: Backtrack by removing from all sets
        cols.erase(col);
        diag1.erase(d1);
        diag2.erase(d2);
        queens[row] = -1;

        std::cout << indent << "  Backtrack from (" << row << "," << col << ")\n";
    }
}

/**
 * solveNQueens - Main algorithm entry point
 *
 * @param n Board size (and number of queens)
 * @return All valid board configurations
 */
std::vector<std::vector<std::string>> solveNQueens(int n) {
    std::vector<std::vector<std::string>> result;

    // Queen positions: queens[row] = column (-1 if not placed)
    std::vector<int> queens(n, -1);

    // Constraint tracking sets
    std::unordered_set<int> cols;   // Columns with queens
    std::unordered_set<int> diag1;  // Main diagonals (row - col)
    std::unordered_set<int> diag2;  // Anti-diagonals (row + col)

    std::cout << "=== SOLVING " << n << "-QUEENS ===\n\n";

    backtrack(0, n, queens, cols, diag1, diag2, result);

    return result;
}

/**
 * main - File I/O and orchestration
 *
 * Input format:
 *   Line 1: n (board size)
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format: n (board size, 1-9)\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;

    std::cout << "=== N-QUEENS PROBLEM ===\n";
    std::cout << "Board size: " << n << "x" << n << "\n";
    std::cout << "Finding all ways to place " << n << " queens...\n\n";

    // Explain diagonal indexing
    std::cout << "Diagonal indexing for " << n << "x" << n << " board:\n";
    std::cout << "Main diagonal (row - col):\n  ";
    for (int col = 0; col < n; ++col) std::cout << " " << col;
    std::cout << "\n";
    for (int row = 0; row < n; ++row) {
        std::cout << row << ":";
        for (int col = 0; col < n; ++col) {
            int d = row - col;
            if (d >= 0) std::cout << " " << d;
            else std::cout << d;
        }
        std::cout << "\n";
    }
    std::cout << "\n";

    auto result = solveNQueens(n);

    std::cout << "=== FINAL RESULT ===\n";
    std::cout << "Total solutions found: " << result.size() << "\n\n";

    // Print all solutions compactly
    for (size_t i = 0; i < result.size(); ++i) {
        std::cout << "Solution " << (i + 1) << ": [";
        for (size_t j = 0; j < result[i].size(); ++j) {
            if (j > 0) std::cout << ", ";
            std::cout << "\"" << result[i][j] << "\"";
        }
        std::cout << "]\n";
    }

    return 0;
}
