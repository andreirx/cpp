/**
 * Permutation in String - Optimized with Match Counter
 *
 * Approach: Track number of characters with matching frequency
 * Time Complexity: O(n) - truly linear
 * Space Complexity: O(26) = O(1)
 */

#include <string>

class Solution {
public:
    bool checkInclusion(std::string s1, std::string s2) {
        int len1 = s1.length();
        int len2 = s2.length();

        if (len1 > len2) return false;

        int need[26] = {};
        int window[26] = {};

        for (char c : s1) {
            need[c - 'a']++;
        }

        // Count how many characters have matching frequency
        // Initially, all characters with need[c] == 0 already match
        int matches = 0;
        for (int i = 0; i < 26; ++i) {
            if (need[i] == 0) matches++;
        }

        for (int i = 0; i < len2; ++i) {
            int idx = s2[i] - 'a';

            // Add character to window
            window[idx]++;
            if (window[idx] == need[idx]) {
                matches++;  // Now matches
            } else if (window[idx] == need[idx] + 1) {
                matches--;  // Was matching, now doesn't
            }

            // Remove old character when window full
            if (i >= len1) {
                int oldIdx = s2[i - len1] - 'a';
                window[oldIdx]--;
                if (window[oldIdx] == need[oldIdx]) {
                    matches++;  // Now matches
                } else if (window[oldIdx] == need[oldIdx] - 1) {
                    matches--;  // Was matching, now doesn't
                }
            }

            // All 26 characters match
            if (matches == 26) {
                return true;
            }
        }

        return false;
    }
};

/*
 * Why this is O(n):
 *
 * - Each character in s2 is processed once when added, once when removed
 * - Each operation is O(1)
 * - No 26-element comparison per window
 *
 * The matches counter:
 * - Starts at count of chars with need[c] == 0 (already satisfied)
 * - Increments/decrements as chars come into/out of sync
 * - When matches == 26, all character frequencies match
 *
 * Example:
 * need = {a:1, b:1, c:0, d:0, ..., z:0}
 * Initially matches = 24 (all chars except a,b match)
 * When window has a:1, matches becomes 25
 * When window has a:1, b:1, matches becomes 26 → valid!
 */

// Alternative cleaner implementation
class SolutionCleaner {
public:
    bool checkInclusion(std::string s1, std::string s2) {
        if (s1.length() > s2.length()) return false;

        int count[26] = {};  // count[c] = need[c] - window[c]

        // Positive count means we need more of this char
        for (char c : s1) count[c - 'a']++;

        int toSatisfy = 0;  // Distinct chars with count > 0
        for (int i = 0; i < 26; ++i) {
            if (count[i] > 0) toSatisfy++;
        }

        int len1 = s1.length();
        for (int i = 0; i < static_cast<int>(s2.length()); ++i) {
            int idx = s2[i] - 'a';
            if (count[idx] == 1) toSatisfy--;   // About to be satisfied
            count[idx]--;
            if (count[idx] == 0) {}             // Already counted
            if (count[idx] == -1) toSatisfy++;  // Now over-satisfied

            if (i >= len1) {
                int old = s2[i - len1] - 'a';
                if (count[old] == -1) toSatisfy--;
                count[old]++;
                if (count[old] == 1) toSatisfy++;
            }

            if (toSatisfy == 0) return true;
        }

        return false;
    }
};
