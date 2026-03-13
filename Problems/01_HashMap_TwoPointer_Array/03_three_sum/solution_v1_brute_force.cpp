/**
 * 3Sum - Brute Force Solution
 *
 * Approach: Check all triplets, use set for deduplication
 * Time Complexity: O(n³)
 * Space Complexity: O(n) for the set
 *
 * Note: Too slow for n=3000, but good to mention in interview
 */

#include <vector>
#include <set>
#include <algorithm>

class Solution {
public:
    std::vector<std::vector<int>> threeSum(std::vector<int>& nums) {
        int n = nums.size();
        std::set<std::vector<int>> resultSet;  // For deduplication

        for (int i = 0; i < n - 2; ++i) {
            for (int j = i + 1; j < n - 1; ++j) {
                for (int k = j + 1; k < n; ++k) {
                    if (nums[i] + nums[j] + nums[k] == 0) {
                        std::vector<int> triplet = {nums[i], nums[j], nums[k]};
                        std::sort(triplet.begin(), triplet.end());
                        resultSet.insert(triplet);
                    }
                }
            }
        }

        return std::vector<std::vector<int>>(resultSet.begin(), resultSet.end());
    }
};

/*
 * Why this is bad:
 * - O(n³) time: 3000³ = 27 billion operations
 * - Uses set for dedup: extra log(n) per insert
 * - Sorting each triplet: extra O(1) but adds up
 *
 * Interview Note:
 * Mention this approach, explain why it's O(n³), then pivot to O(n²)
 */
