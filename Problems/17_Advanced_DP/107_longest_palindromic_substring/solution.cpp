/*******************************************************************************
 * Longest Palindromic Substring - Expand Around Center
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * A palindrome mirrors around its center. There are two types:
 *   - Odd length "aba": center is single char 'b'
 *   - Even length "abba": center is between two 'b's
 *
 * For string of length n:
 *   - n single-char centers (odd palindromes)
 *   - n-1 between-char centers (even palindromes)
 *   - Total: 2n-1 possible centers
 *
 * For each center, expand outward while characters match.
 *
 * =============================================================================
 * ALGORITHM
 * =============================================================================
 * For each position i:
 *   1. Expand around i (odd length: "a", "aba", "abcba", ...)
 *   2. Expand around (i, i+1) (even length: "aa", "abba", ...)
 *   3. Track the longest palindrome found
 *
 * expand(left, right):
 *   while left >= 0 AND right < n AND s[left] == s[right]:
 *     update longest if current is longer
 *     left--, right++
 *
 * =============================================================================
 * WHY THIS WORKS
 * =============================================================================
 * If s[left..right] is a palindrome and s[left-1] == s[right+1],
 * then s[left-1..right+1] is also a palindrome.
 *
 * Starting from every possible center guarantees we find all palindromes.
 * We only need to track the longest one.
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(n^2) - 2n-1 centers, O(n) expansion each (worst case)
 * Space: O(1) - just tracking start position and length
 *
 * Compare to 2D DP approach:
 *   Time:  O(n^2) - same
 *   Space: O(n^2) - needs full dp table
 *
 * Expand around center is preferred due to O(1) space.
 *
 * =============================================================================
 * UNDER THE HOOD: Cache Performance
 * =============================================================================
 * This algorithm has good cache behavior because:
 *   - Expansion accesses consecutive memory locations (s[left], s[right])
 *   - No random access into large 2D array
 *   - String characters fit in L1 cache for moderate n
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

class Solution {
public:
    // Approach 1: Expand Around Center (O(1) space)
    std::string longestPalindromeExpand(const std::string& s) {
        if (s.empty()) return "";

        int n = s.size();
        int start = 0;      // Start index of longest palindrome
        int maxLen = 1;     // Length of longest palindrome

        std::cout << "\n=== EXPAND AROUND CENTER ===\n";
        std::cout << "String: \"" << s << "\"\n";
        std::cout << "Length: " << n << "\n";
        std::cout << "Possible centers: " << 2 * n - 1 << "\n\n";

        // Lambda to expand from given center
        // Captures start and maxLen by reference to update them
        auto expand = [&](int left, int right, const char* type) {
            std::cout << "  " << type << " center at ";
            if (left == right) {
                std::cout << "index " << left << " ('" << s[left] << "'): ";
            } else {
                std::cout << "between " << left << " and " << right << ": ";
            }

            int expansions = 0;
            while (left >= 0 && right < n && s[left] == s[right]) {
                int len = right - left + 1;
                if (len > maxLen) {
                    start = left;
                    maxLen = len;
                    std::cout << "\n    NEW MAX: \"" << s.substr(left, len) << "\" (len " << len << ")";
                }
                ++expansions;
                --left;
                ++right;
            }

            if (expansions == 0) {
                std::cout << "no match";
            } else if (expansions == 1) {
                std::cout << "single char only";
            }
            std::cout << "\n";
        };

        // Try all centers
        for (int i = 0; i < n; ++i) {
            std::cout << "Position " << i << " ('" << s[i] << "'):\n";

            // Odd-length palindrome (center at single char)
            expand(i, i, "Odd ");

            // Even-length palindrome (center between two chars)
            if (i + 1 < n) {
                expand(i, i + 1, "Even");
            }
        }

        std::cout << "\n";
        return s.substr(start, maxLen);
    }

    // Approach 2: 2D DP (O(n^2) space) - for comparison
    std::string longestPalindromeDP(const std::string& s) {
        if (s.empty()) return "";

        int n = s.size();
        std::vector<std::vector<bool>> dp(n, std::vector<bool>(n, false));
        int start = 0, maxLen = 1;

        std::cout << "\n=== 2D DP APPROACH ===\n";

        // Base case: single characters
        for (int i = 0; i < n; ++i) {
            dp[i][i] = true;
        }
        std::cout << "Base: All single chars are palindromes\n";

        // Base case: length 2
        for (int i = 0; i < n - 1; ++i) {
            if (s[i] == s[i + 1]) {
                dp[i][i + 1] = true;
                start = i;
                maxLen = 2;
                std::cout << "Found length-2: \"" << s.substr(i, 2) << "\" at [" << i << "," << i+1 << "]\n";
            }
        }

        // Fill for lengths 3 to n
        for (int len = 3; len <= n; ++len) {
            for (int i = 0; i <= n - len; ++i) {
                int j = i + len - 1;

                // s[i..j] is palindrome if:
                // 1. s[i] == s[j] (endpoints match)
                // 2. s[i+1..j-1] is palindrome (interior is palindrome)
                if (s[i] == s[j] && dp[i + 1][j - 1]) {
                    dp[i][j] = true;
                    start = i;
                    maxLen = len;
                    std::cout << "Found length-" << len << ": \"" << s.substr(i, len)
                              << "\" at [" << i << "," << j << "]\n";
                }
            }
        }

        // Print DP table
        std::cout << "\nDP Table (T=palindrome):\n";
        std::cout << "     ";
        for (int j = 0; j < n; ++j) std::cout << j << " ";
        std::cout << "\n";

        for (int i = 0; i < n; ++i) {
            std::cout << "  " << i << ": ";
            for (int j = 0; j < n; ++j) {
                if (j < i) {
                    std::cout << "- ";
                } else {
                    std::cout << (dp[i][j] ? "T " : "F ");
                }
            }
            std::cout << "\n";
        }
        std::cout << "\n";

        return s.substr(start, maxLen);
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

    std::string s;
    std::getline(fin, s);

    std::cout << "=== LONGEST PALINDROMIC SUBSTRING ===\n";
    std::cout << "Input: \"" << s << "\"\n";

    Solution solution;

    // Run expand approach
    std::string result1 = solution.longestPalindromeExpand(s);

    // Run DP approach (for comparison)
    std::string result2 = solution.longestPalindromeDP(s);

    std::cout << "=== RESULT ===\n";
    std::cout << "Expand Around Center: \"" << result1 << "\" (length " << result1.size() << ")\n";
    std::cout << "2D DP Approach:       \"" << result2 << "\" (length " << result2.size() << ")\n";

    if (result1.size() == result2.size()) {
        std::cout << "\nBoth approaches found palindrome of same length.\n";
        std::cout << "(May differ if multiple palindromes of same length exist)\n";
    }

    return 0;
}
