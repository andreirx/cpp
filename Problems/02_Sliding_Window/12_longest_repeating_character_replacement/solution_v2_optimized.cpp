/**
 * Longest Repeating Character Replacement - Optimized (Never Shrink)
 *
 * Approach: Maintain window size, only grow when possible
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 *
 * Key Insight: We only care about finding LONGER windows.
 * When window becomes invalid, slide it (don't shrink).
 */

#include <string>
#include <algorithm>

class Solution {
public:
    int characterReplacement(std::string s, int k) {
        int count[26] = {};
        int maxFreq = 0;
        int left = 0;

        for (int right = 0; right < static_cast<int>(s.length()); ++right) {
            count[s[right] - 'A']++;
            maxFreq = std::max(maxFreq, count[s[right] - 'A']);

            // If window is invalid, slide it (maintain size)
            if (right - left + 1 - maxFreq > k) {
                count[s[left] - 'A']--;
                left++;
                // Window size stays the same (both pointers moved by 1)
            }
            // If valid, window grows (only right moved)
        }

        // Final answer is the window size
        return static_cast<int>(s.length()) - left;
    }
};

/*
 * Why this works:
 *
 * 1. We start with window size 0
 * 2. When we find a valid window, we record its size
 * 3. When invalid, we slide (maintaining size), hoping to find valid again
 * 4. When valid again, we can grow
 *
 * We never need to shrink because:
 * - Shrinking only helps if a SMALLER window is optimal
 * - We're looking for LONGEST, so smaller is never optimal
 * - Sliding maintains our "best so far" size
 *
 * maxFreq doesn't need to be recalculated because:
 * - We only grow when maxFreq increases (or we get lucky with k)
 * - If maxFreq decreased, we'd need HIGHER maxFreq to grow anyway
 * - Keeping historical max is safe for finding longer windows
 */

// More explicit version showing the invariant
class SolutionExplicit {
public:
    int characterReplacement(std::string s, int k) {
        int count[26] = {};
        int maxFreq = 0;
        int left = 0;
        int windowSize = 0;

        for (int right = 0; right < static_cast<int>(s.length()); ++right) {
            count[s[right] - 'A']++;
            maxFreq = std::max(maxFreq, count[s[right] - 'A']);

            int currentSize = right - left + 1;
            int replacementsNeeded = currentSize - maxFreq;

            if (replacementsNeeded <= k) {
                // Valid: we can grow the best answer
                windowSize = std::max(windowSize, currentSize);
            } else {
                // Invalid: slide window
                count[s[left] - 'A']--;
                left++;
            }
        }

        return windowSize;
    }
};
