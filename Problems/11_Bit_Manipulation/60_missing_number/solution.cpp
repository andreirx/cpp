/*******************************************************************************
 * MISSING NUMBER
 * LeetCode 268 - Easy
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * Two elegant approaches, both O(n) time and O(1) space:
 *
 * 1. XOR APPROACH:
 *    XOR all array elements with all indices 0..n
 *    Pairs cancel out (i^i = 0), missing number survives
 *
 * 2. SUM FORMULA (Gauss):
 *    Expected sum = n*(n+1)/2
 *    Missing = Expected - Actual
 *
 * ==============================================================================
 * UNDER THE HOOD: XOR Approach
 * ==============================================================================
 *
 * Given array of n numbers from range [0, n] with one missing:
 *
 * If no number was missing, we'd have:
 *   Array:   [0, 1, 2, ..., n]  (n+1 numbers)
 *   Indices: [0, 1, 2, ..., n]  (n+1 indices)
 *
 * But we have n numbers in array, indices 0 to n-1.
 * The missing number is the one that doesn't appear in array.
 *
 * XOR strategy:
 *   result = n (start with the largest possible value)
 *   for i in 0..n-1:
 *       result ^= i ^ nums[i]
 *
 * After this loop:
 *   result = n ^ 0 ^ nums[0] ^ 1 ^ nums[1] ^ ... ^ (n-1) ^ nums[n-1]
 *
 * Since nums contains all values 0..n except one:
 *   - Every present number appears once in nums[] and once as index
 *   - They XOR to 0 (self-cancellation: x ^ x = 0)
 *   - Missing number appears only as index (or only as n), survives
 *
 * Example: nums = [3, 0, 1], n = 3
 *   result = 3
 *   result ^= 0 ^ 3 = 3 ^ 0 ^ 3 = 0
 *   result ^= 1 ^ 0 = 0 ^ 1 ^ 0 = 1
 *   result ^= 2 ^ 1 = 1 ^ 2 ^ 1 = 2
 *   Missing = 2 (correct!)
 *
 * ==============================================================================
 * UNDER THE HOOD: Sum Formula Approach
 * ==============================================================================
 *
 * Gauss's formula: Sum of 0 + 1 + 2 + ... + n = n*(n+1)/2
 *
 * If all numbers were present:
 *   Sum = n*(n+1)/2
 *
 * But one is missing:
 *   Actual sum = n*(n+1)/2 - missing
 *
 * Therefore:
 *   Missing = n*(n+1)/2 - Actual sum
 *
 * POTENTIAL ISSUE: Integer overflow
 *   n*(n+1)/2 can overflow for large n
 *   For n up to ~65000, int32 is safe
 *   For larger n, use long long or compute incrementally:
 *     missing = sum of (i - nums[i]) for all i, then add n
 *
 * Incremental approach (overflow-safe):
 *   result = n
 *   for i in 0..n-1:
 *       result += i - nums[i]
 *
 * This computes: n + sum(indices) - sum(nums) = missing
 *
 * ==============================================================================
 * XOR vs SUM COMPARISON
 * ==============================================================================
 *
 * XOR Approach:
 *   + No overflow risk (XOR doesn't grow values)
 *   + Works for any integer type
 *   - Harder to understand for beginners
 *
 * Sum Approach:
 *   + Intuitive (basic arithmetic)
 *   + Easy to explain in interview
 *   - Potential overflow for large n (mitigated by incremental method)
 *
 * Both are O(n) time, O(1) space.
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * Time:  O(n) - single pass through array
 * Space: O(1) - only a few integer variables
 *
 * ==============================================================================
 * INTERVIEW VARIATIONS
 * ==============================================================================
 * 1. "Find duplicate" - same array, one number repeated
 *    Solution: XOR or sum difference points to duplicate
 *
 * 2. "Missing two numbers" - two numbers missing
 *    Solution: XOR gives a^b, find differentiating bit to separate
 *
 * 3. "First missing positive" - find smallest missing positive in unsorted
 *    Solution: In-place hash (different technique)
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>

// ==============================================================================
// APPROACH 1: XOR - All pairs cancel, missing survives
// ==============================================================================
int missingNumberXOR(std::vector<int>& nums) {
    int n = nums.size();

    // Start with n (the largest possible value that could be missing)
    // We need to XOR with all values 0..n and all array elements
    int result = n;

    std::cout << "\n=== XOR APPROACH ===\n";
    std::cout << "XOR all indices with all values\n";
    std::cout << "Duplicates cancel out (a ^ a = 0), missing number remains\n\n";

    std::cout << "Start with result = " << n << " (because array is [0..n])\n";

    for (int i = 0; i < n; ++i) {
        // XOR index and array value into result
        // After all iterations:
        //   - Each present number is XORed twice (once as index, once as value)
        //   - These cancel out: x ^ x = 0
        //   - Missing number is XORed once (only as index), survives
        result ^= i ^ nums[i];
        std::cout << "result ^= " << i << " ^ " << nums[i] << " -> result = " << result << "\n";
    }

    return result;
}

// ==============================================================================
// APPROACH 2: Gauss Sum Formula - Expected minus Actual
// ==============================================================================
int missingNumberSum(std::vector<int>& nums) {
    int n = nums.size();

    std::cout << "\n=== SUM FORMULA APPROACH ===\n";

    // Gauss's formula: 0 + 1 + 2 + ... + n = n*(n+1)/2
    std::cout << "Expected sum: n*(n+1)/2 = " << n << "*" << n+1 << "/2 = " << n*(n+1)/2 << "\n";

    int expectedSum = n * (n + 1) / 2;
    int actualSum = 0;

    // Sum all elements in array
    for (int num : nums) {
        actualSum += num;
    }

    std::cout << "Actual sum: " << actualSum << "\n";
    std::cout << "Missing = " << expectedSum << " - " << actualSum << " = " << expectedSum - actualSum << "\n";

    // Missing number = what's in expected but not in actual
    return expectedSum - actualSum;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) fin >> nums[i];

    std::cout << "=== MISSING NUMBER ===\n";
    std::cout << "Array: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << nums[i];
    std::cout << "]\n";
    std::cout << "Contains " << n << " numbers from range [0, " << n << "]\n";

    int result1 = missingNumberXOR(nums);
    int result2 = missingNumberSum(nums);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Missing (XOR): " << result1 << "\n";
    std::cout << "Missing (Sum): " << result2 << "\n";

    return 0;
}
