/*******************************************************************************
 * Best Time to Buy and Sell Stock IV - K Transactions
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * State = (transactions_completed, currently_holding_stock)
 *
 * For each transaction level j:
 *   buy[j]  = max profit with j-1 complete transactions, currently holding
 *   sell[j] = max profit with j complete transactions, not holding
 *
 * A "transaction" is defined as a complete buy-sell pair.
 * Buying starts a new transaction; selling completes it.
 *
 * =============================================================================
 * STATE TRANSITIONS
 * =============================================================================
 * buy[j] = max(buy[j], sell[j-1] - price)
 *          // Keep holding OR buy using profit from j-1 transactions
 *
 * sell[j] = max(sell[j], buy[j] + price)
 *           // Keep not-holding OR sell to complete transaction j
 *
 * =============================================================================
 * CRITICAL OPTIMIZATION: k >= n/2
 * =============================================================================
 * Maximum possible transactions = floor(n/2) because each transaction needs
 * at least 2 days (buy day + sell day).
 *
 * If k >= n/2, we effectively have unlimited transactions.
 * Reduce to greedy: take all positive price differences.
 *
 * Without this optimization: k = 10^9 causes Memory Limit Exceeded.
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(n * k) normal case, O(n) if k >= n/2
 * Space: O(k) for buy/sell arrays
 *
 * =============================================================================
 * UNDER THE HOOD: Why INT_MIN for buy[]?
 * =============================================================================
 * Before seeing any prices, being in "holding" state is impossible.
 * INT_MIN ensures we don't use this invalid state (max will reject it).
 *
 * CAUTION: INT_MIN - price = integer underflow!
 * Solution: The condition `sell[j-1] - price` is always valid because
 * sell[] starts at 0, not INT_MIN.
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <climits>

int maxProfit(int k, std::vector<int>& prices) {
    int n = prices.size();

    // Edge case: no prices or no transactions allowed
    if (n == 0 || k == 0) return 0;

    // ==========================================================================
    // OPTIMIZATION: k >= n/2 means unlimited transactions
    // ==========================================================================
    // Maximum transactions = n/2 (each needs buy+sell = 2 days minimum)
    // If k >= n/2, we can do as many as needed -> greedy approach
    //
    // Why this matters: k could be 10^9, causing O(k) space to overflow

    if (k >= n / 2) {
        std::cout << "\n=== GREEDY PATH (k >= n/2) ===\n";
        std::cout << "k = " << k << " >= n/2 = " << n/2 << "\n";
        std::cout << "Unlimited transactions: take all positive differences\n\n";

        int profit = 0;
        for (int i = 1; i < n; ++i) {
            if (prices[i] > prices[i-1]) {
                int gain = prices[i] - prices[i-1];
                std::cout << "Day " << i << ": prices[" << i << "] - prices[" << i-1 << "] = "
                          << prices[i] << " - " << prices[i-1] << " = +" << gain << "\n";
                profit += gain;
            }
        }
        return profit;
    }

    // ==========================================================================
    // MAIN DP: O(n * k) approach
    // ==========================================================================

    std::cout << "\n=== K-TRANSACTION DP ===\n";
    std::cout << "buy[j]  = max profit with j-1 complete transactions, holding\n";
    std::cout << "sell[j] = max profit with j complete transactions, not holding\n\n";

    // STATE ARRAYS
    // buy[j]: max profit after j-1 complete transactions, currently holding
    // sell[j]: max profit after j complete transactions, not holding
    //
    // Memory: (k+1) * sizeof(int) * 2 = 8*(k+1) bytes

    std::vector<int> buy(k + 1, INT_MIN);  // Impossible to hold before any day
    std::vector<int> sell(k + 1, 0);        // Zero profit with zero transactions

    for (int i = 0; i < n; ++i) {
        int price = prices[i];
        std::cout << "Day " << i << ": price = " << price << "\n";

        for (int j = 1; j <= k; ++j) {
            int prevBuy = buy[j];
            int prevSell = sell[j];

            // TRANSITION: buy[j]
            // Option 1: Keep holding from before
            // Option 2: Buy today using sell[j-1] profit (starts transaction j)
            int newBuy = std::max(buy[j], sell[j-1] - price);

            // TRANSITION: sell[j]
            // Option 1: Keep not-holding from before
            // Option 2: Sell today (completes transaction j)
            int newSell = std::max(sell[j], buy[j] + price);

            if (newBuy != prevBuy || newSell != prevSell) {
                std::cout << "  Trans " << j << ": ";
                if (newBuy != prevBuy) {
                    std::cout << "buy[" << j << "] = " << newBuy;
                    if (newBuy == sell[j-1] - price) {
                        std::cout << " (bought, paid " << price << ")";
                    }
                }
                if (newSell != prevSell) {
                    if (newBuy != prevBuy) std::cout << ", ";
                    std::cout << "sell[" << j << "] = " << newSell;
                    if (newSell == buy[j] + price) {
                        std::cout << " (sold at " << price << ")";
                    }
                }
                std::cout << "\n";
            }

            buy[j] = newBuy;
            sell[j] = newSell;
        }

        // Print current state
        std::cout << "  State: buy=[";
        for (int j = 0; j <= k; ++j) {
            if (j > 0) std::cout << ", ";
            if (buy[j] == INT_MIN) std::cout << "X";
            else std::cout << buy[j];
        }
        std::cout << "], sell=[";
        for (int j = 0; j <= k; ++j) {
            if (j > 0) std::cout << ", ";
            std::cout << sell[j];
        }
        std::cout << "]\n\n";
    }

    // RESULT: max profit with exactly k transactions, not holding
    return sell[k];
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n, k;
    fin >> n >> k;
    std::vector<int> prices(n);
    for (int i = 0; i < n; ++i) fin >> prices[i];

    std::cout << "=== STOCK K TRANSACTIONS ===\n";
    std::cout << "Prices: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << prices[i];
    std::cout << "]\n";
    std::cout << "Max transactions: k = " << k << "\n";

    int result = maxProfit(k, prices);

    std::cout << "=== RESULT ===\n";
    std::cout << "Maximum profit: " << result << "\n";

    return 0;
}
