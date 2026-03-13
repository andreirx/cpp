/**
 * Longest Repeating Character Replacement - Sliding Window
 *
 * Approach: Variable window, track most frequent char, shrink when invalid
 * Time Complexity: O(n)
 * Space Complexity: O(26) = O(1)
 */

#include <string>
#include <algorithm>

class Solution {
public:
    int characterReplacement(std::string s, int k) {
        int count[26] = {};  // Frequency of each uppercase letter in window
        int maxFreq = 0;     // Most frequent char count in window
        int maxLen = 0;
        int left = 0;

        for (int right = 0; right < static_cast<int>(s.length()); ++right) {
            // Add new character to window
            count[s[right] - 'A']++;
            maxFreq = std::max(maxFreq, count[s[right] - 'A']);

            // Window size = right - left + 1
            // Characters to change = windowSize - maxFreq
            // If > k, window is invalid, shrink from left
            while (right - left + 1 - maxFreq > k) {
                count[s[left] - 'A']--;
                left++;
                // Note: We don't recalculate maxFreq here (see below)
            }

            maxLen = std::max(maxLen, right - left + 1);
        }

        return maxLen;
    }
};

/*
 * Walkthrough:
 * s = "AABABBA", k = 1
 *
 * right=0 (A): count={A:1}, maxFreq=1, window="A", len=1
 * right=1 (A): count={A:2}, maxFreq=2, window="AA", len=2
 * right=2 (B): count={A:2,B:1}, maxFreq=2, window="AAB"
 *              3-2=1 <= k, valid, len=3
 * right=3 (A): count={A:3,B:1}, maxFreq=3, window="AABA"
 *              4-3=1 <= k, valid, len=4
 * right=4 (B): count={A:3,B:2}, maxFreq=3, window="AABAB"
 *              5-3=2 > k, invalid!
 *              shrink: remove A, count={A:2,B:2}, left=1
 *              4-2=2 > k, still invalid!
 *              shrink: remove A, count={A:1,B:2}, left=2
 *              3-2=1 <= k, valid, len=3
 * right=5 (B): count={A:1,B:3}, maxFreq=3, window="BABB"
 *              4-3=1 <= k, valid, len=4
 * right=6 (A): count={A:2,B:3}, maxFreq=3, window="BABBA"
 *              5-3=2 > k, invalid!
 *              shrink: remove B, count={A:2,B:2}, left=3
 *              4-2=2 > k, still invalid!
 *              shrink: remove A, count={A:1,B:2}, left=4
 *              3-2=1 <= k, valid, len=3
 *
 * Return maxLen = 4
 */

// Why we don't need to recalculate maxFreq after shrinking:
//
// maxFreq helps determine if window is valid.
// If actual max freq is lower, window is even MORE valid.
// We might keep a window slightly longer than necessary,
// but we'll never miss the optimal answer because we only
// need maxFreq to increase to find longer valid windows.
