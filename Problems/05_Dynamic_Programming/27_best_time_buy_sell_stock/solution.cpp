/*******************************************************************************
 * Best Time to Buy and Sell Stock
 * 
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * This is NOT classic DP - it's a single-pass greedy/DP hybrid. The key
 * realization: to maximize profit selling on day i, you need the minimum
 * price from days 0 to i-1. We maintain this minimum as we scan.
 *
 * STATE DEFINITION:
 *   - minPrice: minimum price seen so far (implicit dp[0..i-1])
 *   - maxProfit: best profit achievable (implicit max over all dp[i])
 *
 * =============================================================================
 * WHY THIS WORKS (Optimal Substructure)
 * =============================================================================
 * The profit at day i depends ONLY on:
 *   1. Today's price (known)
 *   2. The minimum of all previous prices (optimal subproblem)
 *
 * The minimum-so-far satisfies optimal substructure:
 *   min(prices[0..i]) = min(min(prices[0..i-1]), prices[i])
 *
 * =============================================================================
 * RECURRENCE RELATION
 * =============================================================================
 * Explicit DP formulation (not needed but helpful for understanding):
 *   dp[i] = max profit if we sell on day i
 *   dp[i] = prices[i] - min(prices[0..i-1])
 *
 * Answer = max(dp[0], dp[1], ..., dp[n-1])
 *
 * Optimized: Track min and max-profit in single pass.
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(n) - single pass through array
 * Space: O(1) - only two variables regardless of input size
 *
 * =============================================================================
 * UNDER THE HOOD: Memory Layout
 * =============================================================================
 * No DP table allocated. We reduce the problem to two scalars:
 *   - minPrice (4 bytes on typical system)
 *   - maxProfit (4 bytes on typical system)
 *
 * The implicit "DP table" dp[i] = profit if sell on day i is never stored;
 * we compute it on-the-fly and keep only the running maximum.
 *
 * This is SPACE OPTIMIZATION at its extreme: from O(n) to O(1).
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <climits>
#include <algorithm>

int maxProfit(std::vector<int>& prices) {
    // minPrice tracks minimum price seen in prices[0..i-1]
    // This is the optimal "buy day" if we were to sell today
    int minPrice = INT_MAX;

    // maxProfit tracks the best profit found so far
    // Equivalent to max(dp[0], dp[1], ..., dp[current])
    int maxProfit = 0;

    std::cout << "\n=== ALGORITHM ===\n";
    std::cout << "Track minimum price seen and max profit possible\n\n";

    // Single pass: O(n) time
    // Invariant at start of iteration i:
    //   minPrice = min(prices[0..i-1])
    //   maxProfit = max profit achievable using prices[0..i-1]
    for (int i = 0; i < static_cast<int>(prices.size()); ++i) {
        int price = prices[i];
        std::cout << "Day " << i << ": Price = $" << price << "\n";

        // Update minimum: min(prices[0..i]) = min(minPrice, prices[i])
        // This maintains our optimal subproblem solution
        if (price < minPrice) {
            minPrice = price;
            std::cout << "  -> New min price: $" << minPrice << "\n";
        }

        // Compute profit if we sell TODAY at prices[i]
        // and bought at the best previous price (minPrice)
        int profit = price - minPrice;
        std::cout << "  If sell today: $" << price << " - $" << minPrice << " = $" << profit << "\n";

        // Update global maximum
        // This is equivalent to: answer = max(answer, dp[i])
        if (profit > maxProfit) {
            maxProfit = profit;
            std::cout << "  -> NEW MAX PROFIT: $" << maxProfit << "\n";
        }
        std::cout << "\n";
    }

    return maxProfit;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n; fin >> n;
    std::vector<int> prices(n);
    for (int i = 0; i < n; ++i) fin >> prices[i];

    std::cout << "=== BUY AND SELL STOCK ===\n";
    std::cout << "Prices: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << prices[i];
    std::cout << "]\n";

    int result = maxProfit(prices);

    std::cout << "=== RESULT ===\n";
    std::cout << "Maximum profit: $" << result << "\n";
    return 0;
}
