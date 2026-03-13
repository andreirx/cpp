/**
 * Top K Frequent Elements - Sorting Solution
 *
 * Approach: Count frequencies, sort by frequency, take top k
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 *
 * Note: Does NOT meet the follow-up requirement of better than O(n log n)
 */

#include <vector>
#include <unordered_map>
#include <algorithm>

class Solution {
public:
    std::vector<int> topKFrequent(std::vector<int>& nums, int k) {
        // Step 1: Count frequencies
        std::unordered_map<int, int> freq;
        for (int num : nums) {
            freq[num]++;
        }

        // Step 2: Convert to vector of pairs for sorting
        std::vector<std::pair<int, int>> freqVec(freq.begin(), freq.end());

        // Step 3: Sort by frequency (descending)
        std::sort(freqVec.begin(), freqVec.end(),
            [](const std::pair<int,int>& a, const std::pair<int,int>& b) {
                return a.second > b.second;  // Higher frequency first
            }
        );

        // Step 4: Take top k
        std::vector<int> result;
        result.reserve(k);
        for (int i = 0; i < k; ++i) {
            result.push_back(freqVec[i].first);
        }

        return result;
    }
};

/*
 * Analysis:
 * - Counting: O(n)
 * - Sorting: O(u log u) where u = unique elements
 * - Worst case u = n, so O(n log n)
 *
 * Good baseline solution but suboptimal for the follow-up.
 */
