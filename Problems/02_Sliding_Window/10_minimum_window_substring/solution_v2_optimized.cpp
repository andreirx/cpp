/**
 * Minimum Window Substring - Optimized with Arrays
 *
 * Approach: Use arrays instead of hash maps for faster access
 * Time Complexity: O(m + n)
 * Space Complexity: O(1) - fixed size arrays
 */

#include <string>
#include <climits>

class Solution {
public:
    std::string minWindow(std::string s, std::string t) {
        if (s.empty() || t.empty() || s.length() < t.length()) {
            return "";
        }

        // Use arrays for ASCII characters (faster than hash map)
        int need[128] = {};
        int window[128] = {};

        // Count required characters
        int required = 0;
        for (char c : t) {
            if (need[c] == 0) required++;  // New distinct char
            need[c]++;
        }

        int formed = 0;
        int minLen = INT_MAX, minLeft = 0;
        int left = 0;

        for (int right = 0; right < static_cast<int>(s.length()); ++right) {
            char c = s[right];
            window[c]++;

            // Check if this char reached required count
            if (need[c] > 0 && window[c] == need[c]) {
                formed++;
            }

            // Shrink while valid
            while (formed == required) {
                int windowLen = right - left + 1;
                if (windowLen < minLen) {
                    minLen = windowLen;
                    minLeft = left;
                }

                char d = s[left];
                if (need[d] > 0 && window[d] == need[d]) {
                    formed--;
                }
                window[d]--;
                left++;
            }
        }

        return minLen == INT_MAX ? "" : s.substr(minLeft, minLen);
    }
};

/*
 * Why arrays are faster:
 *
 * 1. No hashing: array[c] is O(1) guaranteed, not amortized
 * 2. Cache locality: contiguous memory
 * 3. No memory allocation: stack-allocated
 *
 * Trade-off:
 * - Uses 256 ints (1KB) even for small inputs
 * - Only works for bounded character sets (ASCII here)
 */

// Even more optimized: filter s to only relevant positions
class SolutionFiltered {
public:
    std::string minWindow(std::string s, std::string t) {
        if (s.empty() || t.empty()) return "";

        int need[128] = {};
        for (char c : t) need[c]++;

        // Filter s to only positions with chars in t
        std::vector<std::pair<int, char>> filtered;
        for (int i = 0; i < static_cast<int>(s.length()); ++i) {
            if (need[s[i]] > 0) {
                filtered.push_back({i, s[i]});
            }
        }

        int required = 0;
        for (int i = 0; i < 128; ++i) {
            if (need[i] > 0) required++;
        }

        int window[128] = {};
        int formed = 0;
        int minLen = INT_MAX, minLeft = 0;
        int left = 0;

        for (int right = 0; right < static_cast<int>(filtered.size()); ++right) {
            char c = filtered[right].second;
            window[c]++;

            if (window[c] == need[c]) formed++;

            while (formed == required) {
                int start = filtered[left].first;
                int end = filtered[right].first;
                int windowLen = end - start + 1;

                if (windowLen < minLen) {
                    minLen = windowLen;
                    minLeft = start;
                }

                char d = filtered[left].second;
                if (window[d] == need[d]) formed--;
                window[d]--;
                left++;
            }
        }

        return minLen == INT_MAX ? "" : s.substr(minLeft, minLen);
    }
};
