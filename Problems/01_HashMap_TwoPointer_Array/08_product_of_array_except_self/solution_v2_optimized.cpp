/**
 * Product of Array Except Self - Space Optimized (Follow-up)
 *
 * Approach: Use output array for left products, then multiply in-place
 * Time Complexity: O(n)
 * Space Complexity: O(1) extra (output array doesn't count)
 */

#include <vector>

class Solution {
public:
    std::vector<int> productExceptSelf(std::vector<int>& nums) {
        int n = nums.size();
        std::vector<int> answer(n);

        // First pass: build left products into answer
        answer[0] = 1;
        for (int i = 1; i < n; ++i) {
            answer[i] = answer[i - 1] * nums[i - 1];
        }
        // answer = [1, 1, 2, 6] for nums = [1, 2, 3, 4]

        // Second pass: multiply by right products on the fly
        int right = 1;  // Running right product
        for (int i = n - 1; i >= 0; --i) {
            answer[i] *= right;
            right *= nums[i];
        }
        // i=3: answer[3] = 6 * 1 = 6, right = 4
        // i=2: answer[2] = 2 * 4 = 8, right = 12
        // i=1: answer[1] = 1 * 12 = 12, right = 24
        // i=0: answer[0] = 1 * 24 = 24, right = 24

        return answer;
    }
};

/*
 * Why this works:
 *
 * After first pass: answer[i] = product of nums[0..i-1]
 * In second pass: we multiply by product of nums[i+1..n-1]
 *
 * The variable 'right' accumulates the suffix product as we go backwards.
 * When we're at index i, 'right' contains the product of nums[i+1..n-1].
 *
 * Interview Tip:
 * - First explain the O(n) space solution clearly
 * - Then show how to optimize by reusing the output array
 * - This demonstrates incremental problem-solving
 */

// Alternative: right-to-left first, then left-to-right
class SolutionRightFirst {
public:
    std::vector<int> productExceptSelf(std::vector<int>& nums) {
        int n = nums.size();
        std::vector<int> answer(n);

        // Build right products into answer
        answer[n - 1] = 1;
        for (int i = n - 2; i >= 0; --i) {
            answer[i] = answer[i + 1] * nums[i + 1];
        }

        // Multiply by left products
        int left = 1;
        for (int i = 0; i < n; ++i) {
            answer[i] *= left;
            left *= nums[i];
        }

        return answer;
    }
};
