/**
 * Word Search - Grid DFS with Backtracking
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * Find if a word exists as a path through adjacent grid cells.
 * This is DFS with BACKTRACKING - critical distinction from flood fill.
 *
 * Why backtracking matters:
 *   - In flood fill (islands), we permanently mark cells
 *   - Here, a cell might be part of MULTIPLE potential paths
 *   - If path A-B-C fails, we might still succeed with A-D-C using same A
 *   - Must restore cell state after exploring a path
 *
 * Approach:
 *   1. Try each cell as starting point (if it matches word[0])
 *   2. DFS in 4 directions, matching characters in sequence
 *   3. Mark cells as visited during exploration
 *   4. RESTORE cells when backtracking
 *
 * ============================================================================
 * UNDER THE HOOD: In-Place Visited Marking
 * ============================================================================
 * We temporarily modify the grid to mark visited cells:
 *
 *   char temp = board[row][col];  // Save original character
 *   board[row][col] = '#';        // Mark as visited
 *   ... DFS explores neighbors ...
 *   board[row][col] = temp;       // Restore original
 *
 * Why this works:
 *   - '#' is not in [a-zA-Z], so it won't match any word character
 *   - Original value is restored before trying alternative paths
 *   - No extra O(m*n) space for visited array
 *
 * Trade-off:
 *   - Modifies input (may not be allowed in some contexts)
 *   - Alternative: use vector<vector<bool>> visited
 *
 * ============================================================================
 * UNDER THE HOOD: Short-Circuit Evaluation
 * ============================================================================
 * The OR chain:
 *   found = dfs(up) || dfs(down) || dfs(left) || dfs(right);
 *
 * C++ evaluates left to right, stopping at first true.
 * If dfs(up) returns true, other directions are NOT explored.
 * This is optimal - we only need one valid path.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(m * n * 4^L) where L = word length
 *   - m*n starting positions
 *   - Each DFS branches 4 ways, depth L
 *   - Pruning makes average case much better
 *
 * Space: O(L) for recursion stack
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

// Direction arrays for 4-way movement: up, down, left, right
const int DR[] = {-1, 1, 0, 0};
const int DC[] = {0, 0, -1, 1};
const char* DIR_NAMES[] = {"UP", "DOWN", "LEFT", "RIGHT"};

// Global for visualization
int recursionDepth = 0;
int totalDfsCalls = 0;

/**
 * printBoard - Visualization helper
 */
void printBoard(const std::vector<std::vector<char>>& board,
                int highlightR = -1, int highlightC = -1) {
    for (size_t i = 0; i < board.size(); ++i) {
        std::cout << "  ";
        for (size_t j = 0; j < board[0].size(); ++j) {
            if (i == static_cast<size_t>(highlightR) &&
                j == static_cast<size_t>(highlightC)) {
                std::cout << "[" << board[i][j] << "]";
            } else {
                std::cout << " " << board[i][j] << " ";
            }
        }
        std::cout << "\n";
    }
}

/**
 * dfs - Recursive search for word path
 *
 * @param board Grid of characters (modified in place for visited tracking)
 * @param word  Target word to find
 * @param row   Current row position
 * @param col   Current column position
 * @param idx   Current index in word (how many chars matched so far)
 * @param m     Number of rows
 * @param n     Number of columns
 * @return true if word[idx:] can be matched starting from (row, col)
 *
 * HOW IT WORKS:
 * 1. Base case: idx == word.length() means entire word matched
 * 2. Failure: out of bounds, wrong char, or already visited
 * 3. Mark current cell as visited
 * 4. Try all 4 directions recursively
 * 5. RESTORE cell (backtrack) before returning
 */
