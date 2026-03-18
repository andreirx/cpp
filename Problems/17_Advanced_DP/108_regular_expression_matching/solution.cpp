/*******************************************************************************
 * Regular Expression Matching - 2D DP with . and * Pattern Matching
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * Given string s and pattern p, check if s fully matches p where:
 *   '.' - matches any single character
 *   '*' - matches zero or more of the preceding element
 *
 * This is 2D DP on (string position, pattern position).
 *
 * The key complexity is '*': it always follows another character and together
 * they form a unit like "a*" that matches zero or more 'a's.
 *
 * =============================================================================
 * STATE DEFINITION
 * =============================================================================
 * dp[i][j] = true if s[0:i] matches p[0:j]
 *
 * i = how many characters from s we've processed (1-indexed)
 * j = how many characters from p we've processed (1-indexed)
 *
 * =============================================================================
 * RECURRENCE
 * =============================================================================
 * Case 1: p[j-1] == '*' (current pattern is star)
 *   The star applies to p[j-2]. Consider "c*":
 *
 *   A) Zero occurrences: skip "c*" entirely
 *      dp[i][j] = dp[i][j-2]
 *
 *   B) One or more occurrences: if p[j-2] matches s[i-1]
 *      dp[i][j] |= dp[i-1][j]
 *      (consume one char from s, stay at same pattern position)
 *
 * Case 2: p[j-1] == '.' or p[j-1] == s[i-1] (direct match)
 *   dp[i][j] = dp[i-1][j-1]
 *   (both advance by one)
 *
 * Case 3: No match
 *   dp[i][j] = false
 *
 * =============================================================================
 * WHY dp[i-1][j] FOR ONE-OR-MORE?
 * =============================================================================
 * If we're at "a*" and want to match 2 'a's:
 *   dp[2]["a*"] checks dp[1]["a*"]  (consumed one 'a', can still use a*)
 *   dp[1]["a*"] checks dp[0]["a*"]  (consumed another 'a', can still use a*)
 *   dp[0]["a*"] = dp[0][""] = true   (zero more, done!)
 *
 * This elegantly handles arbitrary repetition through recursion/iteration.
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(m * n) where m = |s|, n = |p|
 * Space: O(m * n) for DP table (can optimize to O(n) with rolling array)
 *
 * =============================================================================
 * UNDER THE HOOD: Index Mapping
 * =============================================================================
 * DP uses 1-based indexing: dp[i][j] refers to s[0..i-1] and p[0..j-1]
 *
 * When accessing strings:
 *   s[i-1] is the i-th character (0-indexed in string)
 *   p[j-1] is the j-th character
 *
 * This allows dp[0][*] to represent empty string matching various patterns.
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

class Solution {
public:
    bool isMatch(const std::string& s, const std::string& p) {
        int m = s.size();
        int n = p.size();

        // dp[i][j] = true if s[0:i] matches p[0:j]
        std::vector<std::vector<bool>> dp(m + 1, std::vector<bool>(n + 1, false));

        std::cout << "\n=== BUILDING DP TABLE ===\n";
        std::cout << "String s: \"" << s << "\" (length " << m << ")\n";
        std::cout << "Pattern p: \"" << p << "\" (length " << n << ")\n\n";

        // BASE CASE: Empty string matches empty pattern
        dp[0][0] = true;
        std::cout << "Base: dp[0][0] = true (empty matches empty)\n";

        // BASE CASE: Patterns like "a*", "a*b*" can match empty string
        // These have * at even positions (1-indexed: 2, 4, 6, ...)
        std::cout << "Checking patterns that match empty string:\n";
        for (int j = 2; j <= n; j += 2) {
            if (p[j - 1] == '*') {
                dp[0][j] = dp[0][j - 2];
                std::cout << "  dp[0][" << j << "] = dp[0][" << j-2 << "] = "
                          << (dp[0][j] ? "true" : "false")
                          << " (pattern \"" << p.substr(0, j) << "\")\n";
            }
        }

        std::cout << "\nFilling DP table:\n";

        // Fill DP table
        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                char sc = s[i - 1];  // Current string character
                char pc = p[j - 1];  // Current pattern character

                if (pc == '*') {
                    // CASE 1: Pattern ends with '*'
                    // The star applies to p[j-2]
                    char starChar = p[j - 2];  // Character before *

                    // Option A: Zero occurrences - skip "c*"
                    dp[i][j] = dp[i][j - 2];

                    // Option B: One or more occurrences
                    // If the character before * matches current string char
                    if (starChar == '.' || starChar == sc) {
                        dp[i][j] = dp[i][j] || dp[i - 1][j];
                    }

                    if (dp[i][j]) {
                        std::cout << "  dp[" << i << "][" << j << "] = true "
                                  << "(s[" << i-1 << "]='" << sc << "' vs p[" << j-2 << ":" << j-1 << "]=\"" << starChar << "*\")\n";
                    }

                } else if (pc == '.' || pc == sc) {
                    // CASE 2: Direct match or '.' wildcard
                    dp[i][j] = dp[i - 1][j - 1];

                    if (dp[i][j]) {
                        std::cout << "  dp[" << i << "][" << j << "] = true "
                                  << "(s[" << i-1 << "]='" << sc << "' matches p[" << j-1 << "]='" << pc << "')\n";
                    }
                }
                // CASE 3: No match - dp[i][j] stays false
            }
        }

        // Print final DP table
        std::cout << "\nFinal DP table:\n";
        std::cout << "        ";
        for (int j = 0; j <= n; ++j) {
            if (j == 0) std::cout << "\"\" ";
            else std::cout << p[j-1] << "  ";
        }
        std::cout << "\n";

        for (int i = 0; i <= m; ++i) {
            if (i == 0) std::cout << "  \"\": ";
            else std::cout << "  " << s[i-1] << ":  ";

            for (int j = 0; j <= n; ++j) {
                std::cout << (dp[i][j] ? "T  " : "F  ");
            }
            std::cout << "\n";
        }

        return dp[m][n];
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Cannot open file: " << argv[1] << "\n";
        return 1;
    }

    std::string s, p;
    std::getline(fin, s);
    std::getline(fin, p);

    std::cout << "=== REGULAR EXPRESSION MATCHING ===\n";
    std::cout << "String:  \"" << s << "\"\n";
    std::cout << "Pattern: \"" << p << "\"\n";

    Solution solution;
    bool result = solution.isMatch(s, p);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "\"" << s << "\" matches \"" << p << "\": "
              << (result ? "TRUE" : "FALSE") << "\n";

    return 0;
}
