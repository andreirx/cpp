/**
 * Group Anagrams - Sorted String Key
 *
 * Approach: Sort each string to create canonical form, use as hash key
 * Time Complexity: O(n * k log k) where k = max string length
 * Space Complexity: O(n * k)
 */

#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

class Solution {
public:
    std::vector<std::vector<std::string>> groupAnagrams(std::vector<std::string>& strs) {
        std::unordered_map<std::string, std::vector<std::string>> anagramGroups;

        for (const std::string& str : strs) {
            // Create canonical form by sorting
            std::string key = str;
            std::sort(key.begin(), key.end());

            // Group strings with same canonical form
            anagramGroups[key].push_back(str);
        }

        // Convert map values to result vector
        std::vector<std::vector<std::string>> result;
        result.reserve(anagramGroups.size());

        for (auto& pair : anagramGroups) {
            result.push_back(std::move(pair.second));
        }

        return result;
    }
};

/*
 * Walkthrough:
 * strs = ["eat", "tea", "tan", "ate", "nat", "bat"]
 *
 * "eat" → sorted "aet" → map["aet"] = ["eat"]
 * "tea" → sorted "aet" → map["aet"] = ["eat", "tea"]
 * "tan" → sorted "ant" → map["ant"] = ["tan"]
 * "ate" → sorted "aet" → map["aet"] = ["eat", "tea", "ate"]
 * "nat" → sorted "ant" → map["ant"] = ["tan", "nat"]
 * "bat" → sorted "abt" → map["abt"] = ["bat"]
 *
 * Result: [["eat","tea","ate"], ["tan","nat"], ["bat"]]
 */
