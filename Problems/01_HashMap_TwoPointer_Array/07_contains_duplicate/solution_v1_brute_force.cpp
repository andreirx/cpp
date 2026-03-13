/**
 * Contains Duplicate - Brute Force
 *
 * Approach: Check every pair
 * Time Complexity: O(n²)
 * Space Complexity: O(1)
 */

#include <vector>

class Solution {
public:
    bool containsDuplicate(std::vector<int>& nums) {
        int n = nums.size();

        for (int i = 0; i < n - 1; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (nums[i] == nums[j]) {
                    return true;
                }
            }
        }

        return false;
    }
};

// Note: Too slow for n = 10^5 (10 billion comparisons worst case)
