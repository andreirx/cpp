/**
 * 3Sum - Two Pointers Solution (Optimal)
 *
 * Approach: Sort array, fix first element, use two pointers for remaining two
 * Time Complexity: O(n²)
 * Space Complexity: O(1) excluding output (O(n) for sorting in some implementations)
 *
 * Key: Reduce 3Sum to repeated 2Sum on sorted array
 */

#include <vector>
#include <algorithm>

class Solution {
public:
    std::vector<std::vector<int>> threeSum(std::vector<int>& nums) {
        std::vector<std::vector<int>> result;
        int n = nums.size();

        if (n < 3) return result;

        // Sort for two-pointer technique and duplicate handling
        std::sort(nums.begin(), nums.end());

        for (int i = 0; i < n - 2; ++i) {
            // Skip duplicate values for i
            // Check i > 0 to avoid out-of-bounds
            if (i > 0 && nums[i] == nums[i - 1]) {
                continue;
            }

            // Early termination: if smallest element > 0, no solution possible
            if (nums[i] > 0) {
                break;
            }

            // Two pointers for remaining elements
            int left = i + 1;
            int right = n - 1;
            int target = -nums[i];

            while (left < right) {
                int sum = nums[left] + nums[right];

                if (sum == target) {
                    // Found a triplet
                    result.push_back({nums[i], nums[left], nums[right]});

                    // Skip duplicates for left pointer
                    while (left < right && nums[left] == nums[left + 1]) {
                        ++left;
                    }
                    // Skip duplicates for right pointer
                    while (left < right && nums[right] == nums[right - 1]) {
                        --right;
                    }

                    // Move both pointers
                    ++left;
                    --right;
                } else if (sum < target) {
                    ++left;
                } else {
                    --right;
                }
            }
        }

        return result;
    }
};

/*
 * Walkthrough with Example:
 * nums = [-1, 0, 1, 2, -1, -4]
 * After sort: [-4, -1, -1, 0, 1, 2]
 *
 * i=0, nums[i]=-4, target=4
 *   left=1(-1), right=5(2): sum=1 < 4 → left++
 *   left=2(-1), right=5(2): sum=1 < 4 → left++
 *   left=3(0), right=5(2): sum=2 < 4 → left++
 *   left=4(1), right=5(2): sum=3 < 4 → left++
 *   left=5, right=5: exit
 *
 * i=1, nums[i]=-1, target=1
 *   left=2(-1), right=5(2): sum=1 == 1 ✓ → [-1,-1,2]
 *   Skip dups, left=3, right=4
 *   left=3(0), right=4(1): sum=1 == 1 ✓ → [-1,0,1]
 *   Skip dups, left=4, right=3: exit
 *
 * i=2: nums[2]==nums[1], skip
 *
 * i=3, nums[i]=0 > 0: break
 *
 * Result: [[-1,-1,2], [-1,0,1]]
 */

/*
 * Interview Discussion Points:
 *
 * 1. Why sort?
 *    - Enables two-pointer (converging pointers need monotonic property)
 *    - Enables O(1) duplicate detection via adjacent comparison
 *
 * 2. Why check nums[i] > 0?
 *    - Smallest element positive means all elements positive
 *    - Sum of three positives cannot be zero
 *
 * 3. Duplicate handling order matters:
 *    - For i: skip if same as PREVIOUS (already processed)
 *    - For left/right: skip if same as NEXT (about to process)
 */
