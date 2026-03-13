/**
 * Two Sum - Brute Force Solution
 *
 * Approach: Try every pair of elements
 * Time Complexity: O(n^2)
 * Space Complexity: O(1)
 *
 * When to use: Small input size, or when extra space is strictly limited
 */

#include <vector>

class Solution {
public:
    std::vector<int> twoSum(std::vector<int>& nums, int target) {
        int n = nums.size();

        // Try every pair (i, j) where i < j
        for (int i = 0; i < n - 1; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (nums[i] + nums[j] == target) {
                    return {i, j};  // C++11 initializer list
                }
            }
        }

        return {};  // No solution found (shouldn't happen per constraints)
    }
};

/*
 * Walkthrough with Example:
 * nums = [2, 7, 11, 15], target = 9
 *
 * i=0, j=1: nums[0]+nums[1] = 2+7 = 9 == target ✓
 * Return [0, 1]
 *
 * Interview Notes:
 * - Always acknowledge this is O(n²) and suboptimal
 * - Mention you can do better with a hash table
 * - This approach works well when n is small (~100)
 */
