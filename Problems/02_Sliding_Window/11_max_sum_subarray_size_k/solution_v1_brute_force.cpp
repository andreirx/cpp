/**
 * Max Sum Subarray of Size K - Brute Force
 *
 * Approach: Calculate sum of each window from scratch
 * Time Complexity: O(n * k)
 * Space Complexity: O(1)
 */

#include <vector>
#include <algorithm>
#include <climits>

class Solution {
public:
    int maxSumSubarray(std::vector<int>& nums, int k) {
        int n = nums.size();
        if (n < k) return 0;  // Not enough elements

        int maxSum = INT_MIN;

        // For each starting position
        for (int i = 0; i <= n - k; ++i) {
            int windowSum = 0;
            // Sum k elements starting at i
            for (int j = i; j < i + k; ++j) {
                windowSum += nums[j];
            }
            maxSum = std::max(maxSum, windowSum);
        }

        return maxSum;
    }
};

// Simple but O(n*k) - too slow for large inputs
