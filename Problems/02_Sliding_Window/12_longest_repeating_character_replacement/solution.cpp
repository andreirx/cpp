/**
 * Longest Repeating Character Replacement - Variable Sliding Window
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * We can replace at most k characters. What's the longest substring where
 * all characters can become the same?
 *
 * KEY OBSERVATION:
 *   In a valid window of length L with dominant character appearing maxFreq times:
 *     - Characters to replace = L - maxFreq
 *     - Valid if: L - maxFreq <= k
 *
 * GREEDY STRATEGY:
 *   Keep the most frequent character, replace others.
 *   This minimizes replacements needed.
 *
 * Example: "AABABBA", k=1
 *   Window "AABA": A appears 3 times, length 4
 *   Replacements needed: 4 - 3 = 1 <= k ✓
 *
 * ============================================================================
 * WHY maxFreq DOESN'T NEED RECALCULATION
 * ============================================================================
 *
 * SUBTLE OPTIMIZATION: We don't update maxFreq when shrinking.
 *
 * When we shrink the window, the actual max frequency might decrease.
 * But we only care about finding a LONGER valid window.
 *
 * If window was valid with maxFreq = M, shrinking can't help us find
 * a longer window. We only need to accurately know when a LARGER
 * maxFreq is found (which only happens when expanding).
 *
 * This is safe because:
 *   - Overestimated maxFreq makes window shrink more (conservative)
 *   - We won't miss any valid longer windows
 *   - We might shrink unnecessarily, but still O(n) total
 *
 * ============================================================================
 * ALGORITHM FLOW
 * ============================================================================
 *
 * EXPAND: Add s[right] to window
 *   - Update count[s[right]]
 *   - Update maxFreq if this char now has highest count
 *
 * CHECK VALIDITY:
 *   - If (window_size - maxFreq) > k, window invalid
 *   - Need to shrink
 *
 * SHRINK: Remove s[left], increment left
 *   - Repeat until window valid
 *
 * TRACK: Record window size as potential answer
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time: O(n)
 *   - Each character visited at most twice (by right, by left)
 *   - All operations per visit: O(1)
 *
 * Space: O(26) = O(1)
 *   - Frequency map for uppercase letters
 *   - Could use array[26] for slightly better constant factor
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <algorithm>

int characterReplacement(const std::string& s, int k) {
    /**
     * FREQUENCY MAP
     *
     * count[c] = number of times character c appears in current window.
     *
     * We use unordered_map for flexibility (handles any characters).
     * For known charset (uppercase only), array[26] is faster.
     */
    std::unordered_map<char, int> count;

    /**
     * maxFreq: highest frequency of any single character in current window
     *
     * IMPORTANT: We only increase this, never decrease.
     * See explanation above for why this is safe.
     */
    int maxFreq = 0;

    int left = 0;
    int result = 0;

    std::cout << "\n=== SLIDING WINDOW ===\n";
    std::cout << "Window valid if: (window_size - max_char_freq) <= k\n";
    std::cout << "k = " << k << " replacements allowed\n\n";

    /**
     * MAIN LOOP: Expand right pointer
     */
    for (int right = 0; right < static_cast<int>(s.length()); ++right) {
        /**
         * EXPAND: Add character to window
         */
        count[s[right]]++;

        /**
         * UPDATE maxFreq
         *
         * Only check against the character we just added.
         * If it now has highest frequency, update maxFreq.
         */
        maxFreq = std::max(maxFreq, count[s[right]]);

        std::cout << "right=" << right << " ('" << s[right] << "'):\n";
        std::cout << "  Window: \"" << s.substr(left, right - left + 1) << "\"\n";

        // Print character counts
        std::cout << "  Counts: {";
        bool first = true;
        for (const auto& p : count) {
            if (p.second > 0) {
                if (!first) std::cout << ", ";
                std::cout << p.first << ":" << p.second;
                first = false;
            }
        }
        std::cout << "}\n";

        int windowSize = right - left + 1;
        std::cout << "  maxFreq=" << maxFreq << ", window_size=" << windowSize << "\n";

        /**
         * VALIDITY CHECK
         *
         * Characters to replace = windowSize - maxFreq
         * If > k, we need to shrink.
         */
        int replacements = windowSize - maxFreq;
        std::cout << "  Replacements needed: " << replacements;

        /**
         * SHRINK: Contract window while invalid
         *
         * Remove leftmost character, move left pointer.
         * Repeat until window becomes valid.
         *
         * Note: We don't recalculate maxFreq.
         * The window will keep shrinking until valid.
         */
        while ((right - left + 1) - maxFreq > k) {
            std::cout << " > k, shrink\n";
            count[s[left]]--;
            left++;
            std::cout << "  Shrink: left=" << left
                      << ", window=\"" << s.substr(left, right - left + 1) << "\"\n";
            replacements = (right - left + 1) - maxFreq;
        }

        if (replacements <= k) {
            std::cout << " <= k\n";
        }

        /**
         * UPDATE RESULT
         *
         * Current window is valid. Check if it's the longest so far.
         */
        result = std::max(result, right - left + 1);
        std::cout << "  Result so far: " << result << "\n\n";
    }

    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    std::string s;
    int k;
    fin >> s >> k;

    std::cout << "=== LONGEST REPEATING CHARACTER REPLACEMENT ===\n";
    std::cout << "s = \"" << s << "\"\n";
    std::cout << "k = " << k << " (max replacements)\n";

    int result = characterReplacement(s, k);

    std::cout << "=== RESULT ===\n";
    std::cout << "Longest substring: " << result << "\n";

    return 0;
}
