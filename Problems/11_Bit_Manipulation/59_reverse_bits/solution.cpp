/*******************************************************************************
 * REVERSE BITS
 * LeetCode 190 - Easy
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * Two approaches:
 *
 * 1. BIT-BY-BIT: Extract LSB from n, shift into MSB of result
 *    32 iterations, O(32) = O(1)
 *
 * 2. DIVIDE AND CONQUER: Swap halves recursively
 *    Swap 16-bit halves, then 8-bit, then 4-bit, then 2-bit, then 1-bit
 *    O(log 32) = O(5) = O(1), constant 5 operations
 *
 * ==============================================================================
 * UNDER THE HOOD: Bit-by-Bit Reversal
 * ==============================================================================
 *
 * To reverse bits, we need to move bit at position i to position (31-i).
 *
 * Strategy:
 *   1. Extract LSB of n:       bit = n & 1
 *   2. Shift result left:      result <<= 1
 *   3. Add bit to result:      result |= bit
 *   4. Shift n right:          n >>= 1
 *   5. Repeat 32 times
 *
 * Why this works:
 *   - First bit extracted (originally at position 0) ends up at position 31
 *   - Last bit extracted (originally at position 31) ends up at position 0
 *   - Each left shift of result makes room for next bit
 *
 * Example: n = 0b1101 (4 bits for simplicity)
 *   iter 1: bit=1, result=0001, n=0110
 *   iter 2: bit=0, result=0010, n=0011
 *   iter 3: bit=1, result=0101, n=0001
 *   iter 4: bit=1, result=1011, n=0000
 *   Result: 1011 (reversed!)
 *
 * ==============================================================================
 * UNDER THE HOOD: Divide and Conquer O(1)
 * ==============================================================================
 *
 * This is a parallel reversal using bit masks:
 *
 * Step 1: Swap 16-bit halves
 *   n = (n >> 16) | (n << 16)
 *   [AAAA AAAA AAAA AAAA | BBBB BBBB BBBB BBBB]
 *   becomes
 *   [BBBB BBBB BBBB BBBB | AAAA AAAA AAAA AAAA]
 *
 * Step 2: Swap 8-bit pairs within each half
 *   n = ((n & 0xFF00FF00) >> 8) | ((n & 0x00FF00FF) << 8)
 *   [BB BB | AA AA] in each half
 *
 * Step 3: Swap 4-bit pairs (nibbles)
 *   n = ((n & 0xF0F0F0F0) >> 4) | ((n & 0x0F0F0F0F) << 4)
 *
 * Step 4: Swap 2-bit pairs
 *   n = ((n & 0xCCCCCCCC) >> 2) | ((n & 0x33333333) << 2)
 *   0xCC = 11001100, 0x33 = 00110011
 *
 * Step 5: Swap adjacent bits
 *   n = ((n & 0xAAAAAAAA) >> 1) | ((n & 0x55555555) << 1)
 *   0xAA = 10101010, 0x55 = 01010101
 *
 * MASK PATTERNS:
 *   0xFF00FF00 = 1111111100000000 1111111100000000 (selects high bytes)
 *   0x00FF00FF = 0000000011111111 0000000011111111 (selects low bytes)
 *   0xF0F0F0F0 = 11110000 repeated (selects high nibbles)
 *   0x0F0F0F0F = 00001111 repeated (selects low nibbles)
 *   0xCCCCCCCC = 11001100 repeated (selects bits 2,3,6,7,...)
 *   0x33333333 = 00110011 repeated (selects bits 0,1,4,5,...)
 *   0xAAAAAAAA = 10101010 repeated (selects odd positions)
 *   0x55555555 = 01010101 repeated (selects even positions)
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * Bit-by-bit:
 *   Time:  O(32) = O(1)
 *   Space: O(1)
 *
 * Divide and conquer:
 *   Time:  O(5) = O(1), exactly 5 operations
 *   Space: O(1)
 *
 * Both are O(1) for 32-bit integers.
 * Divide and conquer is faster in practice (fewer operations, better pipelining).
 *
 * ==============================================================================
 * INTERVIEW PATTERNS
 * ==============================================================================
 * 1. Bit extraction: n & 1 gets LSB
 * 2. Bit shifting: build result by shifting and OR-ing
 * 3. Divide and conquer with bit masks for parallel operations
 * 4. Magic numbers: know common masks (0xAAAAAAAA, 0x55555555, etc.)
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <bitset>
#include <cstdint>

void printBinary(uint32_t n) {
    std::cout << std::bitset<32>(n);
}

// ==============================================================================
// APPROACH 1: Bit-by-Bit Reversal - O(32)
// ==============================================================================
uint32_t reverseBits(uint32_t n) {
    uint32_t result = 0;

    std::cout << "\n=== BIT-BY-BIT REVERSAL ===\n";
    std::cout << "Extract LSB from n, shift into MSB of result\n\n";

    std::cout << "Original: ";
    printBinary(n);
    std::cout << "\n\n";

    for (int i = 0; i < 32; ++i) {
        // Step 1: Extract least significant bit of n
        // n & 1 masks all bits except the rightmost
        uint32_t bit = n & 1;

        // Step 2: Make room in result and add the bit
        // Shift result left (previous bits move to higher positions)
        // OR the new bit into the rightmost position
        result = (result << 1) | bit;

        // Step 3: Shift n right to process next bit
        n >>= 1;

        // Show progress for first and last few iterations
        if (i < 8 || i >= 28) {
            std::cout << "Bit " << i << ": extract " << bit << "\n";
            std::cout << "  Result: ";
            printBinary(result);
            std::cout << "\n";
        } else if (i == 8) {
            std::cout << "  ... (middle bits) ...\n";
        }
    }

    return result;
}

// ==============================================================================
// APPROACH 2: Divide and Conquer - O(5) operations
// ==============================================================================
uint32_t reverseBitsFast(uint32_t n) {
    std::cout << "\n=== DIVIDE AND CONQUER O(1) ===\n";
    std::cout << "Swap in powers of 2: 16 bits, 8 bits, 4 bits, 2 bits, 1 bit\n\n";

    std::cout << "Original:     ";
    printBinary(n);
    std::cout << "\n";

    // Step 1: Swap 16-bit halves
    // (n >> 16): move high 16 bits to low position
    // (n << 16): move low 16 bits to high position
    // OR them together
    n = (n >> 16) | (n << 16);
    std::cout << "Swap 16 bits: ";
    printBinary(n);
    std::cout << "\n";

    // Step 2: Swap 8-bit pairs within each 16-bit half
    // 0xFF00FF00 selects bytes at positions 1,3 (high bytes of each 16-bit)
    // 0x00FF00FF selects bytes at positions 0,2 (low bytes of each 16-bit)
    n = ((n & 0xFF00FF00) >> 8) | ((n & 0x00FF00FF) << 8);
    std::cout << "Swap 8 bits:  ";
    printBinary(n);
    std::cout << "\n";

    // Step 3: Swap 4-bit pairs (nibbles) within each byte
    // 0xF0F0F0F0 = 11110000... selects high nibbles
    // 0x0F0F0F0F = 00001111... selects low nibbles
    n = ((n & 0xF0F0F0F0) >> 4) | ((n & 0x0F0F0F0F) << 4);
    std::cout << "Swap 4 bits:  ";
    printBinary(n);
    std::cout << "\n";

    // Step 4: Swap 2-bit pairs within each nibble
    // 0xCCCCCCCC = 11001100... selects bits 2,3,6,7,...
    // 0x33333333 = 00110011... selects bits 0,1,4,5,...
    n = ((n & 0xCCCCCCCC) >> 2) | ((n & 0x33333333) << 2);
    std::cout << "Swap 2 bits:  ";
    printBinary(n);
    std::cout << "\n";

    // Step 5: Swap adjacent bits
    // 0xAAAAAAAA = 10101010... selects odd positions
    // 0x55555555 = 01010101... selects even positions
    n = ((n & 0xAAAAAAAA) >> 1) | ((n & 0x55555555) << 1);
    std::cout << "Swap 1 bit:   ";
    printBinary(n);
    std::cout << "\n";

    return n;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    uint32_t n;
    fin >> n;

    std::cout << "=== REVERSE BITS ===\n";
    std::cout << "Input: " << n << "\n";
    std::cout << "Binary: ";
    printBinary(n);
    std::cout << "\n";

    uint32_t result1 = reverseBits(n);
    uint32_t result2 = reverseBitsFast(n);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Reversed: " << result1 << "\n";
    std::cout << "Binary: ";
    printBinary(result1);
    std::cout << "\n";

    return 0;
}
