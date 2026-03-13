/**
 * Valid Anagram - Count Array Solution (Optimal for fixed alphabet)
 *
 * Approach: Count characters, arrays for s and t should match
 * Time Complexity: O(n)
 * Space Complexity: O(1) - fixed 26-element array
 */

#include <string>
#include <array>

class Solution {
public:
    bool isAnagram(const std::string& s, const std::string& t) {
        // Quick length check - O(1)
        if (s.length() != t.length()) {
            return false;
        }

        // Count array: increment for s, decrement for t
        std::array<int, 26> count = {};  // Zero-initialized

        // Single pass through both strings
        for (size_t i = 0; i < s.length(); ++i) {
            count[s[i] - 'a']++;
            count[t[i] - 'a']--;
        }

        // Check all counts are zero
        for (int c : count) {
            if (c != 0) {
                return false;
            }
        }

        return true;
    }
};

/*
 * Walkthrough:
 * s = "anagram", t = "nagaram"
 *
 * After processing:
 *   a: +3 (anagram) - 3 (nagaram) = 0
 *   g: +1 - 1 = 0
 *   m: +1 - 1 = 0
 *   n: +1 - 1 = 0
 *   r: +1 - 1 = 0
 *   All zeros → true
 */

// Alternative: Two separate count arrays
class SolutionTwoArrays {
public:
    bool isAnagram(const std::string& s, const std::string& t) {
        if (s.length() != t.length()) return false;

        std::array<int, 26> countS = {};
        std::array<int, 26> countT = {};

        for (char c : s) countS[c - 'a']++;
        for (char c : t) countT[c - 'a']++;

        return countS == countT;
    }
};
