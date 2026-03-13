/*******************************************************************************
 * Longest Increasing Subsequence (LIS)
 *
 * Two approaches:
 * 1. Classic DP: O(n^2) time, O(n) space - easier to understand
 * 2. Binary Search: O(n log n) time, O(n) space - optimal
 *
 * =============================================================================
 * CORE INSIGHT (DP Approach)
 * =============================================================================
 * STATE DEFINITION:
 *   dp[i] = length of the longest increasing subsequence ENDING at index i
 *
 * This "ending at" formulation is crucial. It anchors the state to a specific
 * position, making the recurrence well-defined.
 *
 * For each position i, look at ALL previous positions j where nums[j] < nums[i].
 * The LIS ending at i can extend any LIS ending at j.
 *
 * =============================================================================
 * CORE INSIGHT (Binary Search Approach)
 * =============================================================================
 * Maintain array 'tails' where:
 *   tails[k] = smallest tail element of all LIS of length k+1
 *
 * Key insight: 'tails' is always sorted. Why?
 *   If tails[k] < tails[k-1], we could build longer LIS with smaller tail,
 *   which contradicts the definition of tails[k-1].
 *
 * For each new element, binary search to find where it fits.
 *
 * =============================================================================
 * WHY THIS IS DP (Proving the Properties)
 * =============================================================================
 * OPTIMAL SUBSTRUCTURE:
 *   If LIS ending at i has length L, and last element before nums[i] is at
 *   position j, then the subsequence ending at j must be optimal (length L-1).
 *
 * OVERLAPPING SUBPROBLEMS:
 *   Computing dp[5] examines dp[0], dp[1], dp[2], dp[3], dp[4].
 *   Computing dp[6] examines dp[0], dp[1], ..., dp[5].
 *   The same subproblems are reused.
 *
 * =============================================================================
 * RECURRENCE RELATION (DP)
 * =============================================================================
 *   dp[i] = max(dp[j] + 1) for all j < i where nums[j] < nums[i]
 *   dp[i] = 1 if no valid j exists (element alone forms LIS of length 1)
 *
 * ANSWER:
 *   max(dp[0], dp[1], ..., dp[n-1])
 *
 * =============================================================================
 * COMPLEXITY
 * =============================================================================
 * DP Approach:
 *   Time:  O(n^2) - for each i, examine all j < i
 *   Space: O(n)   - 1D DP table
 *
 * Binary Search Approach:
 *   Time:  O(n log n) - for each element, binary search in tails
 *   Space: O(n)       - tails array
 *
 * =============================================================================
 * UNDER THE HOOD: Memory Layout
 * =============================================================================
 * DP table: vector<int> dp(n), initialized to 1
 *   Memory: n * sizeof(int) bytes
 *   Access pattern: For each i, access dp[0..i-1] (cache-friendly)
 *
 * Tails array: vector<int> tails (grows dynamically)
 *   Memory: up to n * sizeof(int) bytes
 *   Binary search: O(log n) comparisons via std::lower_bound
 *
 * =============================================================================
 * ITERATION ORDER (DP)
 * =============================================================================
 * Outer loop: i from 1 to n-1 (left to right)
 * Inner loop: j from 0 to i-1 (all predecessors)
 *
 * Why this order? dp[i] depends on dp[j] for j < i.
 * Left-to-right ensures all dp[j] computed before dp[i].
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

// O(n^2) DP solution - clearer for interviews
int lisDP(std::vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;

    // dp[i] = length of LIS ending at index i
    // Initialize to 1: each element alone is an LIS of length 1
    std::vector<int> dp(n, 1);

    std::cout << "\n=== DP APPROACH O(n^2) ===\n";
    std::cout << "dp[i] = length of LIS ending at index i\n\n";

    int maxLen = 1;  // Track global maximum

    // OUTER LOOP: for each position i (left to right)
    // Why this order? dp[i] needs all dp[j] for j < i
    for (int i = 1; i < n; ++i) {
        std::cout << "Index " << i << " (value=" << nums[i] << "):\n";

        // INNER LOOP: check all previous elements
        for (int j = 0; j < i; ++j) {
            // Can extend LIS ending at j with nums[i]?
            // Only if nums[j] < nums[i] (strictly increasing)
            if (nums[j] < nums[i]) {
                // RECURRENCE: dp[i] = max(dp[i], dp[j] + 1)
                // +1 because we append nums[i] to the LIS ending at j
                if (dp[j] + 1 > dp[i]) {
                    dp[i] = dp[j] + 1;
                    std::cout << "  nums[" << j << "]=" << nums[j] << " < nums[" << i << "]=" << nums[i]
                              << " -> dp[" << i << "] = dp[" << j << "]+1 = " << dp[i] << "\n";
                }
            }
        }

        // Update global maximum
        maxLen = std::max(maxLen, dp[i]);

        // Show DP array state
        std::cout << "  dp = [";
        for (int k = 0; k < n; ++k) {
            if (k > 0) std::cout << ", ";
            std::cout << dp[k];
        }
        std::cout << "]\n\n";
    }

    return maxLen;
}

// O(n log n) Binary Search solution - optimal
int lisBinarySearch(std::vector<int>& nums) {
    // tails[k] = smallest tail of any LIS with length k+1
    // INVARIANT: tails is always sorted in increasing order
    std::vector<int> tails;

    std::cout << "\n=== BINARY SEARCH APPROACH O(n log n) ===\n";
    std::cout << "tails[i] = smallest tail element of all LIS with length i+1\n\n";

    for (int num : nums) {
        std::cout << "Processing: " << num << "\n";

        // Binary search: find first element >= num
        // lower_bound returns iterator to first element NOT LESS than num
        auto it = std::lower_bound(tails.begin(), tails.end(), num);

        if (it == tails.end()) {
            // num is larger than all tails -> extend longest LIS
            tails.push_back(num);
            std::cout << "  " << num << " > all tails -> append (new longest LIS)\n";
        } else {
            // Replace: num can form same-length LIS with smaller tail
            // This keeps future options open (smaller tail = more extensible)
            std::cout << "  Replace tails[" << (it - tails.begin()) << "]=" << *it << " with " << num << "\n";
            *it = num;
        }

        // Show tails array state
        std::cout << "  tails = [";
        for (size_t i = 0; i < tails.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << tails[i];
        }
        std::cout << "] (length = " << tails.size() << ")\n\n";
    }

    // Length of tails = length of longest LIS
    // NOTE: tails itself is NOT an actual LIS from the input
    return tails.size();
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) fin >> nums[i];

    std::cout << "=== LONGEST INCREASING SUBSEQUENCE ===\n";
    std::cout << "Array: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << nums[i];
    std::cout << "]\n";

    int result1 = lisDP(nums);
    int result2 = lisBinarySearch(nums);

    std::cout << "=== RESULT ===\n";
    std::cout << "LIS length (DP): " << result1 << "\n";
    std::cout << "LIS length (Binary Search): " << result2 << "\n";

    return 0;
}
