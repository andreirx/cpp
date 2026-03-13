/*******************************************************************************
 * House Robber - Linear DP with Skip Constraint
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * At each house, you have two choices:
 *   1. SKIP this house: keep the maximum from dp[i-1]
 *   2. ROB this house: get nums[i] + dp[i-2] (can't use adjacent dp[i-1])
 *
 * The constraint "can't rob adjacent houses" creates a dependency structure
 * where dp[i] depends on both dp[i-1] (skip) and dp[i-2] (rob).
 *
 * STATE DEFINITION:
 *   dp[i] = maximum money obtainable from houses 0 to i
 *
 * =============================================================================
 * WHY THIS IS DP (Proving the Properties)
 * =============================================================================
 * OPTIMAL SUBSTRUCTURE:
 *   If optimal solution for houses 0..i includes house i, then the solution
 *   for houses 0..i-2 must also be optimal. (Can't include i-1 due to constraint.)
 *
 *   If optimal solution for houses 0..i excludes house i, then the solution
 *   for houses 0..i-1 must be optimal.
 *
 * OVERLAPPING SUBPROBLEMS:
 *   Naive recursion: rob(n) = max(rob(n-1), nums[n] + rob(n-2))
 *   rob(5) needs rob(4) and rob(3)
 *   rob(4) needs rob(3) and rob(2)
 *   rob(3) computed multiple times.
 *
 * =============================================================================
 * RECURRENCE RELATION
 * =============================================================================
 *   dp[i] = max(dp[i-1], dp[i-2] + nums[i])
 *           |           |
 *           |           +-- rob house i: get nums[i] + best from 0..i-2
 *           +-------------- skip house i: keep best from 0..i-1
 *
 * BASE CASES:
 *   dp[0] = nums[0]              (only one house, rob it)
 *   dp[1] = max(nums[0], nums[1]) (two houses, pick richer one)
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(n) - single pass
 * Space: O(n) for full DP, O(1) for optimized
 *
 * =============================================================================
 * UNDER THE HOOD: Memory Layout
 * =============================================================================
 * Full DP: vector<int> dp(n)
 *   Memory: n * sizeof(int) bytes
 *   Access: Sequential (cache-friendly)
 *
 * Optimized: Two variables prev1, prev2
 *   Memory: 8 bytes (two integers)
 *   Works because dp[i] only needs dp[i-1] and dp[i-2]
 *   Same pattern as Fibonacci/Climbing Stairs
 *
 * =============================================================================
 * ITERATION ORDER
 * =============================================================================
 * Left to right: i from 2 to n-1
 *
 * Why? dp[i] depends on dp[i-1] and dp[i-2], both with smaller indices.
 * Processing left-to-right ensures dependencies are satisfied.
 *
 * =============================================================================
 * SPACE OPTIMIZATION DETAILS
 * =============================================================================
 * Variables: prev2 = dp[i-2], prev1 = dp[i-1]
 *
 * At each step:
 *   curr = max(prev1, prev2 + nums[i])  // compute dp[i]
 *   prev2 = prev1                        // slide window
 *   prev1 = curr
 *
 * After loop: prev1 = dp[n-1] = answer
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

int rob(std::vector<int>& nums) {
    int n = nums.size();

    // Edge cases
    if (n == 0) return 0;
    if (n == 1) return nums[0];

    std::cout << "\n=== DP APPROACH ===\n";
    std::cout << "Can't rob adjacent houses\n";
    std::cout << "dp[i] = max(skip this house, rob this house)\n";
    std::cout << "     = max(dp[i-1], dp[i-2] + nums[i])\n\n";

    // DP table: dp[i] = max money from houses 0..i
    std::vector<int> dp(n);

    // BASE CASES
    // dp[0]: Only house 0 available, must rob it (if we want max)
    dp[0] = nums[0];

    // dp[1]: Houses 0 and 1 available, they're adjacent so pick one
    dp[1] = std::max(nums[0], nums[1]);

    std::cout << "Base cases:\n";
    std::cout << "  dp[0] = " << dp[0] << " (rob house 0)\n";
    std::cout << "  dp[1] = max(" << nums[0] << ", " << nums[1] << ") = " << dp[1] << "\n\n";

    std::cout << "Building table:\n";

    // Fill table left to right
    for (int i = 2; i < n; ++i) {
        // Option 1: Skip house i, take best of houses 0..i-1
        int skip = dp[i-1];

        // Option 2: Rob house i, add to best of houses 0..i-2
        // (Can't use dp[i-1] because house i-1 is adjacent)
        int robThis = dp[i-2] + nums[i];

        // RECURRENCE: take better option
        dp[i] = std::max(skip, robThis);

        std::cout << "House " << i << " ($" << nums[i] << "): ";
        std::cout << "skip=" << skip << ", rob=" << robThis << " -> dp[" << i << "]=" << dp[i] << "\n";
    }

    std::cout << "\nDP table: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << dp[i];
    std::cout << "]\n";

    // Answer: maximum money from houses 0 to n-1
    return dp[n-1];
}

// Space optimized O(1)
int robOptimized(std::vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;
    if (n == 1) return nums[0];

    std::cout << "\n=== SPACE OPTIMIZED O(1) ===\n";

    // SPACE OPTIMIZATION: only need last two values
    // prev2 = dp[i-2], prev1 = dp[i-1]
    int prev2 = nums[0];                    // dp[0]
    int prev1 = std::max(nums[0], nums[1]); // dp[1]

    for (int i = 2; i < n; ++i) {
        // curr = dp[i] = max(dp[i-1], dp[i-2] + nums[i])
        //              = max(prev1, prev2 + nums[i])
        int curr = std::max(prev1, prev2 + nums[i]);

        std::cout << "House " << i << ": max(" << prev1 << ", " << prev2 << "+" << nums[i] << ") = " << curr << "\n";

        // Slide the window: discard dp[i-2], keep dp[i-1] and dp[i]
        prev2 = prev1;  // old dp[i-1] becomes new dp[i-2]
        prev1 = curr;   // curr dp[i] becomes new dp[i-1]
    }

    // prev1 now holds dp[n-1]
    return prev1;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) fin >> nums[i];

    std::cout << "=== HOUSE ROBBER ===\n";
    std::cout << "Houses: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << "$" << nums[i];
    std::cout << "]\n";

    int result = rob(nums);
    robOptimized(nums);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Maximum money: $" << result << "\n";

    return 0;
}
