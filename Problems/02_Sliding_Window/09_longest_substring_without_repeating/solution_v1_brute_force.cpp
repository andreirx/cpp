/**
 * Longest Substring Without Repeating - Brute Force
 *
 * Approach: Check every substring for uniqueness
 * Time Complexity: O(n³) - n² substrings, O(n) each to check
 * Space Complexity: O(min(n, charset))
 */

#include <string>
#include <unordered_set>
#include <algorithm>

class Solution {
public:
    int lengthOfLongestSubstring(std::string s) {
        int n = s.length();
        int maxLen = 0;

        // Try every substring
        for (int i = 0; i < n; ++i) {
            for (int j = i; j < n; ++j) {
                if (allUnique(s, i, j)) {
                    maxLen = std::max(maxLen, j - i + 1);
                }
            }
        }

        return maxLen;
    }

private:
    bool allUnique(const std::string& s, int start, int end) {
        std::unordered_set<char> chars;
        for (int i = start; i <= end; ++i) {
            if (chars.count(s[i])) {
                return false;
            }
            chars.insert(s[i]);
        }
        return true;
    }
};

// Note: Too slow for n = 5*10^4. Use sliding window instead.
