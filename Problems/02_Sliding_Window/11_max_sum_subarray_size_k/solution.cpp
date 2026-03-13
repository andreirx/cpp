/**
 * Maximum Sum Subarray of Size K - Fixed Sliding Window
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * FIXED SIZE window: we know exactly k elements in window at all times.
 *
 * Naive approach: For each window, sum k elements → O(n×k)
 *
 * Sliding window optimization:
 *   - Compute first window sum: O(k)
 *   - For each slide: subtract outgoing + add incoming: O(1)
 *   - Total: O(k + n) = O(n)
 *
 * KEY OBSERVATION:
 *   Consecutive windows differ by exactly 2 elements.
 *   Window [i, i+k-1] and [i+1, i+k] share elements [i+1, i+k-1].
 *   Only need to update for element leaving (i) and entering (i+k).
 *
 * ============================================================================
 * SLIDING WINDOW MECHANICS
 * ============================================================================
 *
 * Window slides like a conveyor belt:
 *
 *   Step 0: [a b c] d e f    sum = a+b+c
 *   Step 1: a [b c d] e f    sum = sum - a + d
 *   Step 2: a b [c d e] f    sum = sum - b + e
 *   ...
 *
 * The window "forgets" the leftmost element and "learns" the new right element.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time: O(n)
 *   - Initial window: O(k)
 *   - Sliding: O(n-k) slides, each O(1)
 *   - Total: O(k + n - k) = O(n)
 *
 * Space: O(1)
 *   - Only track current sum and max sum
 *   - No additional data structures needed
 *
 * Compare to naive:
 *   - Naive: O(n×k) time - recomputes entire sum each window
 *   - Sliding: O(n) time - reuses previous computation
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

int maxSumSubarray(std::vector<int>& nums, int k) {
    int n = nums.size();

    // Edge case: not enough elements for even one window
    if (n < k) return 0;

    std::cout << "\n=== SLIDING WINDOW ===\n";
    std::cout << "Window size: " << k << "\n\n";

    /**
     * INITIAL WINDOW: Sum first k elements
     *
     * This is the only time we sum k elements.
     * After this, each slide is O(1).
     */
    int windowSum = 0;
    for (int i = 0; i < k; ++i) {
        windowSum += nums[i];
    }

    std::cout << "Initial window [0.." << k-1 << "]: sum = " << windowSum << "\n";

    int maxSum = windowSum;

    /**
     * SLIDING LOOP: Move window one position at a time
     *
     * At position i (new right boundary):
     *   - Outgoing element: nums[i - k] (leaving window from left)
     *   - Incoming element: nums[i] (entering window from right)
     *   - New sum = old sum - outgoing + incoming
     *
     * Why (i - k) for outgoing?
     *   Window spans k elements: [i-k+1, i]
     *   Previous window was: [i-k, i-1]
     *   Element i-k is leaving the window.
     */
    for (int i = k; i < n; ++i) {
        int outgoing = nums[i - k];  // Element sliding out (left side)
        int incoming = nums[i];       // Element sliding in (right side)

        /**
         * UPDATE SUM: O(1) operation
         *
         * Instead of summing k elements (O(k)):
         *   newSum = oldSum - outgoing + incoming
         *
         * This is the key optimization of sliding window.
         */
        windowSum = windowSum - outgoing + incoming;

        std::cout << "\nSlide: remove " << outgoing << ", add " << incoming << "\n";
        std::cout << "Window [" << i-k+1 << ".." << i << "]: ";

        // Print current window elements
        std::cout << "[";
        for (int j = i - k + 1; j <= i; ++j) {
            if (j > i - k + 1) std::cout << ", ";
            std::cout << nums[j];
        }
        std::cout << "] = " << windowSum;

        // Track maximum
        if (windowSum > maxSum) {
            maxSum = windowSum;
            std::cout << " NEW MAX!";
        }
        std::cout << "\n";
    }

    return maxSum;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int n, k;
    fin >> n >> k;
    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) fin >> nums[i];

    std::cout << "=== MAX SUM SUBARRAY OF SIZE K ===\n";
    std::cout << "Array: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << nums[i];
    std::cout << "]\n";
    std::cout << "K = " << k << "\n";

    int result = maxSumSubarray(nums, k);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Maximum sum: " << result << "\n";

    return 0;
}
