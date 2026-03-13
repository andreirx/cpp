/*******************************************************************************
 * Climbing Stairs - Classic DP (Fibonacci Pattern)
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * To reach step i, you must come from either:
 *   - Step i-1 (took 1 step), OR
 *   - Step i-2 (took 2 steps)
 *
 * The number of ways to reach step i is the SUM of ways to reach i-1 and i-2.
 * This is exactly the Fibonacci recurrence with different base cases.
 *
 * STATE DEFINITION:
 *   dp[i] = number of distinct ways to reach step i from step 0
 *
 * =============================================================================
 * WHY THIS IS DP (Proving the Properties)
 * =============================================================================
 * OPTIMAL SUBSTRUCTURE:
 *   The solution for step i depends on solutions for smaller subproblems
 *   (steps i-1 and i-2). No "global" information needed.
 *
 * OVERLAPPING SUBPROBLEMS:
 *   To compute dp[5], we need dp[4] and dp[3].
 *   To compute dp[4], we need dp[3] and dp[2].
 *   dp[3] is computed multiple times in naive recursion -> memoization helps.
 *
 * =============================================================================
 * RECURRENCE RELATION
 * =============================================================================
 *   dp[i] = dp[i-1] + dp[i-2]   for i >= 3
 *
 * BASE CASES:
 *   dp[1] = 1  (one way: take single 1-step)
 *   dp[2] = 2  (two ways: 1+1 or 2)
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(n) - fill table once, left to right
 * Space: O(n) for full table, O(1) for optimized version
 *
 * =============================================================================
 * UNDER THE HOOD: Memory Layout
 * =============================================================================
 * Full DP table: vector<int> dp(n+1)
 *   Memory: (n+1) * sizeof(int) bytes = (n+1) * 4 bytes typically
 *   Layout: [dp[0], dp[1], dp[2], ..., dp[n]] contiguous in memory
 *   Cache behavior: Excellent - sequential access pattern
 *
 * Optimized: Only store prev1, prev2 (two integers = 8 bytes)
 *   We can do this because dp[i] only depends on dp[i-1] and dp[i-2]
 *   Once we compute dp[i], we never need dp[i-2] again.
 *
 * =============================================================================
 * ITERATION ORDER MATTERS
 * =============================================================================
 * We iterate i from 3 to n (left to right) because:
 *   - dp[i] depends on dp[i-1] and dp[i-2]
 *   - These must be computed BEFORE dp[i]
 *   - Left-to-right guarantees dependencies are satisfied
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>

int climbStairs(int n) {
    // Edge cases: for n=1 or n=2, answer is n itself
    if (n <= 2) return n;

    std::cout << "\n=== DP APPROACH ===\n";
    std::cout << "Recurrence: dp[i] = dp[i-1] + dp[i-2]\n";
    std::cout << "(Ways to reach step i = from i-1 + from i-2)\n\n";

    // Allocate DP table: dp[i] = ways to reach step i
    // Memory layout: contiguous array of (n+1) integers
    // Index 0 unused to match problem's 1-based step numbering
    std::vector<int> dp(n + 1);

    // BASE CASES: These are the "stopping conditions" for the recurrence
    // dp[1] = 1: Only one way to reach step 1 (single 1-step from ground)
    dp[1] = 1;
    // dp[2] = 2: Two ways to reach step 2 (1+1 or single 2-step)
    dp[2] = 2;

    std::cout << "Base cases:\n";
    std::cout << "  dp[1] = 1 (one way: take 1 step)\n";
    std::cout << "  dp[2] = 2 (two ways: 1+1 or 2)\n\n";

    std::cout << "Building table:\n";

    // Fill table LEFT TO RIGHT: i from 3 to n
    // Why this order? dp[i] needs dp[i-1] and dp[i-2] already computed
    for (int i = 3; i <= n; ++i) {
        // RECURRENCE: ways to reach i = ways to reach (i-1) + ways to reach (i-2)
        // From i-1: take 1 step   -> all dp[i-1] ways extended by "1"
        // From i-2: take 2 steps  -> all dp[i-2] ways extended by "2"
        dp[i] = dp[i-1] + dp[i-2];
        std::cout << "  dp[" << i << "] = dp[" << i-1 << "] + dp[" << i-2 << "] = "
                  << dp[i-1] << " + " << dp[i-2] << " = " << dp[i] << "\n";
    }

    std::cout << "\nDP table: [";
    for (int i = 1; i <= n; ++i) {
        if (i > 1) std::cout << ", ";
        std::cout << dp[i];
    }
    std::cout << "]\n";

    return dp[n];
}

int climbStairsOptimized(int n) {
    if (n <= 2) return n;

    std::cout << "\n=== SPACE OPTIMIZED (O(1)) ===\n";
    std::cout << "Only track last two values\n\n";

    // SPACE OPTIMIZATION: dp[i] only needs dp[i-1] and dp[i-2]
    // We don't need the full table - just a sliding window of 2 values
    // prev2 = dp[i-2], prev1 = dp[i-1]
    int prev2 = 1;  // dp[1]
    int prev1 = 2;  // dp[2]

    // Same iteration order, but constant space
    for (int i = 3; i <= n; ++i) {
        // curr = dp[i] = dp[i-1] + dp[i-2] = prev1 + prev2
        int curr = prev1 + prev2;
        std::cout << "  Step " << i << ": " << prev1 << " + " << prev2 << " = " << curr << "\n";

        // Slide the window: discard dp[i-2], keep dp[i-1] and dp[i]
        prev2 = prev1;  // old dp[i-1] becomes new dp[i-2]
        prev1 = curr;   // curr dp[i] becomes new dp[i-1]
    }

    // prev1 now holds dp[n]
    return prev1;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;

    std::cout << "=== CLIMBING STAIRS ===\n";
    std::cout << "Steps: " << n << "\n";
    std::cout << "Can take 1 or 2 steps at a time\n";

    int result = climbStairs(n);
    climbStairsOptimized(n);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Distinct ways to climb " << n << " stairs: " << result << "\n";

    return 0;
}
