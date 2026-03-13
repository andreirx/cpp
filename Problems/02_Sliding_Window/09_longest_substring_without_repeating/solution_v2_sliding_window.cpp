/**
 * Longest Substring Without Repeating - Sliding Window (Optimal)
 *
 * Approach: Sliding window with hash map tracking last seen positions
 * Time Complexity: O(n)
 * Space Complexity: O(min(n, charset_size))
 */

#include <string>
#include <unordered_map>
#include <algorithm>

class Solution {
public:
    int lengthOfLongestSubstring(std::string s) {
        std::unordered_map<char, int> lastSeen;  // char -> last index
        int maxLen = 0;
        int left = 0;

        for (int right = 0; right < static_cast<int>(s.length()); ++right) {
            char c = s[right];

            // If character was seen before AND is within current window
            auto it = lastSeen.find(c);
            if (it != lastSeen.end() && it->second >= left) {
                // Move left pointer past the previous occurrence
                left = it->second + 1;
            }

            // Update last seen position for this character
            lastSeen[c] = right;

            // Update max length
            maxLen = std::max(maxLen, right - left + 1);
        }

        return maxLen;
    }
};

/*
 * Walkthrough:
 * s = "abcabcbb"
 *
 * right=0 (a): lastSeen={a:0}, left=0, len=1, max=1
 * right=1 (b): lastSeen={a:0,b:1}, left=0, len=2, max=2
 * right=2 (c): lastSeen={a:0,b:1,c:2}, left=0, len=3, max=3
 * right=3 (a): 'a' at 0 >= left(0), left=1
 *              lastSeen={a:3,b:1,c:2}, len=3, max=3
 * right=4 (b): 'b' at 1 >= left(1), left=2
 *              lastSeen={a:3,b:4,c:2}, len=3, max=3
 * right=5 (c): 'c' at 2 >= left(2), left=3
 *              lastSeen={a:3,b:4,c:5}, len=3, max=3
 * right=6 (b): 'b' at 4 >= left(3), left=5
 *              lastSeen={a:3,b:6,c:5}, len=2, max=3
 * right=7 (b): 'b' at 6 >= left(5), left=7
 *              lastSeen={a:3,b:7,c:5}, len=1, max=3
 *
 * Return 3
 */

// Alternative: Using set with one-by-one shrinking
class SolutionSet {
public:
    int lengthOfLongestSubstring(std::string s) {
        std::unordered_set<char> window;
        int maxLen = 0;
        int left = 0;

        for (int right = 0; right < static_cast<int>(s.length()); ++right) {
            // Shrink window until no duplicate
            while (window.count(s[right])) {
                window.erase(s[left]);
                ++left;
            }

            window.insert(s[right]);
            maxLen = std::max(maxLen, right - left + 1);
        }

        return maxLen;
    }
};
