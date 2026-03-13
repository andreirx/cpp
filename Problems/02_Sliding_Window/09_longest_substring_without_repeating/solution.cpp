/**
 * Longest Substring Without Repeating Characters - Variable Sliding Window
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * We need the LONGEST substring with ALL UNIQUE characters.
 *
 * VARIABLE WINDOW pattern:
 *   - Expand right: greedily add characters
 *   - Contract left: only when constraint violated (duplicate found)
 *   - Track maximum window size
 *
 * WHY NOT FIXED WINDOW?
 * We don't know the answer length in advance.
 * Variable window explores all valid lengths efficiently.
 *
 * ============================================================================
 * WINDOW INVARIANT
 * ============================================================================
 *
 * INVARIANT: Characters in window [left, right] are ALL UNIQUE.
 *
 * This invariant is maintained by:
 *   - On duplicate detection: move left PAST the previous occurrence
 *   - The lastSeen map tells us where character was last seen
 *
 * KEY INSIGHT for left pointer movement:
 *   When we see s[right] = 'a' and 'a' was last at index 5:
 *     - We must exclude index 5 from window
 *     - Set left = max(left, 5 + 1) = max(left, 6)
 *
 *   WHY max()?
 *   Previous 'a' might be BEFORE current left (already excluded).
 *   Example: "abba" - when processing second 'a', first 'a' at 0
 *   is already outside window [2, 3].
 *
 * ============================================================================
 * UNDER THE HOOD: HashMap for Last Position
 * ============================================================================
 *
 * lastSeen[char] = most recent index where char appeared
 *
 * This allows O(1) lookup of where to move left pointer.
 *
 * Alternative: HashSet + while loop to shrink
 *   - Remove chars one by one until duplicate gone
 *   - Same O(n) overall but more operations
 *
 * lastSeen approach is cleaner: jump directly to correct position.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time: O(n)
 *   - Single pass through string
 *   - Each character: O(1) map operations
 *   - Left pointer only moves forward (never backtracks)
 *
 * Space: O(min(n, charset_size))
 *   - HashMap stores at most one entry per unique character
 *   - For lowercase letters: O(26) = O(1)
 *   - For ASCII: O(128) = O(1)
 *   - For Unicode: up to O(n)
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>  // For tracking last seen position

/**
 * Visualize the current window within the string.
 * Window is marked with [brackets].
 */
void printWindow(const std::string& s, int left, int right) {
    std::cout << "  String: \"";
    for (size_t i = 0; i < s.size(); ++i) {
        if (i == static_cast<size_t>(left)) std::cout << "[";
        std::cout << s[i];
        if (i == static_cast<size_t>(right)) std::cout << "]";
    }
    std::cout << "\"\n";

    // Extract and show window substring
    std::cout << "  Window: \"" << s.substr(left, right - left + 1)
              << "\" (len=" << right - left + 1 << ")\n";
}

/**
 * Print the lastSeen map showing where each character was last found.
 */
void printLastSeen(const std::unordered_map<char, int>& lastSeen) {
    std::cout << "  LastSeen: {";
    bool first = true;
    for (const auto& p : lastSeen) {
        if (!first) std::cout << ", ";
        std::cout << "'" << p.first << "'" << p.second;
        first = false;
    }
    std::cout << "}\n";
}

int lengthOfLongestSubstring(const std::string& s) {
    /**
     * TRACKING MAP: character → last seen index
     *
     * When we see a character, we record its position.
     * If we see it again, we know exactly where to jump the left pointer.
     *
     * This avoids incrementally shrinking the window (O(n) per shrink).
     */
    std::unordered_map<char, int> lastSeen;

    int maxLen = 0;
    int left = 0;  // Left boundary of current window

    std::cout << "\n=== SLIDING WINDOW ALGORITHM ===\n";
    std::cout << "Invariant: Window [left, right] contains NO duplicates\n\n";

    /**
     * MAIN LOOP: Expand right pointer
     *
     * For each position right:
     * 1. Check if s[right] creates duplicate
     * 2. If yes, jump left pointer past previous occurrence
     * 3. Update lastSeen
     * 4. Check if current window is new maximum
     */
    for (int right = 0; right < static_cast<int>(s.size()); ++right) {
        char c = s[right];

        std::cout << "Step " << right << ": Add '" << c << "' (index " << right << ")\n";

        /**
         * DUPLICATE CHECK AND LEFT POINTER ADJUSTMENT
         *
         * If character exists in map AND its position >= left:
         *   → It's inside current window (duplicate!)
         *   → Move left past its position to exclude it
         *
         * The >= left check is crucial:
         *   - Character might be in map but OUTSIDE current window
         *   - Example: "abba" processing index 3 ('a')
         *     - 'a' in map at index 0
         *     - But window is [2,3], index 0 already excluded
         *     - No action needed
         */
        auto it = lastSeen.find(c);
        if (it != lastSeen.end() && it->second >= left) {
            std::cout << "  '" << c << "' was seen at index " << it->second << " (inside window)\n";
            std::cout << "  Move LEFT from " << left << " to " << it->second + 1 << "\n";

            // Jump left to position AFTER the duplicate
            left = it->second + 1;
        }

        /**
         * UPDATE LAST SEEN POSITION
         *
         * Whether duplicate or not, record current position.
         * This overwrites any previous entry for this character.
         */
        lastSeen[c] = right;

        // Calculate current window length
        int currentLen = right - left + 1;

        printWindow(s, left, right);
        printLastSeen(lastSeen);

        /**
         * UPDATE MAXIMUM
         *
         * We only update when current window is valid (no duplicates).
         * By construction, window is always valid after left adjustment.
         */
        if (currentLen > maxLen) {
            maxLen = currentLen;
            std::cout << "  New max length: " << maxLen << "\n";
        }
        std::cout << "\n";
    }

    return maxLen;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    std::string s;
    std::getline(fin, s);

    std::cout << "=== LONGEST SUBSTRING WITHOUT REPEATING ===\n";
    std::cout << "Input: \"" << s << "\"\n";

    int result = lengthOfLongestSubstring(s);

    std::cout << "=== FINAL RESULT ===\n";
    std::cout << "Longest substring length: " << result << "\n";

    return 0;
}
