/*******************************************************************************
 * Burst Balloons - Interval DP with Reverse Thinking
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * THINK IN REVERSE: Instead of "which balloon to burst first", think
 * "which balloon to burst LAST in this interval".
 *
 * WHY REVERSE WORKS:
 * Forward thinking: After bursting balloon i, neighbors of remaining balloons
 * change. Need to track exactly which balloons remain - exponential states!
 *
 * Reverse thinking: If k is the LAST balloon in interval [i, j], then when
 * k finally bursts, ALL other balloons in [i, j] are already gone. K's
 * neighbors are simply arr[i-1] and arr[j+1] - the interval boundaries!
 *
 * STATE DEFINITION:
 *   dp[i][j] = maximum coins from bursting all balloons in interval [i, j]
 *
 * =============================================================================
 * RECURRENCE RELATION
 * =============================================================================
 * For interval [i, j], try each balloon k as the LAST to burst:
 *
 *   dp[i][j] = max over k in [i, j] of:
 *       dp[i][k-1]                    // Coins from left subproblem
 *     + arr[i-1] * arr[k] * arr[j+1]  // Coins when k bursts (neighbors = boundaries)
 *     + dp[k+1][j]                    // Coins from right subproblem
 *
 * BASE CASE:
 *   dp[i][j] = 0 when j < i (empty interval)
 *
 * =============================================================================
 * BOUNDARY PADDING
 * =============================================================================
 * Out-of-bounds neighbors treated as value 1.
 * Solution: Create padded array [1, nums[0], nums[1], ..., nums[n-1], 1]
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(n^3) - three nested loops: length, start, split point
 * Space: O(n^2) - 2D DP table for all intervals
 *
 * =============================================================================
 * UNDER THE HOOD: Iteration Order
 * =============================================================================
 * Must process intervals by INCREASING LENGTH.
 * Why? dp[i][j] depends on dp[i][k-1] and dp[k+1][j], which are shorter intervals.
 *
 * Length 1 first (single balloons), then length 2, ..., finally length n.
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <iomanip>

int maxCoins(std::vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;

    // BOUNDARY PADDING
    // Create array with 1 at both ends: [1, nums[0], nums[1], ..., nums[n-1], 1]
    // This handles out-of-bounds neighbors (treated as value 1)
    //
    // Memory: (n+2) * sizeof(int) bytes
    std::vector<int> arr(n + 2, 1);
    for (int i = 0; i < n; ++i) {
        arr[i + 1] = nums[i];
    }

    std::cout << "\n=== INTERVAL DP (REVERSE THINKING) ===\n";
    std::cout << "Original: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << nums[i];
    std::cout << "]\n";
    std::cout << "Padded:   [";
    for (int i = 0; i < n + 2; ++i) std::cout << (i > 0 ? ", " : "") << arr[i];
    std::cout << "]\n\n";

    // DP TABLE
    // dp[i][j] = max coins from bursting all balloons in interval [i, j] (inclusive)
    // Size: (n+2) x (n+2) to handle all intervals with padding
    //
    // Memory: (n+2)^2 * sizeof(int) bytes
    std::vector<std::vector<int>> dp(n + 2, std::vector<int>(n + 2, 0));

    // ITERATE BY INTERVAL LENGTH (increasing)
    // Why? Longer intervals depend on shorter ones.
    for (int len = 1; len <= n; ++len) {
        std::cout << "=== Length " << len << " intervals ===\n";

        // All intervals of this length
        for (int i = 1; i + len <= n + 1; ++i) {
            int j = i + len - 1;  // End of interval

            std::cout << "Interval [" << i << ", " << j << "] (values: ";
            for (int x = i; x <= j; ++x) std::cout << (x > i ? ", " : "") << arr[x];
            std::cout << "):\n";

            // Try each balloon k as the LAST to burst
            for (int k = i; k <= j; ++k) {
                // RECURRENCE:
                // Left subproblem: dp[i][k-1] (all balloons before k)
                // Right subproblem: dp[k+1][j] (all balloons after k)
                // Burst k last: neighbors are arr[i-1] and arr[j+1] (boundaries!)

                int leftCoins = dp[i][k-1];
                int burstCoins = arr[i-1] * arr[k] * arr[j+1];
                int rightCoins = dp[k+1][j];
                int total = leftCoins + burstCoins + rightCoins;

                std::cout << "  k=" << k << " (last=" << arr[k] << "): ";
                std::cout << "left=" << leftCoins << " + burst=" << arr[i-1]
                          << "*" << arr[k] << "*" << arr[j+1] << "=" << burstCoins
                          << " + right=" << rightCoins << " = " << total;

                if (total > dp[i][j]) {
                    dp[i][j] = total;
                    std::cout << " (NEW MAX)";
                }
                std::cout << "\n";
            }

            std::cout << "  => dp[" << i << "][" << j << "] = " << dp[i][j] << "\n\n";
        }
    }

    // RESULT: dp[1][n] = max coins for entire original array
    return dp[1][n];
}

// Reconstruct optimal burst order
void reconstructOrder(const std::vector<int>& arr,
                      const std::vector<std::vector<int>>& dp,
                      int i, int j, std::vector<int>& order) {
    if (i > j) return;

    // Find which k gave the optimal value
    for (int k = i; k <= j; ++k) {
        int coins = arr[i-1] * arr[k] * arr[j+1];
        if (dp[i][j] == dp[i][k-1] + coins + dp[k+1][j]) {
            // k was the last to burst
            // First process subproblems, then add k
            reconstructOrder(arr, dp, i, k-1, order);
            reconstructOrder(arr, dp, k+1, j, order);
            order.push_back(k);  // k bursts after all others in interval
            return;
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) fin >> nums[i];

    std::cout << "=== BURST BALLOONS ===\n";
    std::cout << "Balloons: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << nums[i];
    std::cout << "]\n";
    std::cout << "Coins from bursting i: nums[i-1] * nums[i] * nums[i+1]\n";

    // Build DP table
    std::vector<int> arr(n + 2, 1);
    for (int i = 0; i < n; ++i) arr[i + 1] = nums[i];

    int result = maxCoins(nums);

    // Rebuild DP for reconstruction
    std::vector<std::vector<int>> dp(n + 2, std::vector<int>(n + 2, 0));
    for (int len = 1; len <= n; ++len) {
        for (int i = 1; i + len <= n + 1; ++i) {
            int j = i + len - 1;
            for (int k = i; k <= j; ++k) {
                int coins = arr[i-1] * arr[k] * arr[j+1];
                dp[i][j] = std::max(dp[i][j], dp[i][k-1] + coins + dp[k+1][j]);
            }
        }
    }

    std::vector<int> order;
    reconstructOrder(arr, dp, 1, n, order);

    std::cout << "=== RESULT ===\n";
    std::cout << "Maximum coins: " << result << "\n";
    std::cout << "Optimal burst order (1-indexed in padded array): [";
    for (size_t i = 0; i < order.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << arr[order[i]] << " (pos " << order[i] << ")";
    }
    std::cout << "]\n";

    return 0;
}
