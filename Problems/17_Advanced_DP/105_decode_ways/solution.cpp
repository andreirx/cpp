/*******************************************************************************
 * Decode Ways - 1D DP for Counting Valid Decodings
 *
 * =============================================================================
 * CORE INSIGHT
 * =============================================================================
 * A string of digits can be decoded into letters:
 *   '1' -> 'A', '2' -> 'B', ..., '26' -> 'Z'
 *
 * At each position, we can either:
 *   1. Take single digit (if 1-9) -> continue from next position
 *   2. Take two digits (if 10-26) -> continue from position+2
 *
 * This is CLIMBING STAIRS with validity constraints!
 *   - Stairs: always can take 1 or 2 steps
 *   - Decode: can take 1 or 2 digits ONLY IF they form valid letters
 *
 * =============================================================================
 * STATE DEFINITION
 * =============================================================================
 * dp[i] = number of ways to decode s[0:i] (first i characters)
 *
 * This is "number of ways" DP, not "min/max" DP.
 * We SUM valid transitions instead of taking min/max.
 *
 * =============================================================================
 * RECURRENCE RELATION
 * =============================================================================
 * dp[i] = 0 initially
 *
 * If s[i-1] != '0' (valid single digit):
 *     dp[i] += dp[i-1]   // Ways to decode first i-1 chars, then this digit
 *
 * If 10 <= s[i-2:i] <= 26 (valid two-digit):
 *     dp[i] += dp[i-2]   // Ways to decode first i-2 chars, then these two
 *
 * =============================================================================
 * BASE CASES
 * =============================================================================
 * dp[0] = 1  // Empty prefix: one way to decode nothing
 * dp[1] = 1  // Single char: one way (if not '0', else handled separately)
 *
 * Why dp[0] = 1? It's the multiplicative identity:
 *   - "12" -> decode "1" then "2" = dp[0] * (decode "12" as "AB")
 *   - Without dp[0] = 1, we'd lose this path
 *
 * =============================================================================
 * ZERO HANDLING (Critical Edge Case)
 * =============================================================================
 * '0' alone is INVALID - no letter maps to 0.
 * '0' must be preceded by '1' or '2' to form "10" or "20".
 *
 * Examples:
 *   "10" -> 1 way ("J")
 *   "01" -> 0 ways (leading zero invalid)
 *   "100" -> 0 ways (second '0' can't be decoded)
 *   "101" -> 1 way ("JA")
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * Time:  O(n) - single pass through string
 * Space: O(n) with array, O(1) with rolling variables
 *
 * =============================================================================
 * UNDER THE HOOD: Why O(1) Space Works
 * =============================================================================
 * dp[i] only depends on dp[i-1] and dp[i-2].
 * We only need to keep track of the last two values.
 * This is the same optimization as Fibonacci.
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

// Full DP array version for educational purposes
int numDecodingsWithArray(const std::string& s) {
    if (s.empty() || s[0] == '0') return 0;

    int n = s.size();
    std::vector<int> dp(n + 1, 0);

    // BASE CASES
    dp[0] = 1;  // Empty string: one way
    dp[1] = 1;  // First char already checked to be non-zero

    std::cout << "\n=== DP ARRAY BUILD ===\n";
    std::cout << "dp[0] = 1 (empty string base case)\n";
    std::cout << "dp[1] = 1 (first char '" << s[0] << "' is valid)\n\n";

    for (int i = 2; i <= n; ++i) {
        std::cout << "Position i=" << i << " (processing s[0:" << i << "] = \""
                  << s.substr(0, i) << "\"):\n";

        // OPTION 1: Take single digit s[i-1]
        // Valid if digit is 1-9 (not '0')
        char singleDigit = s[i - 1];
        if (singleDigit != '0') {
            dp[i] += dp[i - 1];
            std::cout << "  Single digit '" << singleDigit << "' is valid (maps to '"
                      << (char)('A' + (singleDigit - '0') - 1) << "')\n";
            std::cout << "    dp[" << i << "] += dp[" << i-1 << "] = " << dp[i-1] << "\n";
        } else {
            std::cout << "  Single digit '0' is INVALID\n";
        }

        // OPTION 2: Take two digits s[i-2:i]
        // Valid if 10 <= value <= 26
        int twoDigit = (s[i - 2] - '0') * 10 + (s[i - 1] - '0');
        if (twoDigit >= 10 && twoDigit <= 26) {
            dp[i] += dp[i - 2];
            std::cout << "  Two digits \"" << s.substr(i-2, 2) << "\" = " << twoDigit
                      << " is valid (maps to '" << (char)('A' + twoDigit - 1) << "')\n";
            std::cout << "    dp[" << i << "] += dp[" << i-2 << "] = " << dp[i-2] << "\n";
        } else {
            std::cout << "  Two digits \"" << s.substr(i-2, 2) << "\" = " << twoDigit
                      << " is INVALID (not in 10-26)\n";
        }

        std::cout << "  -> dp[" << i << "] = " << dp[i] << "\n";

        // Show current DP array state
        std::cout << "  Array: [";
        for (int j = 0; j <= i; ++j) {
            if (j > 0) std::cout << ", ";
            std::cout << dp[j];
        }
        std::cout << "]\n\n";
    }

    return dp[n];
}

// Space-optimized O(1) version
int numDecodingsOptimized(const std::string& s) {
    if (s.empty() || s[0] == '0') return 0;

    // Only need last two values
    int prev2 = 1;  // dp[i-2], starts as dp[0]
    int prev1 = 1;  // dp[i-1], starts as dp[1]

    std::cout << "\n=== SPACE-OPTIMIZED VERSION ===\n";
    std::cout << "Initial: prev2=1, prev1=1\n";

    for (int i = 2; i <= static_cast<int>(s.size()); ++i) {
        int curr = 0;

        // Single digit check
        if (s[i - 1] != '0') {
            curr += prev1;
        }

        // Two digit check
        int twoDigit = (s[i - 2] - '0') * 10 + (s[i - 1] - '0');
        if (twoDigit >= 10 && twoDigit <= 26) {
            curr += prev2;
        }

        std::cout << "i=" << i << ": curr=" << curr
                  << " (from prev1=" << prev1 << ", prev2=" << prev2 << ")\n";

        // Slide window: prev2 <- prev1 <- curr
        prev2 = prev1;
        prev1 = curr;
    }

    return prev1;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Cannot open file: " << argv[1] << "\n";
        return 1;
    }

    std::string s;
    fin >> s;

    std::cout << "=== DECODE WAYS ===\n";
    std::cout << "Input: \"" << s << "\"\n";
    std::cout << "Length: " << s.size() << "\n";

    // Check for immediate failure cases
    if (s.empty()) {
        std::cout << "\nEmpty string -> 0 ways\n";
        return 0;
    }

    if (s[0] == '0') {
        std::cout << "\nLeading zero -> 0 ways\n";
        return 0;
    }

    // Run both versions
    int result1 = numDecodingsWithArray(s);
    int result2 = numDecodingsOptimized(s);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Number of ways to decode: " << result1 << "\n";
    std::cout << "(Optimized version: " << result2 << ")\n";

    // Print mapping reference
    std::cout << "\n=== LETTER MAPPING ===\n";
    std::cout << "1-9 -> A-I, 10-26 -> J-Z\n";

    return 0;
}
