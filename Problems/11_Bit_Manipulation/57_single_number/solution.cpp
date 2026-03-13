/*******************************************************************************
 * SINGLE NUMBER - XOR Trick
 * LeetCode 136 - Easy
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * XOR has two magical properties that solve this problem:
 *
 *   1. SELF-CANCELLATION:  a ^ a = 0
 *      Any number XORed with itself gives zero.
 *
 *   2. IDENTITY:           a ^ 0 = a
 *      Any number XORed with zero gives itself.
 *
 * Consequence: XOR all numbers together. Duplicates cancel out (a ^ a = 0),
 * and the single number survives (single ^ 0 = single).
 *
 * ==============================================================================
 * UNDER THE HOOD: XOR Bit Mechanics
 * ==============================================================================
 *
 * XOR (exclusive or) operates bit by bit:
 *   0 ^ 0 = 0
 *   0 ^ 1 = 1
 *   1 ^ 0 = 1
 *   1 ^ 1 = 0
 *
 * Key insight: XOR is "different" detector. Output is 1 if bits are different.
 *
 * Why a ^ a = 0?
 *   Every bit position: same ^ same = 0
 *   Result: all zeros
 *
 * Why a ^ 0 = a?
 *   Every bit position: bit ^ 0 = bit (unchanged)
 *   Result: original number
 *
 * XOR PROPERTIES:
 *   Commutative:  a ^ b = b ^ a
 *   Associative:  (a ^ b) ^ c = a ^ (b ^ c)
 *   Self-inverse: a ^ a = 0
 *   Identity:     a ^ 0 = a
 *
 * These properties mean: ORDER DOESN'T MATTER.
 * [2, 1, 4, 1, 2] -> 2^1^4^1^2 = (2^2)^(1^1)^4 = 0^0^4 = 4
 *
 * ==============================================================================
 * BIT-LEVEL WALKTHROUGH
 * ==============================================================================
 *
 * Array: [4, 1, 2, 1, 2]
 *
 * Binary representations:
 *   4 = 100
 *   1 = 001
 *   2 = 010
 *
 * XOR step by step:
 *   result = 0        = 000
 *   result ^= 4       = 000 ^ 100 = 100
 *   result ^= 1       = 100 ^ 001 = 101
 *   result ^= 2       = 101 ^ 010 = 111
 *   result ^= 1       = 111 ^ 001 = 110
 *   result ^= 2       = 110 ^ 010 = 100 = 4
 *
 * The 1s and 2s canceled out, leaving 4.
 *
 * ==============================================================================
 * WHY THIS WORKS MATHEMATICALLY
 * ==============================================================================
 *
 * Given array with n numbers where (n-1)/2 pairs exist:
 *   XOR_total = a1 ^ a1 ^ a2 ^ a2 ^ ... ^ single
 *             = (a1 ^ a1) ^ (a2 ^ a2) ^ ... ^ single  (reorder by associativity)
 *             = 0 ^ 0 ^ ... ^ single                   (self-cancellation)
 *             = single                                 (identity)
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * Time:  O(n) - single pass through array
 * Space: O(1) - only one integer variable
 *
 * This is optimal:
 * - Must read every element at least once -> O(n) lower bound
 * - No additional data structure needed
 *
 * ==============================================================================
 * INTERVIEW VARIATIONS
 * ==============================================================================
 * 1. "Single Number II" - every element appears 3 times except one
 *    Solution: Count bits modulo 3
 *
 * 2. "Single Number III" - two elements appear once, rest twice
 *    Solution: XOR all, find differentiating bit, partition
 *
 * 3. "Find the Difference" - two strings differ by one char
 *    Solution: XOR all characters
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>

int singleNumber(std::vector<int>& nums) {
    int result = 0;

    std::cout << "\n=== XOR ALGORITHM ===\n";
    std::cout << "Properties: a ^ a = 0 (self-cancellation)\n";
    std::cout << "            a ^ 0 = a (identity)\n";
    std::cout << "XOR all numbers - duplicates cancel out, single remains\n\n";

    for (int num : nums) {
        std::cout << "result = " << result << " ^ " << num << " = ";

        // XOR current number into result
        // If this number appeared before, it cancels out
        // If it's new, it gets XORed in
        result ^= num;

        std::cout << result << "\n";

        // Show binary representation (8 bits for clarity)
        std::cout << "  Binary: ";
        for (int i = 7; i >= 0; --i) {
            std::cout << ((result >> i) & 1);
        }
        std::cout << "\n";
    }

    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) fin >> nums[i];

    std::cout << "=== SINGLE NUMBER ===\n";
    std::cout << "Array: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << nums[i];
    std::cout << "]\n";
    std::cout << "Every element appears twice except one\n";

    int result = singleNumber(nums);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Single number: " << result << "\n";

    return 0;
}
