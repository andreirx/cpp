/*******************************************************************************
 * Palindrome Partitioning - Backtracking + Palindrome Precomputation
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * Given string s, find ALL ways to partition it such that every substring
 * in the partition is a palindrome.
 *
 * Approach: Two-phase algorithm
 *   Phase 1: Precompute isPalin[i][j] for all substrings (DP)
 *   Phase 2: Backtrack to enumerate all valid partitions (DFS)
 *
 * Why precompute? During backtracking, we check many substrings.
 * Without precomputation: O(n) per check, with: O(1) per check.
 *
 * =============================================================================
 * PALINDROME DP
 * =============================================================================
 * isPalin[i][j] = true if s[i..j] is a palindrome
 *
 * RECURRENCE:
 *   isPalin[i][j] = (s[i] == s[j]) && (j - i <= 2 || isPalin[i+1][j-1])
 *
 * Why j - i <= 2?
 *   - j - i == 0: single char, always palindrome
 *   - j - i == 1: two chars, palindrome if s[i] == s[j]
 *   - j - i == 2: three chars like "aba", palindrome if endpoints match
 *
 * FILL ORDER:
 *   To compute isPalin[i][j], we need isPalin[i+1][j-1].
 *   So we must fill from larger i to smaller i.
 *
 * =============================================================================
 * BACKTRACKING STRUCTURE
 * =============================================================================
 * backtrack(start):
 *   if start == n: add current partition to result
 *   for end from start to n-1:
 *     if isPalin[start][end]:
 *       add s[start..end] to current partition
 *       backtrack(end + 1)
 *       remove s[start..end] (restore state)
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(n^2) for DP + O(n * 2^n) for backtracking = O(n * 2^n)
 * Space: O(n^2) for palindrome table + O(n) recursion depth
 *
 * Why 2^n partitions?
 *   String has n-1 gaps between characters.
 *   Each gap: partition or not = 2 choices.
 *   Maximum: 2^(n-1) partitions when all substrings are palindromes.
 *
 * =============================================================================
 * UNDER THE HOOD: Memory Layout
 * =============================================================================
 * isPalin: n x n boolean matrix
 *   Row-major storage: isPalin[i][j] at offset i*n + j
 *   Actually only use upper triangle (i <= j), but full matrix for simplicity
 *
 * vector<vector<string>> result:
 *   Outer vector: list of partitions
 *   Inner vector: one partition (list of palindrome substrings)
 *   Each string: dynamically allocated character array
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <functional>

class Solution {
private:
    std::vector<std::vector<bool>> isPalin;
    std::vector<std::vector<std::string>> result;
    std::vector<std::string> path;

    // Phase 1: Build palindrome lookup table
    void precomputePalindromes(const std::string& s) {
        int n = s.size();
        isPalin.assign(n, std::vector<bool>(n, false));

        std::cout << "\n=== PHASE 1: PALINDROME PRECOMPUTATION ===\n";
        std::cout << "Building isPalin[i][j] table for s = \"" << s << "\"\n\n";

        // Fill from larger i to smaller i
        // This ensures isPalin[i+1][j-1] is computed before isPalin[i][j]
        for (int i = n - 1; i >= 0; --i) {
            for (int j = i; j < n; ++j) {
                // Check if s[i..j] is palindrome
                // Condition: endpoints match AND interior is palindrome
                // Interior is trivially palindrome if length <= 3
                bool endpointsMatch = (s[i] == s[j]);
                bool interiorPalin = (j - i <= 2) || isPalin[i + 1][j - 1];

                if (endpointsMatch && interiorPalin) {
                    isPalin[i][j] = true;
                    std::cout << "isPalin[" << i << "][" << j << "] = true  "
                              << "(\"" << s.substr(i, j - i + 1) << "\")\n";
                }
            }
        }

        // Print the table
        std::cout << "\nPalindrome table:\n";
        std::cout << "     ";
        for (int j = 0; j < n; ++j) std::cout << j << " ";
        std::cout << "\n";

        for (int i = 0; i < n; ++i) {
            std::cout << "  " << i << ": ";
            for (int j = 0; j < n; ++j) {
                if (j < i) {
                    std::cout << "- ";
                } else {
                    std::cout << (isPalin[i][j] ? "T " : "F ");
                }
            }
            std::cout << "\n";
        }
    }

    // Phase 2: Backtrack to find all partitions
    void backtrack(const std::string& s, int start, int depth) {
        std::string indent(depth * 2, ' ');

        // Base case: reached end of string
        if (start == static_cast<int>(s.size())) {
            std::cout << indent << "Reached end! Adding partition: [";
            for (size_t i = 0; i < path.size(); ++i) {
                if (i > 0) std::cout << ", ";
                std::cout << "\"" << path[i] << "\"";
            }
            std::cout << "]\n";

            result.push_back(path);
            return;
        }

        std::cout << indent << "backtrack(start=" << start
                  << ", remaining=\"" << s.substr(start) << "\")\n";

        // Try each possible first palindrome starting at 'start'
        for (int end = start; end < static_cast<int>(s.size()); ++end) {
            std::string substring = s.substr(start, end - start + 1);

            if (isPalin[start][end]) {
                std::cout << indent << "  Trying \"" << substring
                          << "\" [" << start << ".." << end << "] - PALINDROME\n";

                // Choose: add this palindrome to current partition
                path.push_back(substring);

                // Explore: recurse on remaining string
                backtrack(s, end + 1, depth + 1);

                // Unchoose: remove for backtracking
                path.pop_back();
            } else {
                std::cout << indent << "  Skipping \"" << substring
                          << "\" [" << start << ".." << end << "] - not palindrome\n";
            }
        }
    }

public:
    std::vector<std::vector<std::string>> partition(const std::string& s) {
        result.clear();
        path.clear();

        if (s.empty()) {
            return {{}};  // Empty string has one partition: empty
        }

        precomputePalindromes(s);

        std::cout << "\n=== PHASE 2: BACKTRACKING ===\n";
        backtrack(s, 0, 0);

        return result;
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
    fin >> s;

    std::cout << "=== PALINDROME PARTITIONING ===\n";
    std::cout << "Input: \"" << s << "\"\n";
    std::cout << "Length: " << s.size() << "\n";

    Solution solution;
    auto result = solution.partition(s);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Found " << result.size() << " partition(s):\n\n";

    for (size_t i = 0; i < result.size(); ++i) {
        std::cout << "  " << (i + 1) << ". [";
        for (size_t j = 0; j < result[i].size(); ++j) {
            if (j > 0) std::cout << ", ";
            std::cout << "\"" << result[i][j] << "\"";
        }
        std::cout << "]\n";
    }

    return 0;
}
