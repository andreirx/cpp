/*******************************************************************************
 * Word Break - DP with HashSet Dictionary Lookup
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * Can prefix s[0..i-1] be segmented into dictionary words?
 *
 * STATE DEFINITION:
 *   dp[i] = true if s[0..i-1] can be segmented using dictionary words
 *
 * KEY OBSERVATION:
 *   s[0..i-1] is segmentable if there exists some split point j where:
 *   1. s[0..j-1] is segmentable (dp[j] = true)
 *   2. s[j..i-1] is a dictionary word
 *
 * =============================================================================
 * RECURRENCE RELATION
 * =============================================================================
 *   dp[i] = OR over all j in [0, i-1] of:
 *           dp[j] AND (s.substr(j, i-j) in dictionary)
 *
 * BASE CASE:
 *   dp[0] = true  (empty string is trivially segmentable)
 *
 * =============================================================================
 * WHY HASHSET?
 * =============================================================================
 * Dictionary lookup is O(word_length) for hashing + O(1) expected for bucket.
 * Vector find would be O(dict_size * word_length) per lookup.
 *
 * unordered_set<string>:
 *   - insert: O(word_length) average
 *   - count/find: O(word_length) average for hash + O(1) expected lookup
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(n^2 * m) where n = string length, m = average word length
 *        - O(n^2) pairs (i, j)
 *        - O(m) for substr (creates new string)
 *        - O(m) for hash computation, O(1) expected lookup
 *
 * Space: O(n) for dp array + O(total_dict_chars) for HashSet
 *
 * =============================================================================
 * UNDER THE HOOD: std::unordered_set
 * =============================================================================
 * Implementation: Hash table with chaining (typically)
 * Bucket count: Grows automatically to maintain load factor < 1
 *
 * For string keys:
 *   - Hash function: std::hash<string> (implementation-defined)
 *   - Typically FNV-1a or similar, O(string_length)
 *   - Collision resolution: linked list per bucket
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_set>
#include <algorithm>

bool wordBreak(const std::string& s, std::vector<std::string>& wordDict) {
    // BUILD HASHSET from dictionary for O(1) average lookup
    // Memory: stores all dictionary words (total characters + overhead)
    std::unordered_set<std::string> dict(wordDict.begin(), wordDict.end());

    int n = s.size();

    // Find max word length for optimization
    int maxLen = 0;
    for (const std::string& word : wordDict) {
        maxLen = std::max(maxLen, static_cast<int>(word.size()));
    }

    std::cout << "\n=== WORD BREAK DP ===\n";
    std::cout << "String: \"" << s << "\" (length " << n << ")\n";
    std::cout << "Dictionary: [";
    for (size_t i = 0; i < wordDict.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << "\"" << wordDict[i] << "\"";
    }
    std::cout << "]\n";
    std::cout << "Max word length: " << maxLen << "\n\n";

    // DP ARRAY: dp[i] = true if s[0..i-1] can be segmented
    // Memory: (n+1) bytes (vector<bool> uses bit packing)
    std::vector<bool> dp(n + 1, false);

    // BASE CASE: empty string is trivially segmentable
    dp[0] = true;

    std::cout << "dp[0] = true (empty string)\n\n";

    // FILL DP TABLE
    for (int i = 1; i <= n; ++i) {
        std::cout << "i=" << i << ": checking s[0.." << i-1 << "] = \"" << s.substr(0, i) << "\"\n";

        // OPTIMIZATION: only check j where word length <= maxLen
        int jStart = std::max(0, i - maxLen);

        for (int j = jStart; j < i; ++j) {
            // Extract candidate word: s[j..i-1]
            // substr(pos, len) creates NEW string - O(len) time and space
            std::string word = s.substr(j, i - j);

            std::cout << "  j=" << j << ": dp[" << j << "]=" << (dp[j] ? "T" : "F")
                      << ", word=\"" << word << "\"";

            if (dp[j]) {
                // Check if word is in dictionary (O(1) average HashSet lookup)
                if (dict.count(word)) {
                    dp[i] = true;
                    std::cout << " -> IN DICT! dp[" << i << "] = true\n";
                    break;  // Found valid segmentation, no need to check further
                } else {
                    std::cout << " -> not in dict\n";
                }
            } else {
                std::cout << " -> skip (dp[j]=false)\n";
            }
        }

        if (!dp[i]) {
            std::cout << "  dp[" << i << "] = false (no valid split)\n";
        }
        std::cout << "\n";
    }

    return dp[n];
}

// Reconstruct one valid segmentation (if exists)
void reconstructSegmentation(const std::string& s,
                             const std::unordered_set<std::string>& dict,
                             const std::vector<bool>& dp,
                             std::vector<std::string>& result) {
    int n = s.size();
    int i = n;

    while (i > 0) {
        for (int j = 0; j < i; ++j) {
            std::string word = s.substr(j, i - j);
            if (dp[j] && dict.count(word)) {
                result.push_back(word);
                i = j;
                break;
            }
        }
    }

    // Reverse since we built backwards
    std::reverse(result.begin(), result.end());
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    std::string s;
    int n;
    fin >> s >> n;

    std::vector<std::string> wordDict(n);
    for (int i = 0; i < n; ++i) fin >> wordDict[i];

    std::cout << "=== WORD BREAK ===\n";

    bool result = wordBreak(s, wordDict);

    std::cout << "=== RESULT ===\n";
    std::cout << "Can segment: " << (result ? "true" : "false") << "\n";

    if (result) {
        // Reconstruct segmentation
        std::unordered_set<std::string> dict(wordDict.begin(), wordDict.end());
        std::vector<bool> dp(s.size() + 1, false);
        dp[0] = true;
        for (int i = 1; i <= static_cast<int>(s.size()); ++i) {
            for (int j = 0; j < i; ++j) {
                if (dp[j] && dict.count(s.substr(j, i - j))) {
                    dp[i] = true;
                    break;
                }
            }
        }

        std::vector<std::string> segmentation;
        reconstructSegmentation(s, dict, dp, segmentation);

        std::cout << "One valid segmentation: \"";
        for (size_t i = 0; i < segmentation.size(); ++i) {
            if (i > 0) std::cout << " ";
            std::cout << segmentation[i];
        }
        std::cout << "\"\n";
    }

    return 0;
}
