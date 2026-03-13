/**
 * Product of Array Except Self - Two Arrays Solution
 *
 * Approach: Build prefix and suffix product arrays
 * Time Complexity: O(n)
 * Space Complexity: O(n) extra (two auxiliary arrays)
 */

#include <vector>

class Solution {
public:
    std::vector<int> productExceptSelf(std::vector<int>& nums) {
        int n = nums.size();

        // left[i] = product of all elements to the left of i
        std::vector<int> left(n);
        left[0] = 1;  // Nothing to the left of index 0
        for (int i = 1; i < n; ++i) {
            left[i] = left[i - 1] * nums[i - 1];
        }

        // right[i] = product of all elements to the right of i
        std::vector<int> right(n);
        right[n - 1] = 1;  // Nothing to the right of last index
        for (int i = n - 2; i >= 0; --i) {
            right[i] = right[i + 1] * nums[i + 1];
        }

        // answer[i] = left[i] * right[i]
        std::vector<int> answer(n);
        for (int i = 0; i < n; ++i) {
            answer[i] = left[i] * right[i];
        }

        return answer;
    }
};

/*
 * Walkthrough:
 * nums = [1, 2, 3, 4]
 *
 * left array (product of elements to the left):
 *   left[0] = 1 (nothing to left)
 *   left[1] = 1 (nums[0] = 1)
 *   left[2] = 1 * 2 = 2
 *   left[3] = 1 * 2 * 3 = 6
 *   left = [1, 1, 2, 6]
 *
 * right array (product of elements to the right):
 *   right[3] = 1 (nothing to right)
 *   right[2] = 4
 *   right[1] = 4 * 3 = 12
 *   right[0] = 4 * 3 * 2 = 24
 *   right = [24, 12, 4, 1]
 *
 * answer = [1*24, 1*12, 2*4, 6*1] = [24, 12, 8, 6]
 */
