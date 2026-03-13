/**
 * Two Sum II - Two Pointers Solution (Optimal)
 *
 * Approach: Converging pointers from both ends
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 *
 * Key Insight: Sorted array allows us to eliminate search space efficiently
 */

#include <vector>

class Solution {
public:
    std::vector<int> twoSum(std::vector<int>& numbers, int target) {
        int left = 0;
        int right = static_cast<int>(numbers.size()) - 1;

        while (left < right) {
            int sum = numbers[left] + numbers[right];

            if (sum == target) {
                // Return 1-indexed result
                return {left + 1, right + 1};
            } else if (sum < target) {
                // Sum too small, need larger numbers, move left pointer right
                ++left;
            } else {
                // Sum too large, need smaller numbers, move right pointer left
                --right;
            }
        }

        return {};  // No solution (shouldn't happen per constraints)
    }
};

/*
 * Walkthrough with Example:
 * numbers = [2, 7, 11, 15], target = 9
 *
 * left=0, right=3: sum = 2 + 15 = 17 > 9 → right--
 * left=0, right=2: sum = 2 + 11 = 13 > 9 → right--
 * left=0, right=1: sum = 2 + 7 = 9 == 9 ✓
 * Return [1, 2] (1-indexed)
 *
 * Why This Works:
 * - We never skip the answer pair
 * - If sum too small: left element is too small, move right (get bigger element)
 * - If sum too large: right element is too large, move left (get smaller element)
 * - Total iterations: at most n (each iteration eliminates one element)
 */

// Why two pointers beats hash map here:
// 1. O(1) space vs O(n) space
// 2. Cache-friendly sequential access
// 3. Problem explicitly forbids extra space
