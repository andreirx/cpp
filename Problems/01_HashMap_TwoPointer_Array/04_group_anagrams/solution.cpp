/**
 * Group Anagrams - HashMap with Canonical Key
 * 
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Anagrams are words with the SAME characters in DIFFERENT orders.
 *   "eat", "tea", "ate" → all have {a:1, e:1, t:1}
 *
 * If we transform each word to a CANONICAL FORM, anagrams become identical.
 * Two options for canonical form:
 *
 * 1. SORTED STRING (used here)
 *    "eat" → "aet"
 *    "tea" → "aet"
 *    "ate" → "aet"
 *    All map to same key → group together
 *
 * 2. CHARACTER COUNT ARRAY
 *    "eat" → "a1e1t1" (or [1,0,0,0,1,...,1,...])
 *    More efficient for very long strings (O(n) vs O(n log n))
 *
 * ============================================================================
 * WHY SORTED STRING WORKS
 * ============================================================================
 *
 * Sorting is a CANONICALIZATION - transforms equivalent inputs to same output.
 *
 * Mathematical property:
 *   Two strings are anagrams ⟺ They have same character multiset
 *                           ⟺ Their sorted forms are identical
 *
 * The sorted string is a perfect hash key for anagram equivalence classes.
 *
 * ============================================================================
 * UNDER THE HOOD: std::unordered_map<string, vector<string>>
 * ============================================================================
 *
 * Hash table where:
 *   - Key: sorted string (canonical form)
 *   - Value: vector of all original strings with that canonical form
 *
 * For key "aet":
 *   groups["aet"] = ["eat", "tea", "ate"]
 *
 * MEMORY LAYOUT:
 *   ┌─────────────────────────────────────────────────────┐
 *   │  bucket 0: (hash collision handling...)             │
 *   │  bucket 1: "aet" → vector["eat", "tea", "ate"]     │
 *   │  bucket 2: "ant" → vector["tan", "nat"]            │
 *   │  ...                                                │
 *   └─────────────────────────────────────────────────────┘
 *
 * String hashing:
 *   std::hash<string> computes hash from string contents.
 *   Internally iterates through characters, combines with polynomial rolling hash.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Let n = number of strings, k = maximum string length
 *
 * Time: O(n × k log k)
 *   - For each string: sort takes O(k log k)
 *   - HashMap operations: O(k) for hashing string of length k
 *   - Total: n × (k log k + k) = O(n × k log k)
 *
 * Space: O(n × k)
 *   - Storing all strings in the result
 *   - HashMap keys (sorted strings) also take O(n × k) total
 *
 * ALTERNATIVE: Character count approach
 *   Time: O(n × k) - counting is O(k), no sorting
 *   Space: Same O(n × k)
 *   Better for very long strings where k log k >> k
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>  // std::sort

/**
 * Debug print: show current state of HashMap
 *
 * Displays how strings are grouped under their canonical keys.
 */
void printHashMap(const std::unordered_map<std::string, std::vector<std::string>>& groups) {
    std::cout << "  HashMap State:\n";
    for (const auto& p : groups) {
        std::cout << "    key=\"" << p.first << "\" → [";
        for (size_t i = 0; i < p.second.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << "\"" << p.second[i] << "\"";
        }
        std::cout << "]\n";
    }
}

std::vector<std::vector<std::string>> groupAnagrams(std::vector<std::string>& strs) {
    /**
     * HASHMAP: sorted_string → vector of original strings
     *
     * unordered_map is preferred over map because:
     *   - unordered_map: O(1) average for insert/lookup
     *   - map (red-black tree): O(log n) for insert/lookup
     *
     * We don't need keys in sorted order, just fast grouping.
     */
    std::unordered_map<std::string, std::vector<std::string>> groups;

    std::cout << "\n=== ALGORITHM: Sort each word as key ===\n\n";

    for (const std::string& s : strs) {
        /**
         * CANONICALIZATION: Sort the string
         *
         * Create a copy (don't modify original), then sort.
         *
         * std::sort on string:
         *   - Operates on characters directly (string is container of char)
         *   - Comparison: ASCII/byte values
         *   - Uses introsort: O(k log k) where k = string length
         *
         * After sorting, all anagrams become identical.
         */
        std::string key = s;
        std::sort(key.begin(), key.end());

        std::cout << "Word: \"" << s << "\" sorted key: \"" << key << "\"\n";

        /**
         * GROUPING: Append to corresponding bucket
         *
         * groups[key] does:
         * 1. Hash the key string
         * 2. Find or create bucket for this key
         * 3. Return reference to vector value
         *
         * .push_back(s) appends original string to that vector.
         *
         * If key doesn't exist, operator[] creates empty vector.
         * This is the "default-insert" behavior of unordered_map.
         */
        groups[key].push_back(s);

        printHashMap(groups);
        std::cout << "\n";
    }

    /**
     * EXTRACT RESULTS
     *
     * Convert HashMap values to vector of vectors.
     *
     * std::move avoids copying vector contents:
     *   - Transfers ownership of internal buffer
     *   - Original becomes valid but empty
     *   - Critical for performance with large vectors
     */
    std::vector<std::vector<std::string>> result;
    for (auto& p : groups) {
        result.push_back(std::move(p.second));
    }
    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<std::string> strs(n);
    for (int i = 0; i < n; ++i) fin >> strs[i];

    std::cout << "=== GROUP ANAGRAMS ===\n";
    std::cout << "Input: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << "\"" << strs[i] << "\"";
    std::cout << "]\n";

    auto result = groupAnagrams(strs);

    std::cout << "=== RESULT ===\n";
    std::cout << "[\n";
    for (const auto& group : result) {
        std::cout << "  [";
        for (size_t i = 0; i < group.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << "\"" << group[i] << "\"";
        }
        std::cout << "]\n";
    }
    std::cout << "]\n";

    return 0;
}
