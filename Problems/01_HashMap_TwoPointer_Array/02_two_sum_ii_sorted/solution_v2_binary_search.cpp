/**
 * Two Sum II - Binary Search Solution
 *
 * Approach: For each element, binary search for its complement
 * Time Complexity: O(n log n)
 * Space Complexity: O(1)
 *
 * Note: Less efficient than two pointers, but demonstrates binary search skill
 */

#include <vector>
#include <algorithm>

class Solution {
public:
    std::vector<int> twoSum(std::vector<int>& numbers, int target) {
        int n = numbers.size();

        for (int i = 0; i < n - 1; ++i) {
            int complement = target - numbers[i];

            // Binary search for complement in [i+1, n-1]
            int left = i + 1, right = n - 1;

            while (left <= right) {
                int mid = left + (right - left) / 2;

                if (numbers[mid] == complement) {
                    return {i + 1, mid + 1};  // 1-indexed
                } else if (numbers[mid] < complement) {
                    left = mid + 1;
                } else {
                    right = mid - 1;
                }
            }
        }

        return {};
    }
};

/*
 * Analysis:
 * - Outer loop: O(n)
 * - Binary search: O(log n)
 * - Total: O(n log n)
 *
 * Why this is suboptimal:
 * - Two pointers achieves O(n) for the same problem
 * - But this shows you know binary search
 *
 * When binary search might be preferred:
 * - If you need to find MULTIPLE pairs
 * - If array is very large and sparsely distributed
 */

// Using STL lower_bound (C++11)
class SolutionSTL {
public:
    std::vector<int> twoSum(std::vector<int>& numbers, int target) {
        for (int i = 0; i < static_cast<int>(numbers.size()) - 1; ++i) {
            int complement = target - numbers[i];

            // Search in range [i+1, end)
            auto it = std::lower_bound(
                numbers.begin() + i + 1,
                numbers.end(),
                complement
            );

            // Check if found exact match
            if (it != numbers.end() && *it == complement) {
                int j = std::distance(numbers.begin(), it);
                return {i + 1, j + 1};  // 1-indexed
            }
        }

        return {};
    }
};
