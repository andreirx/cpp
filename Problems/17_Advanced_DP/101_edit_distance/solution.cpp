/*******************************************************************************
 * Edit Distance (Levenshtein Distance) - Classic 2D String DP
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * Transform word1 into word2 using minimum operations: insert, delete, replace.
 *
 * STATE DEFINITION:
 *   dp[i][j] = minimum operations to convert word1[0..i-1] to word2[0..j-1]
 *
 * KEY OBSERVATION (last characters):
 *   - If word1[i-1] == word2[j-1]: characters match, no operation needed
 *   - Otherwise: try all three operations, take minimum
 *
 * =============================================================================
 * RECURRENCE RELATION
 * =============================================================================
 * If word1[i-1] == word2[j-1]:
 *     dp[i][j] = dp[i-1][j-1]   // Match, move diagonally, cost 0
 *
 * Else:
 *     dp[i][j] = 1 + min(
 *         dp[i-1][j-1],  // Replace: change word1[i-1] to word2[j-1]
 *         dp[i-1][j],    // Delete: remove word1[i-1]
 *         dp[i][j-1]     // Insert: add word2[j-1] to word1
 *     )
 *
 * BASE CASES:
 *     dp[i][0] = i  // Delete all i characters from word1
 *     dp[0][j] = j  // Insert all j characters into empty word1
 *
 * =============================================================================
 * OPERATION SEMANTICS
 * =============================================================================
 * Replace dp[i-1][j-1] + 1:
 *   "Make word1[i-1] equal to word2[j-1], then solve for prefixes"
 *
 * Delete dp[i-1][j] + 1:
 *   "Remove word1[i-1], now convert shorter word1 to same word2"
 *
 * Insert dp[i][j-1] + 1:
 *   "Add word2[j-1] to word1, now convert word1 to shorter word2"
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(m * n) where m = len(word1), n = len(word2)
 * Space: O(m * n) for full DP table
 *        O(min(m, n)) with space optimization (only need prev row)
 *
 * =============================================================================
 * UNDER THE HOOD: Memory Layout
 * =============================================================================
 * DP table: vector<vector<int>> dp(m+1, vector<int>(n+1))
 * Memory: (m+1) * (n+1) * sizeof(int) bytes
 * Layout: Row-major, dp[i] is contiguous, dp[i][j] adjacent to dp[i][j+1]
 *
 * Cache-friendly: iterate i (rows) in outer loop, j (columns) in inner loop.
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

int minDistance(const std::string& word1, const std::string& word2) {
    int m = word1.size();
    int n = word2.size();

    // DP TABLE: dp[i][j] = min ops to convert word1[0..i-1] to word2[0..j-1]
    // Size: (m+1) x (n+1) to handle empty string prefixes
    // Memory: (m+1) * (n+1) * 4 bytes
    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1));

    // BASE CASE: Converting to/from empty string
    // dp[i][0] = i: delete all i characters from word1
    // dp[0][j] = j: insert all j characters into empty word1
    for (int i = 0; i <= m; ++i) dp[i][0] = i;
    for (int j = 0; j <= n; ++j) dp[0][j] = j;

    std::cout << "\n=== EDIT DISTANCE DP ===\n";
    std::cout << "dp[i][j] = min ops to convert word1[0..i-1] to word2[0..j-1]\n\n";

    // Print header row
    std::cout << "      \"\"";
    for (int j = 0; j < n; ++j) {
        std::cout << "   " << word2[j];
    }
    std::cout << "\n";

    // Print initial row (base case)
    std::cout << " \"\" ";
    for (int j = 0; j <= n; ++j) {
        std::cout << std::setw(4) << dp[0][j];
    }
    std::cout << "\n";

    // FILL DP TABLE
    for (int i = 1; i <= m; ++i) {
        std::cout << "  " << word1[i-1] << " ";

        for (int j = 1; j <= n; ++j) {
            if (word1[i-1] == word2[j-1]) {
                // MATCH: Characters are equal, no operation needed
                // Just take the result for both prefixes without this char
                dp[i][j] = dp[i-1][j-1];
            } else {
                // MISMATCH: Try all three operations, take minimum
                //
                // 1. REPLACE: dp[i-1][j-1] + 1
                //    Change word1[i-1] to word2[j-1]
                //
                // 2. DELETE: dp[i-1][j] + 1
                //    Remove word1[i-1], convert shorter prefix to same target
                //
                // 3. INSERT: dp[i][j-1] + 1
                //    Add word2[j-1], convert same word1 to shorter target

                int replace_cost = dp[i-1][j-1];
                int delete_cost = dp[i-1][j];
                int insert_cost = dp[i][j-1];

                // C++11: min with initializer_list
                dp[i][j] = 1 + std::min({replace_cost, delete_cost, insert_cost});
            }

            std::cout << std::setw(4) << dp[i][j];
        }
        std::cout << "\n";
    }

    std::cout << "\n";

    // RESULT: dp[m][n] = min ops to convert entire word1 to entire word2
    return dp[m][n];
}

// Backtrack to find actual operations
void printOperations(const std::string& word1, const std::string& word2,
                     const std::vector<std::vector<int>>& dp) {
    int i = word1.size(), j = word2.size();
    std::vector<std::string> ops;
    std::string current = word1;

    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 && word1[i-1] == word2[j-1]) {
            // Match, no operation
            --i; --j;
        } else if (i > 0 && j > 0 && dp[i][j] == dp[i-1][j-1] + 1) {
            // Replace
            ops.push_back("Replace '" + std::string(1, word1[i-1]) +
                         "' with '" + std::string(1, word2[j-1]) + "'");
            --i; --j;
        } else if (i > 0 && dp[i][j] == dp[i-1][j] + 1) {
            // Delete
            ops.push_back("Delete '" + std::string(1, word1[i-1]) + "'");
            --i;
        } else {
            // Insert
            ops.push_back("Insert '" + std::string(1, word2[j-1]) + "'");
            --j;
        }
    }

    std::cout << "Operations (in reverse order):\n";
    for (auto it = ops.rbegin(); it != ops.rend(); ++it) {
        std::cout << "  - " << *it << "\n";
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    std::string word1, word2;
    fin >> word1 >> word2;

    std::cout << "=== EDIT DISTANCE ===\n";
    std::cout << "word1: \"" << word1 << "\" (length " << word1.size() << ")\n";
    std::cout << "word2: \"" << word2 << "\" (length " << word2.size() << ")\n";

    int result = minDistance(word1, word2);

    std::cout << "=== RESULT ===\n";
    std::cout << "Minimum edit distance: " << result << "\n\n";

    // Rebuild DP table for backtracking
    int m = word1.size(), n = word2.size();
    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1));
    for (int i = 0; i <= m; ++i) dp[i][0] = i;
    for (int j = 0; j <= n; ++j) dp[0][j] = j;
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (word1[i-1] == word2[j-1]) {
                dp[i][j] = dp[i-1][j-1];
            } else {
                dp[i][j] = 1 + std::min({dp[i-1][j-1], dp[i-1][j], dp[i][j-1]});
            }
        }
    }
    printOperations(word1, word2, dp);

    return 0;
}
