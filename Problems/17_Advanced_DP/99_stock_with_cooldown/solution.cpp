/*******************************************************************************
 * Best Time to Buy and Sell Stock with Cooldown - State Machine DP
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * Model this problem as a finite state machine with three states:
 *   HOLD:     Currently holding a stock
 *   SOLD:     Just sold a stock (must cooldown next day)
 *   COOLDOWN: Not holding, free to buy
 *
 * STATE TRANSITIONS:
 *   HOLD -> HOLD (do nothing, keep holding)
 *   HOLD -> SOLD (sell stock, gain +prices[i])
 *   SOLD -> COOLDOWN (mandatory, forced cooldown)
 *   COOLDOWN -> COOLDOWN (wait, do nothing)
 *   COOLDOWN -> HOLD (buy stock, pay -prices[i])
 *
 * =============================================================================
 * WHY STATE MACHINE WORKS
 * =============================================================================
 * Stock problems with constraints are graph problems:
 *   - Nodes = states (configurations)
 *   - Edges = valid transitions (actions)
 *   - Edge weights = profit change (+price, -price, 0)
 *
 * DP finds the optimal path through this state graph.
 *
 * =============================================================================
 * RECURRENCE RELATIONS
 * =============================================================================
 * hold[i] = max(hold[i-1], cooldown[i-1] - prices[i])
 *           // Either keep holding, or buy from cooldown
 *
 * sold[i] = hold[i-1] + prices[i]
 *           // Sell what we were holding
 *
 * cooldown[i] = max(cooldown[i-1], sold[i-1])
 *               // Either stay in cooldown, or transition from sold
 *
 * BASE CASES:
 *   hold[0] = -prices[0]  (bought on day 0)
 *   sold[0] = 0           (cannot sell day 0, invalid state)
 *   cooldown[0] = 0       (haven't done anything)
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(n) - single pass through prices
 * Space: O(1) - only 3 state variables (optimized from O(n) arrays)
 *
 * =============================================================================
 * UNDER THE HOOD: Update Order
 * =============================================================================
 * CRITICAL: We must save prevHold before updating hold.
 * Why? sold[i] = hold[i-1] + prices[i] needs the OLD hold value.
 *
 * If we update hold first: hold = max(hold, cooldown - prices[i])
 * Then sold would use the NEW hold value - incorrect!
 *
 * Solution: prevHold = hold; then update hold; then sold = prevHold + price
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

int maxProfit(std::vector<int>& prices) {
    int n = prices.size();
    if (n <= 1) return 0;  // Cannot make profit with 0 or 1 day

    // STATE VARIABLES (O(1) space optimization)
    //
    // Instead of dp[n][3] array, we only need current values of each state.
    // Why? Each day only depends on the previous day's states.
    //
    // Memory layout: Just 3 integers = 12 bytes

    int hold = -prices[0];  // Bought on day 0, paid prices[0]
    int sold = 0;           // Invalid on day 0, but 0 for max()
    int cooldown = 0;       // Starting state: no stock, no cooldown

    std::cout << "\n=== STATE MACHINE DP ===\n";
    std::cout << "States: HOLD (have stock), SOLD (just sold), COOLDOWN (can buy)\n";
    std::cout << "Transitions:\n";
    std::cout << "  HOLD -> SOLD: sell (+price)\n";
    std::cout << "  SOLD -> COOLDOWN: forced\n";
    std::cout << "  COOLDOWN -> HOLD: buy (-price)\n\n";

    std::cout << "Day 0: price = " << prices[0] << "\n";
    std::cout << "  hold = " << hold << " (bought at " << prices[0] << ")\n";
    std::cout << "  sold = " << sold << "\n";
    std::cout << "  cooldown = " << cooldown << "\n\n";

    for (int i = 1; i < n; ++i) {
        std::cout << "Day " << i << ": price = " << prices[i] << "\n";

        // CRITICAL: Save previous hold BEFORE updating
        // sold[i] needs hold[i-1], not the updated hold[i]
        int prevHold = hold;

        // TRANSITION: hold[i] = max(hold[i-1], cooldown[i-1] - prices[i])
        // Option 1: Keep holding (do nothing)
        // Option 2: Buy from cooldown state (pay prices[i])
        int newHold = std::max(hold, cooldown - prices[i]);

        // TRANSITION: cooldown[i] = max(cooldown[i-1], sold[i-1])
        // Option 1: Stay in cooldown
        // Option 2: Transition from sold state (mandatory cooldown after sell)
        int newCooldown = std::max(cooldown, sold);

        // TRANSITION: sold[i] = hold[i-1] + prices[i]
        // Only way to reach SOLD: sell from HOLD state
        int newSold = prevHold + prices[i];

        // Log state transitions
        if (newHold != hold) {
            std::cout << "  hold: " << hold << " -> " << newHold;
            if (newHold == cooldown - prices[i]) {
                std::cout << " (BUY from cooldown, paid " << prices[i] << ")";
            }
            std::cout << "\n";
        } else {
            std::cout << "  hold: " << hold << " (keep holding)\n";
        }

        if (newCooldown != cooldown) {
            std::cout << "  cooldown: " << cooldown << " -> " << newCooldown;
            if (newCooldown == sold) {
                std::cout << " (from SOLD state)";
            }
            std::cout << "\n";
        } else {
            std::cout << "  cooldown: " << cooldown << " (stay)\n";
        }

        std::cout << "  sold: " << newSold << " (if sell now: " << prevHold << " + " << prices[i] << ")\n";

        // Update state variables
        hold = newHold;
        cooldown = newCooldown;
        sold = newSold;

        std::cout << "\n";
    }

    // FINAL ANSWER: max(sold, cooldown)
    // We cannot end in HOLD state - that's unrealized profit
    // Either we just sold (SOLD), or we're in cooldown (COOLDOWN)
    return std::max(sold, cooldown);
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<int> prices(n);
    for (int i = 0; i < n; ++i) fin >> prices[i];

    std::cout << "=== STOCK WITH COOLDOWN ===\n";
    std::cout << "Prices: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << prices[i];
    std::cout << "]\n";
    std::cout << "Constraint: After selling, cannot buy next day\n";

    int result = maxProfit(prices);

    std::cout << "=== RESULT ===\n";
    std::cout << "Maximum profit: " << result << "\n";

    return 0;
}
