/**
 * Permutation in String - Array Comparison
 *
 * Approach: Fixed window, compare frequency arrays at each step
 * Time Complexity: O(26 * n) where n = len(s2)
 * Space Complexity: O(26) = O(1)
 */

#include <string>

class Solution {
public:
    bool checkInclusion(std::string s1, std::string s2) {
        int len1 = s1.length();
        int len2 = s2.length();

        if (len1 > len2) return false;

        // Frequency arrays
        int need[26] = {};   // Characters needed from s1
        int window[26] = {}; // Current window in s2

        // Count s1 characters
        for (char c : s1) {
            need[c - 'a']++;
        }

        // Process s2 with fixed-size window
        for (int i = 0; i < len2; ++i) {
            // Add new character to window
            window[s2[i] - 'a']++;

            // Remove old character when window exceeds s1 length
            if (i >= len1) {
                window[s2[i - len1] - 'a']--;
            }

            // Check if frequencies match (only when window is full)
            if (i >= len1 - 1 && matches(need, window)) {
                return true;
            }
        }

        return false;
    }

private:
    bool matches(int* a, int* b) {
        for (int i = 0; i < 26; ++i) {
            if (a[i] != b[i]) return false;
        }
        return true;
    }
};

/*
 * Walkthrough:
 * s1 = "ab", s2 = "eidbaooo"
 * need = {a:1, b:1}
 *
 * i=0 (e): window={e:1}, size=1 < 2
 * i=1 (i): window={e:1,i:1}, size=2, check: no match
 * i=2 (d): remove s2[0]='e', window={i:1,d:1}, check: no match
 * i=3 (b): remove 'i', window={d:1,b:1}, check: no match
 * i=4 (a): remove 'd', window={b:1,a:1}, check: {a:1,b:1} == need ✓
 *
 * Return true
 */
