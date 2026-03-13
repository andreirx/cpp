/*******************************************************************************
 * NUMBER OF 1 BITS (Hamming Weight)
 * LeetCode 191 - Easy
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * Two approaches:
 *
 * 1. NAIVE: Check each of 32 bits -> O(32) = O(1)
 *
 * 2. BRIAN KERNIGHAN'S TRICK: n & (n-1) clears the LOWEST set bit
 *    Loop until n becomes 0, count iterations -> O(k) where k = number of 1s
 *
 * Kernighan's is faster when few bits are set (sparse).
 *
 * ==============================================================================
 * UNDER THE HOOD: Why n & (n-1) Clears Lowest Set Bit
 * ==============================================================================
 *
 * Consider n with its rightmost 1 at position p:
 *   n   = ...xxxxx1000...0   (some pattern, then 1, then zeros)
 *             ^
 *             position p (rightmost 1)
 *
 * What is n-1?
 *   n-1 = ...xxxxx0111...1   (borrow propagates through zeros)
 *             ^
 *             position p becomes 0, all bits to right become 1
 *
 * Now n & (n-1):
 *   n     = ...xxxxx1000...0
 *   n-1   = ...xxxxx0111...1
 *   n&n-1 = ...xxxxx0000...0
 *
 * Result: Position p is now 0, bits to the right are 0.
 * Bits to the left of p are unchanged (xxxxx & xxxxx = xxxxx).
 *
 * EXAMPLE:
 *   n   = 12 = 1100
 *   n-1 = 11 = 1011
 *   n&n-1    = 1000 = 8  (cleared rightmost 1 at position 2)
 *
 *   n   = 8  = 1000
 *   n-1 = 7  = 0111
 *   n&n-1    = 0000 = 0  (cleared rightmost 1 at position 3)
 *
 * Two iterations, two 1-bits in 12. Correct!
 *
 * ==============================================================================
 * BIT SHIFTING MECHANICS
 * ==============================================================================
 *
 * RIGHT SHIFT (>>):
 *   n >> k shifts bits right by k positions
 *   Equivalent to integer division by 2^k
 *   n = 1011, n >> 1 = 0101
 *
 * LEFT SHIFT (<<):
 *   n << k shifts bits left by k positions
 *   Equivalent to multiplication by 2^k
 *   n = 1011, n << 1 = 10110
 *
 * For unsigned types:
 *   Right shift fills with zeros (logical shift)
 *
 * For signed types:
 *   Right shift fills with sign bit (arithmetic shift)
 *   Use unsigned int to avoid sign extension issues
 *
 * ==============================================================================
 * ALGORITHM COMPARISON
 * ==============================================================================
 *
 * METHOD 1: Check each bit
 *   while (n) {
 *       count += (n & 1);  // Check LSB
 *       n >>= 1;           // Shift right
 *   }
 *   Iterations: exactly 32 (or until n becomes 0)
 *
 * METHOD 2: Brian Kernighan
 *   while (n) {
 *       n = n & (n - 1);   // Clear lowest 1
 *       count++;
 *   }
 *   Iterations: exactly k (number of 1 bits)
 *
 * For n = 0x80000000 (one bit set):
 *   Method 1: 32 iterations
 *   Method 2: 1 iteration
 *
 * For n = 0xFFFFFFFF (all bits set):
 *   Method 1: 32 iterations
 *   Method 2: 32 iterations
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * Method 1:
 *   Time:  O(32) = O(1) constant
 *   Space: O(1)
 *
 * Method 2 (Kernighan):
 *   Time:  O(k) where k = number of 1 bits (worst case k=32)
 *   Space: O(1)
 *
 * Both are technically O(1) for fixed-width integers.
 *
 * ==============================================================================
 * INTERVIEW PATTERNS
 * ==============================================================================
 * 1. n & (n-1) to clear lowest bit - used in many bit tricks
 * 2. Power of 2 check: n & (n-1) == 0 means exactly one bit is set
 * 3. Hamming distance: popcount(a ^ b)
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <bitset>

void printBinary(unsigned int n) {
    std::cout << std::bitset<32>(n);
}

int hammingWeight(unsigned int n) {
    int count = 0;

    // =========================================================================
    // METHOD 1: Check each bit by shifting
    // Time: O(32) = O(1), always 32 iterations for non-zero high bits
    // =========================================================================
    std::cout << "\n=== METHOD 1: Check each bit ===\n";

    unsigned int temp = n;
    while (temp) {
        // Check least significant bit
        // n & 1 extracts the rightmost bit
        if (temp & 1) count++;

        std::cout << "  Check LSB of ";
        printBinary(temp);
        std::cout << " -> " << (temp & 1) << "\n";

        // Shift right to check next bit
        // This effectively divides by 2
        temp >>= 1;
    }

    std::cout << "\nCount: " << count << "\n";

    // =========================================================================
    // METHOD 2: Brian Kernighan's Algorithm
    // Time: O(k) where k = number of 1 bits
    // Key trick: n & (n-1) clears the rightmost 1 bit
    // =========================================================================
    std::cout << "\n=== METHOD 2: n & (n-1) trick (Brian Kernighan) ===\n";
    std::cout << "Each n & (n-1) removes rightmost 1 bit\n\n";

    count = 0;
    temp = n;

    while (temp) {
        std::cout << "n     = ";
        printBinary(temp);
        std::cout << "\n";

        std::cout << "n-1   = ";
        printBinary(temp - 1);
        std::cout << "\n";

        // The magic: n & (n-1) clears lowest set bit
        // When we subtract 1, borrow propagates through trailing zeros
        // and flips the lowest 1 to 0, and all zeros below it to 1
        // ANDing with original n zeros out the lowest 1 and all bits below
        temp = temp & (temp - 1);
        count++;

        std::cout << "n&n-1 = ";
        printBinary(temp);
        std::cout << " (removed rightmost 1)\n\n";
    }

    return count;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    unsigned int n;
    fin >> n;

    std::cout << "=== NUMBER OF 1 BITS ===\n";
    std::cout << "Input: " << n << "\n";
    std::cout << "Binary: ";
    printBinary(n);
    std::cout << "\n";

    int result = hammingWeight(n);

    std::cout << "=== RESULT ===\n";
    std::cout << "Number of 1 bits: " << result << "\n";

    return 0;
}
