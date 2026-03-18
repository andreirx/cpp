/*******************************************************************************
 * Word Break II - DP + Backtracking for All Decompositions
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * Given string s and dictionary, find ALL ways to segment s into valid words.
 *
 * This combines TWO techniques:
 * 1. Memoization (DP) - cache valid suffixes to avoid recomputation
 * 2. Enumeration - collect all valid segmentations
 *
 * Key observation: The set of valid sentences starting at position i is fixed.
 * Once computed, we can reuse it for any prefix that reaches position i.
 *
 * =============================================================================
 * WHY MEMOIZATION IS ESSENTIAL
 * =============================================================================
 * Consider: s = "aaaa", dict = ["a", "aa"]
 *
 * Without memo, we'd explore:
 *   Position 0: try "a" -> recurse on "aaa"
 *                try "aa" -> recurse on "aa"
 *   But "aaa" and "aa" share suffix "aa" which gets recomputed!
 *
 * With memo: Each position computed once, results cached.
 *
 * =============================================================================
 * RECURRENCE
 * =============================================================================
 * sentences(i) = for each valid word w starting at i:
 *                  w + " " + each sentence in sentences(i + len(w))
 *
 * BASE CASE: sentences(n) = {""} (empty string signals valid end)
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(n^2 * m) where m = number of valid sentences
 *        - n^2 for substring checks at each position
 *        - m sentences to build and store
 * Space: O(n * m) for memoization storing all valid suffixes
 *
 * WARNING: m can be exponential! "aaa...a" with dict=["a","aa",...] -> 2^(n-1)
 *
 * =============================================================================
 * UNDER THE HOOD: Memory Layout
 * =============================================================================
 * unordered_set<string> dict:
 *   - Hash table with string keys
 *   - Average O(1) lookup, O(k) for string of length k
 *
 * unordered_map<int, vector<string>> memo:
 *   - Maps position -> list of valid sentences from that position
 *   - Each entry: position (4 bytes) -> vector of strings (varying size)
 *
 * The memo can grow very large for strings with many valid segmentations!
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_set>
#include <unordered_map>

class Solution {
private:
    std::unordered_set<std::string> dict;
    std::unordered_map<int, std::vector<std::string>> memo;
    int recursionDepth = 0;

    // Memoized DFS: returns all valid sentences starting at position 'start'
    std::vector<std::string> dfs(const std::string& s, int start) {
        // Indent for visualization
        std::string indent(recursionDepth * 2, ' ');

        // Check memo first - avoid recomputation
        if (memo.count(start)) {
            std::cout << indent << "MEMO HIT at position " << start << "\n";
            return memo[start];
        }

        std::cout << indent << "dfs(" << start << "): processing suffix \""
                  << s.substr(start) << "\"\n";

        // BASE CASE: reached end of string
        // Return vector with empty string - signals successful segmentation
        if (start == static_cast<int>(s.size())) {
            std::cout << indent << "  -> Reached end, returning {\"\"}\n";
            return {""};
        }

        std::vector<std::string> result;

        // Try all possible word lengths starting at 'start'
        for (int end = start + 1; end <= static_cast<int>(s.size()); ++end) {
            // Extract potential word
            std::string word = s.substr(start, end - start);

            std::cout << indent << "  Trying word \"" << word << "\"... ";

            // Check if word is in dictionary
            if (dict.count(word)) {
                std::cout << "FOUND in dict!\n";

                // Recursively get all valid sentences for remaining suffix
                ++recursionDepth;
                std::vector<std::string> suffixes = dfs(s, end);
                --recursionDepth;

                // Combine current word with each valid suffix
                for (const std::string& suffix : suffixes) {
                    if (suffix.empty()) {
                        // Suffix is empty means 'word' is the last word
                        result.push_back(word);
                    } else {
                        // Concatenate word + space + suffix
                        result.push_back(word + " " + suffix);
                    }
                }

                std::cout << indent << "  After \"" << word << "\", found "
                          << suffixes.size() << " valid suffix(es)\n";
            } else {
                std::cout << "not in dict\n";
            }
        }

        // Cache result before returning
        // This is the KEY optimization - same position never recomputed
        memo[start] = result;

        std::cout << indent << "  -> Memoizing position " << start
                  << " with " << result.size() << " sentence(s)\n";

        return result;
    }

public:
    std::vector<std::string> wordBreak(const std::string& s,
                                        const std::vector<std::string>& wordDict) {
        // Build hash set for O(1) word lookup
        // unordered_set uses hash table internally
        dict = std::unordered_set<std::string>(wordDict.begin(), wordDict.end());

        // Clear memo for fresh computation
        memo.clear();
        recursionDepth = 0;

        std::cout << "\n=== MEMOIZED DFS ===\n";
        std::cout << "String: \"" << s << "\"\n";
        std::cout << "Dictionary: {";
        bool first = true;
        for (const auto& w : wordDict) {
            if (!first) std::cout << ", ";
            std::cout << "\"" << w << "\"";
            first = false;
        }
        std::cout << "}\n\n";

        return dfs(s, 0);
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Cannot open file: " << argv[1] << "\n";
        return 1;
    }

    // Read input string
    std::string s;
    std::getline(fin, s);

    // Read number of words in dictionary
    int n;
    fin >> n;
    fin.ignore(); // Skip newline

    // Read dictionary words
    std::vector<std::string> wordDict(n);
    for (int i = 0; i < n; ++i) {
        std::getline(fin, wordDict[i]);
    }

    std::cout << "=== WORD BREAK II ===\n";
    std::cout << "Input string: \"" << s << "\"\n";
    std::cout << "Dictionary size: " << n << "\n";

    Solution solution;
    std::vector<std::string> result = solution.wordBreak(s, wordDict);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Found " << result.size() << " valid segmentation(s):\n";

    for (size_t i = 0; i < result.size(); ++i) {
        std::cout << "  " << (i + 1) << ". \"" << result[i] << "\"\n";
    }

    if (result.empty()) {
        std::cout << "  (No valid segmentation exists)\n";
    }

    return 0;
}
