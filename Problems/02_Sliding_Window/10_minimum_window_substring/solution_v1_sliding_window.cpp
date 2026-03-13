/**
 * Minimum Window Substring - Sliding Window Solution
 *
 * Approach: Expand window to satisfy constraint, then shrink while valid
 * Time Complexity: O(m + n) where m = |s|, n = |t|
 * Space Complexity: O(|charset|) typically O(52) for letters
 */

#include <string>
#include <unordered_map>
#include <climits>

class Solution {
public:
    std::string minWindow(std::string s, std::string t) {
        if (s.empty() || t.empty() || s.length() < t.length()) {
            return "";
        }

        // Count characters needed from t
        std::unordered_map<char, int> need;
        for (char c : t) {
            need[c]++;
        }
        int required = need.size();  // Number of distinct chars to satisfy

        // Sliding window state
        std::unordered_map<char, int> window;
        int formed = 0;  // Chars that have required frequency

        // Result tracking
        int minLen = INT_MAX;
        int minLeft = 0;

        int left = 0;
        for (int right = 0; right < static_cast<int>(s.length()); ++right) {
            // Expand: add s[right] to window
            char c = s[right];
            window[c]++;

            // Check if this char is now satisfied
            if (need.count(c) && window[c] == need[c]) {
                formed++;
            }

            // Contract: try to shrink while window is valid
            while (formed == required) {
                // Update result if this window is smaller
                int windowLen = right - left + 1;
                if (windowLen < minLen) {
                    minLen = windowLen;
                    minLeft = left;
                }

                // Remove s[left] from window
                char d = s[left];
                if (need.count(d) && window[d] == need[d]) {
                    formed--;  // Will become invalid
                }
                window[d]--;
                left++;
            }
        }

        return minLen == INT_MAX ? "" : s.substr(minLeft, minLen);
    }
};

/*
 * Walkthrough:
 * s = "ADOBECODEBANC", t = "ABC"
 * need = {A:1, B:1, C:1}, required = 3
 *
 * Expand until valid:
 *   right=0 (A): window={A:1}, formed=1
 *   right=1 (D): window={A:1,D:1}, formed=1
 *   right=2 (O): formed=1
 *   right=3 (B): window={A:1,B:1,...}, formed=2
 *   right=4 (E): formed=2
 *   right=5 (C): window={A:1,B:1,C:1,...}, formed=3 ✓ VALID
 *
 * Shrink while valid:
 *   Window "ADOBEC" (0-5), len=6, minLen=6, minLeft=0
 *   Remove 'A': formed=2, no longer valid
 *   left=1
 *
 * Continue expanding:
 *   right=6 (O), right=7 (D), right=8 (E), right=9 (B), right=10 (A)
 *   At right=10: window has A:1,B:2,C:1, formed=3 ✓
 *
 * Shrink:
 *   Window "DOBECODEBA" wait... let's be precise
 *   Actually window is s[1..10] = "DOBECODEBA", has A:1,B:2,C:1 - not valid (need C)
 *   Keep expanding...
 *
 *   right=11 (N): still not valid
 *   right=12 (C): now valid again
 *
 * Shrink window s[1..12]:
 *   ...eventually get to "BANC" at s[9..12], len=4
 *
 * Return "BANC"
 */
