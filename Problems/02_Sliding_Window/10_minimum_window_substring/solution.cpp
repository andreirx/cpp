/**
 * Minimum Window Substring - Variable Sliding Window with Frequency Matching
 * 
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Find SHORTEST substring of s containing ALL characters of t.
 *
 * Two-pointer sliding window:
 *   1. EXPAND right until window contains all required characters
 *   2. CONTRACT left while window remains valid (to minimize)
 *   3. Track minimum valid window seen
 *
 * KEY METRIC: "formed" counter
 *   - Tracks how many DISTINCT characters have met their required count
 *   - When formed == required, window is valid
 *
 * ============================================================================
 * WHY TWO FREQUENCY MAPS?
 * ============================================================================
 *
 * need[char] = count required in target string t
 * window[char] = count currently in window
 *
 * A character is "satisfied" when window[c] >= need[c].
 *
 * OPTIMIZATION: Track "formed" separately
 *   - formed = number of distinct chars fully satisfied
 *   - Checking formed == required is O(1)
 *   - Without this: would need O(charset) comparison each step
 *
 * ============================================================================
 * EXPAND-CONTRACT PATTERN
 * ============================================================================
 *
 * EXPAND (outer loop):
 *   - Move right pointer
 *   - Add s[right] to window
 *   - Check if this character now satisfies its requirement
 *   - If formed == required, enter CONTRACT phase
 *
 * CONTRACT (inner while):
 *   - Window is valid, try to shrink
 *   - Record if current window is minimum
 *   - Remove s[left] from window
 *   - If removing breaks a requirement, exit CONTRACT
 *   - Move left pointer
 *
 * WHY while (not if) for CONTRACT?
 * We might be able to remove multiple characters while staying valid.
 * Example: "ADOBECODEBANC" with t="ABC"
 *   Window "ADOBEC" is valid, but "DOBEC", "OBEC", "BEC" still valid!
 *   Keep shrinking until removing any more would break validity.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time: O(|s| + |t|)
 *   - Build need map: O(|t|)
 *   - Each character in s visited at most twice (once by right, once by left)
 *   - All map operations: O(1) average
 *
 * Space: O(|s| + |t|)
 *   - need map: O(|t|) entries
 *   - window map: O(|s|) worst case
 *   - In practice, bounded by charset size
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <climits>  // INT_MAX

void printWindow(const std::string& s, int left, int right) {
    std::cout << "  \"";
    for (size_t i = 0; i < s.size(); ++i) {
        if (i == static_cast<size_t>(left)) std::cout << "[";
        std::cout << s[i];
        if (i == static_cast<size_t>(right)) std::cout << "]";
    }
    std::cout << "\"\n";
}

void printCounts(const std::unordered_map<char, int>& need,
                 const std::unordered_map<char, int>& window) {
    std::cout << "  Need: {";
    bool first = true;
    for (const auto& p : need) {
        if (!first) std::cout << ", ";
        std::cout << p.first << ":" << p.second;
        first = false;
    }
    std::cout << "} | Window: {";
    first = true;
    for (const auto& p : window) {
        if (p.second > 0) {
            if (!first) std::cout << ", ";
            std::cout << p.first << ":" << p.second;
            first = false;
        }
    }
    std::cout << "}\n";
}

std::string minWindow(const std::string& s, const std::string& t) {
    // Edge cases
    if (s.empty() || t.empty() || s.length() < t.length()) return "";

    /**
     * REQUIREMENT MAP
     *
     * need[char] = how many of this char required
     *
     * Note: t might have duplicates. "AAB" means we need 2 A's and 1 B.
     */
    std::unordered_map<char, int> need, window;
    for (char c : t) need[c]++;

    /**
     * TRACKING VARIABLES
     *
     * required: number of DISTINCT characters we need to satisfy
     * formed: number of distinct characters currently satisfied in window
     *
     * A character is "satisfied" when window[c] >= need[c].
     * Window is valid when formed == required.
     */
    int required = need.size();  // Distinct chars, not total count
    int formed = 0;

    int left = 0;
    int minLen = INT_MAX, minLeft = 0;  // Track best result

    std::cout << "\n=== SLIDING WINDOW ALGORITHM ===\n";
    std::cout << "Target string t = \"" << t << "\"\n";
    std::cout << "Required distinct chars: " << required << "\n";
    std::cout << "Expand right until valid, then shrink left while valid\n\n";

    /**
     * EXPAND PHASE: Move right pointer through string
     */
    for (int right = 0; right < static_cast<int>(s.size()); ++right) {
        char c = s[right];
        window[c]++;

        std::cout << "--- right=" << right << " '" << c << "' ---\n";
        printWindow(s, left, right);

        /**
         * CHECK IF THIS CHARACTER NOW SATISFIED
         *
         * Only check if c is in need (we don't care about other chars).
         * Increment formed only when count EXACTLY meets requirement.
         * (== not >=, to count each satisfaction exactly once)
         */
        if (need.count(c) && window[c] == need[c]) {
            formed++;
            std::cout << "  Char '" << c << "' satisfied! formed=" << formed << "/" << required << "\n";
        }

        /**
         * CONTRACT PHASE: Shrink window while valid
         *
         * Keep shrinking as long as window contains all required chars.
         * Each shrink might give us a smaller valid window.
         */
        while (formed == required) {
            int windowLen = right - left + 1;
            std::cout << "  VALID WINDOW len=" << windowLen;

            // Update minimum if current is smaller
            if (windowLen < minLen) {
                minLen = windowLen;
                minLeft = left;
                std::cout << " NEW MIN!";
            }
            std::cout << "\n";

            /**
             * TRY TO SHRINK: Remove leftmost character
             */
            char d = s[left];
            std::cout << "  Shrinking: remove '" << d << "' from left\n";

            /**
             * CHECK IF REMOVAL BREAKS REQUIREMENT
             *
             * If d is a required char AND we're at exact count,
             * removing it will unsatisfy this character.
             */
            if (need.count(d) && window[d] == need[d]) {
                formed--;
                std::cout << "  Char '" << d << "' no longer satisfied, formed=" << formed << "\n";
            }

            window[d]--;
            left++;
            printWindow(s, left, right);
        }

        std::cout << "\n";
    }

    /**
     * RETURN RESULT
     *
     * If minLen never updated (still INT_MAX), no valid window found.
     * Otherwise, extract substring from s using saved position and length.
     */
    return minLen == INT_MAX ? "" : s.substr(minLeft, minLen);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    std::string s, t;
    std::getline(fin, s);
    std::getline(fin, t);

    std::cout << "=== MINIMUM WINDOW SUBSTRING ===\n";
    std::cout << "s = \"" << s << "\"\n";
    std::cout << "t = \"" << t << "\"\n";

    std::string result = minWindow(s, t);

    std::cout << "=== FINAL RESULT ===\n";
    if (result.empty()) {
        std::cout << "No valid window found!\n";
    } else {
        std::cout << "Minimum window: \"" << result << "\" (length " << result.size() << ")\n";
    }

    return 0;
}
