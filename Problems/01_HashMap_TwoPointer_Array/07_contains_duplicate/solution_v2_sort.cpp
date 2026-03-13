/**
 * Contains Duplicate - Sorting Solution
 *
 * Approach: Sort array, check adjacent elements
 * Time Complexity: O(n log n)
 * Space Complexity: O(1) if in-place sort allowed
 */

#include <vector>
#include <algorithm>

class Solution {
public:
    bool containsDuplicate(std::vector<int>& nums) {
        std::sort(nums.begin(), nums.end());

        for (size_t i = 1; i < nums.size(); ++i) {
            if (nums[i] == nums[i - 1]) {
                return true;
            }
        }

        return false;
    }
};

// Using STL adjacent_find (cleaner)
class SolutionSTL {
public:
    bool containsDuplicate(std::vector<int>& nums) {
        std::sort(nums.begin(), nums.end());
        return std::adjacent_find(nums.begin(), nums.end()) != nums.end();
    }
};

/*
 * Trade-off:
 * - Modifies input array
 * - O(1) extra space
 * - O(n log n) time
 *
 * Use when space is at premium and modification is OK.
 */
