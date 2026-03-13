/**
 * Valid Anagram - Unicode Solution (Follow-up)
 *
 * Approach: Use hash map instead of fixed array
 * Time Complexity: O(n)
 * Space Complexity: O(k) where k = unique characters
 */

#include <string>
#include <unordered_map>

class Solution {
public:
    bool isAnagram(const std::string& s, const std::string& t) {
        if (s.length() != t.length()) {
            return false;
        }

        std::unordered_map<char, int> count;

        // Count characters in s
        for (char c : s) {
            count[c]++;
        }

        // Subtract characters in t
        for (char c : t) {
            auto it = count.find(c);
            if (it == count.end() || it->second == 0) {
                // Character in t not in s, or count already zero
                return false;
            }
            it->second--;
        }

        // All counts should be zero (guaranteed by length check + above)
        return true;
    }
};

/*
 * For true Unicode (multi-byte characters):
 *
 * In C++11, you'd need to handle UTF-8 encoding or use wstring.
 *
 * With C++20's char8_t or external libraries:
 *
 * std::unordered_map<char32_t, int> count;
 *
 * For interview, explain the concept:
 * - Can't use fixed array (2^21 possible Unicode code points)
 * - Hash map adapts to actual character set
 * - Same O(n) time, O(k) space where k = unique chars
 */

// Early-exit optimization version
class SolutionEarlyExit {
public:
    bool isAnagram(const std::string& s, const std::string& t) {
        if (s.length() != t.length()) return false;

        std::unordered_map<char, int> count;

        for (char c : s) count[c]++;

        for (char c : t) {
            if (--count[c] < 0) {
                return false;  // More of this char in t than s
            }
        }

        return true;  // Length equal + no excess in t → must be anagram
    }
};