bool dfs(std::vector<std::vector<char>>& board, const std::string& word,
         int row, int col, int idx, int m, int n) {

    totalDfsCalls++;
    std::string indent(recursionDepth * 2, ' ');

    // SUCCESS: All characters matched
    if (idx == static_cast<int>(word.length())) {
        std::cout << indent << "SUCCESS! Complete word matched.\n";
        return true;
    }

    // BOUNDARY CHECK
    if (row < 0 || row >= m || col < 0 || col >= n) {
        std::cout << indent << "Out of bounds (" << row << "," << col << ")\n";
        return false;
    }

    // CHARACTER MISMATCH (includes '#' for visited cells)
    if (board[row][col] != word[idx]) {
        std::cout << indent << "Mismatch at (" << row << "," << col
                  << "): '" << board[row][col] << "' != '" << word[idx] << "'\n";
        return false;
    }

    std::cout << indent << "Match! '" << word[idx] << "' at ("
              << row << "," << col << "), idx=" << idx << "\n";

    // MARK AS VISITED: Save original character, replace with '#'
    char originalChar = board[row][col];
    board[row][col] = '#';  // '#' won't match any letter

    std::cout << indent << "Board after marking:\n";
    // printBoard(board, row, col);  // Uncomment for detailed visualization

    recursionDepth++;

    // TRY ALL 4 DIRECTIONS
    // Short-circuit: stop at first successful path
    bool found = false;
    for (int d = 0; d < 4 && !found; ++d) {
        int newRow = row + DR[d];
        int newCol = col + DC[d];

        std::cout << indent << "  Trying " << DIR_NAMES[d]
                  << " to (" << newRow << "," << newCol << ")\n";

        found = dfs(board, word, newRow, newCol, idx + 1, m, n);
    }

    recursionDepth--;

    // BACKTRACK: Restore original character
    // This is CRITICAL - allows same cell to be used in different paths
    board[row][col] = originalChar;

    std::cout << indent << "Backtracking from (" << row << "," << col
              << "), restored '" << originalChar << "'\n";

    return found;
}

/**
 * exist - Main algorithm entry point
 *
 * @param board Grid of characters
 * @param word  Target word to find
 * @return true if word exists as adjacent path in grid
 */
bool exist(std::vector<std::vector<char>>& board, const std::string& word) {
    if (board.empty() || board[0].empty() || word.empty()) {
        return false;
    }

    int m = board.size();
    int n = board[0].size();

    // Quick check: word longer than grid? Impossible.
    if (static_cast<int>(word.length()) > m * n) {
        std::cout << "Word too long for grid.\n";
        return false;
    }

    std::cout << "Searching for \"" << word << "\" in grid...\n\n";

    // Try each cell as starting point
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            // Only start DFS if first character matches
            if (board[i][j] == word[0]) {
                std::cout << "=== Starting DFS from (" << i << "," << j
                          << ") ['" << board[i][j] << "'] ===\n";

                if (dfs(board, word, i, j, 0, m, n)) {
                    std::cout << "\nWord found! Total DFS calls: "
                              << totalDfsCalls << "\n";
                    return true;
                }

                std::cout << "=== No path from (" << i << "," << j << ") ===\n\n";
            }
        }
    }

    std::cout << "\nWord not found. Total DFS calls: " << totalDfsCalls << "\n";
    return false;
}

/**
 * main - File I/O and orchestration
 *
 * Input format:
 *   Line 1: m n (rows cols)
 *   Next m lines: n space-separated characters
 *   Last line: word to search
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format: m n\\n grid (m rows)\\n word\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int m, n;
    fin >> m >> n;

    std::vector<std::vector<char>> board(m, std::vector<char>(n));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            fin >> board[i][j];
        }
    }

    std::string word;
    fin >> word;

    std::cout << "=== WORD SEARCH ===\n";
    std::cout << "Board (" << m << "x" << n << "):\n";
    printBoard(board);
    std::cout << "\nWord: \"" << word << "\"\n\n";

    bool result = exist(board, word);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Word \"" << word << "\" "
              << (result ? "EXISTS" : "DOES NOT EXIST") << " in grid.\n";

    return 0;
}
