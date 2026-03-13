/**
 * Permutation in String - Fixed Sliding Window with Frequency Matching
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * A permutation has the SAME characters, just in different order.
 * "abc" permutations: "abc", "acb", "bac", "bca", "cab", "cba"
 *
 * KEY OBSERVATION:
 *   Permutation ⟺ Same character frequencies
 *
 * Instead of generating all permutations (k!), compare frequency counts.
 *
 * FIXED WINDOW APPROACH:
 *   - Window size = len(s1) (permutation must have same length)
 *   - Slide window through s2
 *   - At each position, compare frequency arrays
 *
 * ============================================================================
 * WHY ARRAY[26] INSTEAD OF HASHMAP?
 * ============================================================================
 *
 * Problem states lowercase English letters only.
 *
 * Array benefits:
 *   - O(1) access (no hashing overhead)
 *   - O(26) comparison vs O(k) hashmap iteration
 *   - Cache-friendly memory layout
 *   - vector::operator== works directly for comparison
 *
 * For larger character sets (Unicode), HashMap would be necessary.
 *
 * ============================================================================
 * ALGORITHM
 * ============================================================================
 *
 * 1. Count character frequencies in s1 → target frequency array
 * 2. Initialize window frequency array with first |s1| chars of s2
 * 3. Compare: if equal, found permutation!
 * 4. Slide: remove leftmost char count, add new right char count
 * 5. Repeat until window reaches end of s2
 *
 * OPTIMIZATION: Count matches instead of comparing arrays
 *   - Track how many positions have equal counts
 *   - When matches == 26, frequencies are identical
 *   - Each slide updates at most 2 counts → O(1) per slide
 *   - But array comparison is also O(26) = O(1), so not critical
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Let n = |s1|, m = |s2|
 *
 * Time: O(m)
 *   - Build s1 frequency: O(n)
 *   - Build initial window: O(n)
 *   - Slide through remaining m-n positions: O(m-n)
 *   - Each comparison: O(26) = O(1)
 *   - Total: O(n + n + m) = O(m)
 *
 * Space: O(1)
 *   - Two arrays of size 26
 *   - Constant regardless of input size
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

bool checkInclusion(const std::string& s1, const std::string& s2) {
    int n1 = s1.length(), n2 = s2.length();

    // Permutation can't exist if pattern longer than text
    if (n1 > n2) return false;

    /**
     * FREQUENCY ARRAYS
     *
     * Size 26 for lowercase letters a-z.
     * Index 0 = 'a', index 1 = 'b', ..., index 25 = 'z'
     *
     * Access: array[c - 'a'] where c is the character
     * 'a' - 'a' = 0, 'b' - 'a' = 1, etc.
     *
     * Initialize all to 0 (no characters seen yet).
     */
    std::vector<int> s1Count(26, 0), windowCount(26, 0);

    /**
     * BUILD TARGET FREQUENCY: Count chars in pattern s1
     */
    for (char c : s1) {
        s1Count[c - 'a']++;  // c - 'a' maps char to 0-25
    }

    std::cout << "\n=== SLIDING WINDOW (size " << n1 << ") ===\n";
    std::cout << "Looking for any permutation of \"" << s1 << "\" in \"" << s2 << "\"\n\n";

    // Print target character counts
    std::cout << "Target counts: [";
    for (int i = 0; i < 26; ++i) {
        if (s1Count[i] > 0) {
            std::cout << static_cast<char>('a' + i) << ":" << s1Count[i] << " ";
        }
    }
    std::cout << "]\n\n";

    /**
     * SLIDING WINDOW LOOP
     *
     * i is the right edge of window.
     * Window is valid (full size) when i >= n1 - 1.
     */
    for (int i = 0; i < n2; ++i) {
        /**
         * ADD RIGHT CHARACTER
         *
         * Expand window by including s2[i].
         */
        windowCount[s2[i] - 'a']++;

        /**
         * REMOVE LEFT CHARACTER (if window exceeds size)
         *
         * When window has more than n1 characters, remove leftmost.
         * The leftmost character is at index (i - n1).
         */
        if (i >= n1) {
            windowCount[s2[i - n1] - 'a']--;
        }

        /**
         * CHECK MATCH (once window reaches full size)
         *
         * Window is full when i >= n1 - 1 (0-indexed, so n1 chars total).
         *
         * Vector comparison: operator== checks element-by-element.
         * Returns true iff all 26 positions match.
         *
         * UNDER THE HOOD of vector comparison:
         *   - Check sizes equal (both 26, so yes)
         *   - Compare elements 0 to 25
         *   - All equal → return true
         *   - Any differ → return false
         */
        if (i >= n1 - 1) {
            // Window spans [i - n1 + 1, i]
            std::cout << "Window [" << i - n1 + 1 << ".." << i << "]: \""
                      << s2.substr(i - n1 + 1, n1) << "\"\n";

            // Print current window counts
            std::cout << "  Window counts: [";
            for (int j = 0; j < 26; ++j) {
                if (windowCount[j] > 0) {
                    std::cout << static_cast<char>('a' + j) << ":" << windowCount[j] << " ";
                }
            }
            std::cout << "]\n";

            /**
             * FREQUENCY COMPARISON
             *
             * If windowCount == s1Count, we found a permutation!
             * The characters in window exactly match s1's characters.
             */
            if (windowCount == s1Count) {
                std::cout << "  MATCH! Found permutation\n";
                return true;
            } else {
                std::cout << "  No match\n";
            }
            std::cout << "\n";
        }
    }

    // No permutation found after checking all windows
    return false;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    std::string s1, s2;
    fin >> s1 >> s2;

    std::cout << "=== PERMUTATION IN STRING ===\n";
    std::cout << "s1 = \"" << s1 << "\" (pattern)\n";
    std::cout << "s2 = \"" << s2 << "\" (text)\n";

    bool result = checkInclusion(s1, s2);

    std::cout << "=== RESULT ===\n";
    std::cout << "Contains permutation: " << (result ? "YES" : "NO") << "\n";

    return 0;
}
