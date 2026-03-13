/**
 * Valid Anagram - Character Frequency Counting
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Two strings are anagrams ⟺ They have identical character frequencies.
 *
 * "anagram" → {a:3, n:1, g:1, r:1, m:1}
 * "nagaram" → {a:3, n:1, g:1, r:1, m:1}
 * Same frequencies → anagram
 *
 * Implementation options:
 *
 * 1. TWO HASHMAPS: Count each string, compare maps
 *    Time: O(n), Space: O(1) - at most 26 letters
 *
 * 2. SINGLE HASHMAP (used here): Add for s, subtract for t, check zeros
 *    Time: O(n), Space: O(1)
 *    More elegant, single pass conceptually
 *
 * 3. SORTING: Sort both, compare directly
 *    Time: O(n log n), Space: O(n) for sort
 *    Simpler but slower
 *
 * ============================================================================
 * WHY SINGLE HASHMAP WORKS
 * ============================================================================
 *
 * Count + Subtract approach:
 *   - For each char in s: count[c]++
 *   - For each char in t: count[c]--
 *   - If anagram: all counts become 0
 *   - If not: some count is non-zero
 *
 * Mathematical view:
 *   count[c] = (occurrences in s) - (occurrences in t)
 *   Anagram ⟺ count[c] = 0 for all c
 *
 * EARLY EXIT OPTIMIZATION:
 *   If count[c] < 0 during subtraction:
 *     → t has more of character c than s
 *     → Not anagram, can return immediately
 *
 * ============================================================================
 * UNDER THE HOOD: std::unordered_map<char, int>
 * ============================================================================
 *
 * Character frequency map.
 *
 * WHY unordered_map and not array[26]?
 *   - Array[26]: faster, but assumes lowercase a-z only
 *   - HashMap: handles any character set (Unicode, mixed case)
 *   - Interview: clarify constraints before choosing
 *
 * Array version (for lowercase only):
 *   int count[26] = {0};
 *   count[c - 'a']++;  // c='a' maps to index 0
 *
 * This is O(1) space either way (bounded by alphabet size).
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time: O(n) where n = length of strings
 *   - First pass: count s, O(n)
 *   - Second pass: subtract t, O(n)
 *   - Each HashMap operation: O(1) average
 *
 * Space: O(1)
 *   - HashMap has at most 26 entries (for lowercase letters)
 *   - Or 52 for mixed case, or O(charset) in general
 *   - This is constant relative to input size
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

bool isAnagram(const std::string& s, const std::string& t) {
    /**
     * LENGTH CHECK
     *
     * Different lengths → can't be anagram.
     * Early exit saves time, but also ensures count logic works.
     *
     * Without this check, count subtraction could produce zero
     * even for unequal lengths if characters repeat correctly.
     * Example: s="ab", t="aabb" would need length check to fail.
     *
     * Actually, different lengths will cause non-zero counts anyway,
     * but checking upfront is clearer and faster.
     */
    if (s.length() != t.length()) {
        std::cout << "Different lengths, NOT anagram\n";
        return false;
    }

    /**
     * CHARACTER COUNT MAP
     *
     * Key: character
     * Value: (count in s) - (count in t)
     *
     * After processing both strings, should be all zeros for anagram.
     */
    std::unordered_map<char, int> count;

    std::cout << "\n=== CHARACTER COUNTING ===\n";
    std::cout << "Count chars in s, subtract for t\n\n";

    /**
     * PHASE 1: COUNT CHARACTERS IN s
     *
     * count[c]++ does:
     * 1. If c not in map: insert with default value 0
     * 2. Increment the value
     *
     * This is the "count positive" phase.
     */
    std::cout << "Counting s: \"" << s << "\"\n";
    for (char c : s) {
        count[c]++;
    }

    std::cout << "  Frequency: {";
    bool first = true;
    for (const auto& p : count) {
        if (!first) std::cout << ", ";
        std::cout << "'" << p.first << "':" << p.second;
        first = false;
    }
    std::cout << "}\n\n";

    /**
     * PHASE 2: SUBTRACT CHARACTERS IN t
     *
     * For each character in t, decrement its count.
     *
     * If count goes negative:
     *   → t has more of this character than s
     *   → Cannot be anagram
     *   → Early exit
     */
    std::cout << "Subtracting t: \"" << t << "\"\n";
    for (char c : t) {
        count[c]--;
        std::cout << "  '" << c << "' count['" << c << "'] = " << count[c] << "\n";

        /**
         * EARLY EXIT ON NEGATIVE
         *
         * If count becomes negative, t has extra character.
         * Since lengths are equal, some char in s is missing from t.
         * No need to continue.
         */
        if (count[c] < 0) {
            std::cout << "  Negative count! NOT anagram\n";
            return false;
        }
    }

    /**
     * PHASE 3: VERIFY ALL ZEROS
     *
     * If we reach here without early exit:
     *   - All t characters were "paid for" by s characters
     *   - Since lengths equal, no leftover s characters
     *   - But let's verify explicitly for clarity
     *
     * Actually, given equal lengths and no negative counts,
     * all counts MUST be zero. This check is defensive.
     */
    std::cout << "\nFinal counts: {";
    first = true;
    for (const auto& p : count) {
        if (!first) std::cout << ", ";
        std::cout << "'" << p.first << "':" << p.second;
        first = false;
    }
    std::cout << "}\n";

    for (const auto& p : count) {
        if (p.second != 0) {
            std::cout << "Non-zero count found, NOT anagram\n";
            return false;
        }
    }

    return true;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    std::string s, t;
    fin >> s >> t;

    std::cout << "=== VALID ANAGRAM ===\n";
    std::cout << "s = \"" << s << "\"\n";
    std::cout << "t = \"" << t << "\"\n";

    bool result = isAnagram(s, t);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Is anagram: " << (result ? "YES" : "NO") << "\n";

    return 0;
}
