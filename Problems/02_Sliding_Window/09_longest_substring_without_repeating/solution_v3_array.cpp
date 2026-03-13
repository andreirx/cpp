/**
 * Longest Substring Without Repeating - Array-based (Fastest)
 *
 * Approach: Use fixed array instead of hash map for ASCII chars
 * Time Complexity: O(n)
 * Space Complexity: O(1) - fixed 128 slots for ASCII
 */

#include <string>
#include <algorithm>
#include <cstring>

class Solution {
public:
    int lengthOfLongestSubstring(std::string s) {
        // Array to store last seen index for each ASCII character
        // Initialize to -1 (never seen)
        int lastSeen[128];
        std::memset(lastSeen, -1, sizeof(lastSeen));

        int maxLen = 0;
        int left = 0;

        for (int right = 0; right < static_cast<int>(s.length()); ++right) {
            char c = s[right];

            // If character was seen before AND within current window
            if (lastSeen[c] >= left) {
                left = lastSeen[c] + 1;
            }

            lastSeen[c] = right;
            maxLen = std::max(maxLen, right - left + 1);
        }

        return maxLen;
    }
};

/*
 * Why is this faster than unordered_map?
 *
 * 1. No hashing overhead - direct array indexing
 * 2. Better cache locality - contiguous memory
 * 3. No dynamic memory allocation
 *
 * Trade-off:
 * - Only works for known, bounded character sets
 * - Wastes space if character set is sparse
 *
 * For Unicode: use unordered_map
 * For ASCII: use array[128]
 * For lowercase only: use array[26]
 */

// Version for lowercase English only
class SolutionLowercase {
public:
    int lengthOfLongestSubstring(std::string s) {
        int lastSeen[26];
        std::fill(lastSeen, lastSeen + 26, -1);

        int maxLen = 0;
        int left = 0;

        for (int right = 0; right < static_cast<int>(s.length()); ++right) {
            int idx = s[right] - 'a';

            if (lastSeen[idx] >= left) {
                left = lastSeen[idx] + 1;
            }

            lastSeen[idx] = right;
            maxLen = std::max(maxLen, right - left + 1);
        }

        return maxLen;
    }
};
