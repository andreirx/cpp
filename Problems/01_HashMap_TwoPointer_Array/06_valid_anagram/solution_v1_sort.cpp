/**
 * Valid Anagram - Sorting Solution
 *
 * Approach: Sort both strings, compare
 * Time Complexity: O(n log n)
 * Space Complexity: O(1) if in-place, O(n) if copying
 */

#include <string>
#include <algorithm>

class Solution {
public:
    bool isAnagram(std::string s, std::string t) {
        // Quick length check
        if (s.length() != t.length()) {
            return false;
        }

        // Sort both strings
        std::sort(s.begin(), s.end());
        std::sort(t.begin(), t.end());

        // Compare
        return s == t;
    }
};

/*
 * Note: This modifies the input strings.
 * If that's not allowed, make copies first (increases space to O(n)).
 *
 * Interview Discussion:
 * - Simple and correct
 * - Not optimal (O(n log n) vs possible O(n))
 * - Mention you can do better with counting
 */
