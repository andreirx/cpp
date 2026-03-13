/**
 * Group Anagrams - Character Count Key
 *
 * Approach: Use character frequency as hash key (faster for long strings)
 * Time Complexity: O(n * k) where k = max string length
 * Space Complexity: O(n * k)
 *
 * Better than sorted when k is large (log k factor eliminated)
 */

#include <vector>
#include <string>
#include <unordered_map>

class Solution {
public:
    std::vector<std::vector<std::string>> groupAnagrams(std::vector<std::string>& strs) {
        std::unordered_map<std::string, std::vector<std::string>> anagramGroups;

        for (const std::string& str : strs) {
            std::string key = countKey(str);
            anagramGroups[key].push_back(str);
        }

        std::vector<std::vector<std::string>> result;
        result.reserve(anagramGroups.size());

        for (auto& pair : anagramGroups) {
            result.push_back(std::move(pair.second));
        }

        return result;
    }

private:
    // Create a key based on character counts
    // Format: "a2b0c1..." or "#2#0#1#..." (delimiter-separated)
    std::string countKey(const std::string& str) {
        std::vector<int> count(26, 0);

        for (char c : str) {
            count[c - 'a']++;
        }

        // Convert count array to string key
        // Using delimiter to avoid ambiguity (e.g., "1" vs "10")
        std::string key;
        for (int i = 0; i < 26; ++i) {
            key += '#';
            key += std::to_string(count[i]);
        }

        return key;
    }
};

/*
 * Why use delimiter '#'?
 *
 * Without delimiter:
 *   "ab" (a:1, b:1) → "11000..."
 *   "aaaaaaaaaaab" (a:11, b:1) → "111000..." - COLLISION!
 *
 * With delimiter:
 *   "ab" → "#1#1#0..."
 *   "aaaaaaaaaaab" → "#11#1#0..." - different!
 *
 * Alternative: use fixed-width numbers (but limits max count)
 */

// Alternative using array directly (needs custom hasher)
class SolutionArrayKey {
public:
    std::vector<std::vector<std::string>> groupAnagrams(std::vector<std::string>& strs) {
        // Custom hasher for array<int, 26>
        auto hasher = [](const std::array<int, 26>& arr) {
            size_t hash = 0;
            for (int count : arr) {
                // Combine hashes (simple but effective)
                hash ^= std::hash<int>{}(count) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
            }
            return hash;
        };

        std::unordered_map<
            std::array<int, 26>,
            std::vector<std::string>,
            decltype(hasher)
        > groups(0, hasher);

        for (const std::string& str : strs) {
            std::array<int, 26> count = {};
            for (char c : str) {
                count[c - 'a']++;
            }
            groups[count].push_back(str);
        }

        std::vector<std::vector<std::string>> result;
        for (auto& pair : groups) {
            result.push_back(std::move(pair.second));
        }
        return result;
    }
};
