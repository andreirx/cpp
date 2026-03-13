/**
 * Max Sum Subarray of Size K - Sliding Window (Optimal)
 *
 * Approach: Maintain running sum, add new element, remove old
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */

#include <vector>
#include <algorithm>

class Solution {
public:
    int maxSumSubarray(std::vector<int>& nums, int k) {
        int n = nums.size();
        if (n < k) return 0;

        // Calculate sum of first window
        int windowSum = 0;
        for (int i = 0; i < k; ++i) {
            windowSum += nums[i];
        }
        int maxSum = windowSum;

        // Slide the window
        for (int i = k; i < n; ++i) {
            // Add new element (entering window from right)
            windowSum += nums[i];
            // Remove old element (leaving window from left)
            windowSum -= nums[i - k];
            // Update maximum
            maxSum = std::max(maxSum, windowSum);
        }

        return maxSum;
    }
};

/*
 * Walkthrough:
 * nums = [2, 1, 5, 1, 3, 2], k = 3
 *
 * Initial window [2, 1, 5]: sum = 8, max = 8
 *
 * i=3: add nums[3]=1, remove nums[0]=2
 *      [1, 5, 1]: sum = 8-2+1 = 7, max = 8
 *
 * i=4: add nums[4]=3, remove nums[1]=1
 *      [5, 1, 3]: sum = 7-1+3 = 9, max = 9
 *
 * i=5: add nums[5]=2, remove nums[2]=5
 *      [1, 3, 2]: sum = 9-5+2 = 6, max = 9
 *
 * Return 9
 */

// Alternative: Return the subarray itself
class SolutionWithSubarray {
public:
    std::pair<int, std::vector<int>> maxSumSubarray(std::vector<int>& nums, int k) {
        int n = nums.size();
        if (n < k) return {0, {}};

        int windowSum = 0;
        for (int i = 0; i < k; ++i) {
            windowSum += nums[i];
        }
        int maxSum = windowSum;
        int maxStart = 0;

        for (int i = k; i < n; ++i) {
            windowSum += nums[i] - nums[i - k];
            if (windowSum > maxSum) {
                maxSum = windowSum;
                maxStart = i - k + 1;
            }
        }

        return {maxSum, std::vector<int>(nums.begin() + maxStart, nums.begin() + maxStart + k)};
    }
};
