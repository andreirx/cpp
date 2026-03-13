/*******************************************************************************
 * Coin Change - Classic Unbounded Knapsack DP
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * This is the UNBOUNDED KNAPSACK variant: each coin denomination can be used
 * unlimited times. We build up solutions for small amounts to larger amounts.
 *
 * Key question: "What's the minimum coins to make amount X?"
 * Answer: Try every coin c, take minimum of (1 + solution for X-c)
 *
 * STATE DEFINITION:
 *   dp[i] = minimum number of coins needed to make amount i
 *   dp[i] = -1 (or INT_MAX) if amount i is impossible
 *
 * =============================================================================
 * WHY THIS IS DP (Proving the Properties)
 * =============================================================================
 * OPTIMAL SUBSTRUCTURE:
 *   If optimal solution for amount X uses coin c as one coin, then the
 *   remaining (X-c) must also be solved optimally. Otherwise, we could
 *   improve by substituting a better solution for (X-c).
 *
 *   Proof by contradiction: If dp[X-c] isn't optimal, replace it with
 *   optimal solution -> contradicts that dp[X] was optimal.
 *
 * OVERLAPPING SUBPROBLEMS:
 *   To make amount 11 with coins [1,2,5]:
 *   - Using coin 1: need dp[10]
 *   - Using coin 2: need dp[9]
 *   - Using coin 5: need dp[6]
 *   Many amounts are queried multiple times in naive recursion.
 *
 * =============================================================================
 * RECURRENCE RELATION
 * =============================================================================
 *   dp[i] = min(dp[i - coin] + 1) for all coins where coin <= i
 *                                 and dp[i - coin] != INT_MAX
 *
 * BASE CASE:
 *   dp[0] = 0  (zero coins needed to make amount 0)
 *
 * INITIALIZATION:
 *   dp[1..amount] = INT_MAX (impossible until proven otherwise)
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(amount * numCoins) - for each amount, try each coin
 * Space: O(amount) - 1D DP table
 *
 * =============================================================================
 * UNDER THE HOOD: Memory Layout
 * =============================================================================
 * DP table: vector<int> dp(amount + 1)
 *   Memory: (amount + 1) * sizeof(int) bytes
 *   Layout: [dp[0], dp[1], dp[2], ..., dp[amount]] contiguous
 *
 * Unlike 0/1 Knapsack, we DON'T need 2D table (one dimension for coin index).
 * Why? Unbounded means we can reuse coins, so the "which coins used" state
 * doesn't need tracking. We just care about "what amount can we make?"
 *
 * =============================================================================
 * ITERATION ORDER MATTERS
 * =============================================================================
 * Outer loop: amounts 1 to target (increasing)
 * Inner loop: all coins
 *
 * Why this order?
 *   - dp[i] depends on dp[i-coin] for various coins
 *   - i-coin < i, so dp[i-coin] computed before dp[i]
 *   - Left-to-right iteration satisfies dependencies
 *
 * This is BOTTOM-UP DP: solve smaller subproblems first.
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <climits>

int coinChange(std::vector<int>& coins, int amount) {
    // DP table: dp[i] = minimum coins to make amount i
    // Initialize with INT_MAX to represent "impossible"
    // Memory: (amount+1) * 4 bytes for int
    std::vector<int> dp(amount + 1, INT_MAX);

    // BASE CASE: 0 coins needed to make amount 0
    // This is the foundation all other solutions build upon
    dp[0] = 0;

    std::cout << "\n=== DP BOTTOM-UP ===\n";
    std::cout << "dp[i] = minimum coins to make amount i\n";
    std::cout << "Transition: dp[i] = min(dp[i], dp[i-coin] + 1)\n\n";

    // ITERATION ORDER: amounts from 1 to target
    // Why increasing? dp[i] depends on dp[i-coin] where i-coin < i
    for (int i = 1; i <= amount; ++i) {
        std::cout << "Amount " << i << ":\n";

        // Try each coin denomination
        for (int coin : coins) {
            // Can only use this coin if:
            // 1. coin <= i (coin doesn't exceed target amount)
            // 2. dp[i-coin] != INT_MAX (i-coin is achievable)
            if (coin <= i && dp[i - coin] != INT_MAX) {
                int before = dp[i];

                // RECURRENCE: using this coin means 1 + (optimal for remainder)
                // Take minimum across all coin choices
                dp[i] = std::min(dp[i], dp[i - coin] + 1);

                if (dp[i] != before) {
                    std::cout << "  Using coin " << coin << ": dp[" << i << "] = dp[" << i - coin << "] + 1 = "
                              << dp[i - coin] << " + 1 = " << dp[i] << "\n";
                }
            }
        }

        if (dp[i] == INT_MAX) {
            std::cout << "  Cannot make amount " << i << "\n";
        } else {
            std::cout << "  -> dp[" << i << "] = " << dp[i] << "\n";
        }

        // Show DP table state (first 10 elements for brevity)
        std::cout << "  Table: [";
        for (int j = 0; j <= std::min(i, 10); ++j) {
            if (j > 0) std::cout << ", ";
            if (dp[j] == INT_MAX) std::cout << "INF";
            else std::cout << dp[j];
        }
        if (i > 10) std::cout << ", ...";
        std::cout << "]\n\n";
    }

    // Return -1 if impossible, otherwise the minimum count
    return dp[amount] == INT_MAX ? -1 : dp[amount];
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n, amount;
    fin >> n >> amount;
    std::vector<int> coins(n);
    for (int i = 0; i < n; ++i) fin >> coins[i];

    std::cout << "=== COIN CHANGE ===\n";
    std::cout << "Coins: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << coins[i];
    std::cout << "]\n";
    std::cout << "Amount: " << amount << "\n";

    int result = coinChange(coins, amount);

    std::cout << "=== RESULT ===\n";
    if (result == -1) {
        std::cout << "Cannot make amount " << amount << "\n";
    } else {
        std::cout << "Minimum coins needed: " << result << "\n";
    }

    return 0;
}
