/*******************************************************************************
 * Longest Common Subsequence (LCS) - Classic 2D DP
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * Compare characters at each position. Two cases:
 *   1. MATCH: Characters equal -> extend LCS by 1, move both pointers diagonally
 *   2. NO MATCH: Take best of "skip char from text1" or "skip char from text2"
 *
 * The 2D table captures all pairwise comparisons. Each cell represents
 * "best LCS considering prefixes of both strings up to this point."
 *
 * STATE DEFINITION:
 *   dp[i][j] = length of LCS of text1[0..i-1] and text2[0..j-1]
 *   (Using 1-indexed DP for cleaner base cases)
 *
 * =============================================================================
 * WHY THIS IS DP (Proving the Properties)
 * =============================================================================
 * OPTIMAL SUBSTRUCTURE:
 *   Case 1: If text1[i-1] == text2[j-1], they're both in LCS.
 *           LCS(text1[0..i-1], text2[0..j-1]) = 1 + LCS(text1[0..i-2], text2[0..j-2])
 *
 *   Case 2: If they differ, one character isn't in LCS.
 *           LCS = max(LCS without text1[i-1], LCS without text2[j-1])
 *
 * OVERLAPPING SUBPROBLEMS:
 *   LCS(i,j) may call LCS(i-1,j-1), LCS(i-1,j), LCS(i,j-1).
 *   LCS(i,j-1) may also call LCS(i-1,j-1).
 *   Same subproblems accessed multiple times.
 *
 * =============================================================================
 * RECURRENCE RELATION
 * =============================================================================
 *   If text1[i-1] == text2[j-1]:
 *       dp[i][j] = dp[i-1][j-1] + 1
 *   Else:
 *       dp[i][j] = max(dp[i-1][j], dp[i][j-1])
 *
 * BASE CASES:
 *   dp[0][j] = 0 for all j (empty text1 -> LCS is empty)
 *   dp[i][0] = 0 for all i (empty text2 -> LCS is empty)
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(m * n) - fill each cell once
 * Space: O(m * n) for full table, can optimize to O(min(m,n))
 *
 * =============================================================================
 * UNDER THE HOOD: Memory Layout
 * =============================================================================
 * 2D table: vector<vector<int>> dp(m+1, vector<int>(n+1, 0))
 *   Memory: (m+1) * (n+1) * sizeof(int) bytes
 *   Layout: Row-major (C++ default)
 *           Row 0: dp[0][0], dp[0][1], ..., dp[0][n]
 *           Row 1: dp[1][0], dp[1][1], ..., dp[1][n]
 *           ...
 *
 * Why (m+1) x (n+1)?
 *   Extra row/column for base cases (empty prefix).
 *   dp[i][j] corresponds to text1[0..i-1] and text2[0..j-1].
 *   Avoids boundary checks in recurrence.
 *
 * Cache behavior: Row-by-row access is cache-friendly (sequential reads).
 *
 * =============================================================================
 * ITERATION ORDER
 * =============================================================================
 * Process row by row (i from 1 to m), left to right (j from 1 to n).
 *
 * Why this order?
 *   dp[i][j] depends on:
 *   - dp[i-1][j-1] (diagonal - previous row, previous column)
 *   - dp[i-1][j]   (above - previous row, same column)
 *   - dp[i][j-1]   (left - same row, previous column)
 *
 *   Row-by-row, left-to-right ensures all three are computed before needed.
 *
 * =============================================================================
 * BACKTRACKING TO RECONSTRUCT LCS
 * =============================================================================
 * Start at dp[m][n], trace back to (0,0):
 *   - If text1[i-1] == text2[j-1]: include character, go diagonal (i-1, j-1)
 *   - Else: go to cell with larger value (up or left)
 *
 * This reconstructs the actual subsequence, not just its length.
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

int longestCommonSubsequence(const std::string& text1, const std::string& text2) {
    int m = text1.length();
    int n = text2.length();

    // 2D DP table with 1-indexed coordinates
    // dp[i][j] = LCS length of text1[0..i-1] and text2[0..j-1]
    // Extra row/column (index 0) for empty string base cases
    // Memory: (m+1) * (n+1) * 4 bytes
    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));

    std::cout << "\n=== 2D DP APPROACH ===\n";
    std::cout << "dp[i][j] = LCS of text1[0..i-1] and text2[0..j-1]\n";
    std::cout << "If chars match: dp[i][j] = dp[i-1][j-1] + 1\n";
    std::cout << "Else: dp[i][j] = max(dp[i-1][j], dp[i][j-1])\n\n";

    // Fill table: row by row, left to right
    // i iterates over text1, j iterates over text2
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {

            // Compare characters at text1[i-1] and text2[j-1]
            // (Using i-1, j-1 because DP table is 1-indexed)
            if (text1[i-1] == text2[j-1]) {
                // MATCH: This character is part of LCS
                // LCS extends by 1 from the diagonal cell
                dp[i][j] = dp[i-1][j-1] + 1;
                std::cout << "Match '" << text1[i-1] << "' at (" << i << "," << j << "): "
                          << "dp = " << dp[i-1][j-1] << "+1 = " << dp[i][j] << "\n";
            } else {
                // NO MATCH: Take better of two options
                // dp[i-1][j] = LCS without text1[i-1] (skip text1's char)
                // dp[i][j-1] = LCS without text2[j-1] (skip text2's char)
                dp[i][j] = std::max(dp[i-1][j], dp[i][j-1]);
            }
        }
    }

    // Print DP table with labels
    std::cout << "\nDP Table:\n    ";
    for (int j = 0; j <= n; ++j) {
        if (j == 0) std::cout << "  ";
        else std::cout << text2[j-1] << " ";
    }
    std::cout << "\n";

    for (int i = 0; i <= m; ++i) {
        if (i == 0) std::cout << "  ";
        else std::cout << text1[i-1] << " ";

        for (int j = 0; j <= n; ++j) {
            std::cout << dp[i][j] << " ";
        }
        std::cout << "\n";
    }

    // BACKTRACK to find actual LCS (not just length)
    std::cout << "\n=== BACKTRACK FOR LCS ===\n";
    std::string lcs;
    int i = m, j = n;

    // Trace back from dp[m][n] to dp[0][0]
    while (i > 0 && j > 0) {
        if (text1[i-1] == text2[j-1]) {
            // Characters match: include in LCS, move diagonal
            lcs = text1[i-1] + lcs;
            std::cout << "Match at (" << i << "," << j << "): '" << text1[i-1] << "' -> go diagonal\n";
            i--; j--;
        } else if (dp[i-1][j] > dp[i][j-1]) {
            // Came from above (dp[i-1][j] was larger)
            std::cout << "No match at (" << i << "," << j << "): go up\n";
            i--;
        } else {
            // Came from left (dp[i][j-1] was larger or equal)
            std::cout << "No match at (" << i << "," << j << "): go left\n";
            j--;
        }
    }

    std::cout << "\nActual LCS: \"" << lcs << "\"\n";

    // Answer: LCS length of full strings
    return dp[m][n];
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    std::string text1, text2;
    fin >> text1 >> text2;

    std::cout << "=== LONGEST COMMON SUBSEQUENCE ===\n";
    std::cout << "text1 = \"" << text1 << "\"\n";
    std::cout << "text2 = \"" << text2 << "\"\n";

    int result = longestCommonSubsequence(text1, text2);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "LCS length: " << result << "\n";

    return 0;
}
