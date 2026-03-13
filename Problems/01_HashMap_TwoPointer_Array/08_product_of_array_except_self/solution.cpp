/**
 * Product of Array Except Self - Prefix/Suffix Products
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * result[i] = product of all elements EXCEPT nums[i]
 *           = (product of elements BEFORE i) × (product of elements AFTER i)
 *           = prefix_product[i] × suffix_product[i]
 *
 * VISUAL:
 *   nums:    [1,   2,   3,   4]
 *   index:    0    1    2    3
 *
 *   result[2] = product of [1,2] × product of [4]
 *             = 2 × 4 = 8
 *
 * ============================================================================
 * WHY NOT JUST DIVIDE?
 * ============================================================================
 *
 * Naive approach: total = product of all, result[i] = total / nums[i]
 *
 * Problems:
 *   1. Division by zero if any nums[i] = 0
 *   2. Integer overflow for large products
 *   3. Problem explicitly forbids division
 *
 * Prefix/suffix approach avoids division entirely.
 *
 * ============================================================================
 * TWO-PASS ALGORITHM
 * ============================================================================
 *
 * PASS 1 (LEFT TO RIGHT): Compute prefix products
 *   result[i] = product of nums[0..i-1]
 *
 *   nums:    [1, 2, 3, 4]
 *   prefix:  [1, 1, 2, 6]  (product of elements before each index)
 *
 * PASS 2 (RIGHT TO LEFT): Multiply by suffix products
 *   result[i] *= product of nums[i+1..n-1]
 *
 *   suffix at each position: [24, 12, 4, 1]  (product of elements after)
 *   result: [1×24, 1×12, 2×4, 6×1] = [24, 12, 8, 6]
 *
 * ============================================================================
 * WHY O(1) SPACE (EXCLUDING OUTPUT)
 * ============================================================================
 *
 * We use the output array to store prefix products.
 * For suffix, we only need a running product variable.
 *
 * No separate prefix[] or suffix[] arrays needed.
 *
 * Memory: O(n) for output (required), O(1) extra space.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time: O(n)
 *   - Pass 1: O(n) for prefix products
 *   - Pass 2: O(n) for suffix multiplication
 *   - Total: O(2n) = O(n)
 *
 * Space: O(1) extra
 *   - Output array: O(n) but not counted (required for answer)
 *   - Extra variables: leftProduct, rightProduct (O(1))
 *
 * This is OPTIMAL:
 *   - Must touch each element at least once → Ω(n) time
 *   - Must produce n outputs → Ω(n) output space
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>

std::vector<int> productExceptSelf(std::vector<int>& nums) {
    int n = nums.size();

    /**
     * RESULT ARRAY
     *
     * Initialize all to 1 (multiplicative identity).
     * This simplifies the prefix product calculation:
     *   result[i] = result[i-1] * nums[i-1]
     *
     * At end of pass 1, result[i] = product of nums[0..i-1].
     */
    std::vector<int> result(n, 1);

    std::cout << "\n=== TWO-PASS APPROACH ===\n";
    std::cout << "Pass 1: Left products (prefix)\n";
    std::cout << "Pass 2: Right products (suffix)\n\n";

    /**
     * PASS 1: LEFT TO RIGHT (PREFIX PRODUCTS)
     *
     * Compute product of all elements to the LEFT of each index.
     *
     * leftProduct starts at 1 (identity for multiplication).
     * For each index:
     *   1. Store current leftProduct in result[i]
     *   2. Update leftProduct by multiplying with nums[i]
     *
     * After this pass:
     *   result[i] = nums[0] × nums[1] × ... × nums[i-1]
     *
     * WHY store THEN multiply?
     * We want product of elements BEFORE i, not including i.
     * Multiply after ensures nums[i] goes into leftProduct for future indices.
     */
    std::cout << "=== LEFT PASS ===\n";
    int leftProduct = 1;
    for (int i = 0; i < n; ++i) {
        result[i] = leftProduct;
        std::cout << "result[" << i << "] = " << leftProduct
                  << " (product of elements before index " << i << ")\n";

        // Include nums[i] in leftProduct for next iteration
        leftProduct *= nums[i];
    }

    std::cout << "\nAfter left pass: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << result[i];
    std::cout << "]\n\n";

    /**
     * PASS 2: RIGHT TO LEFT (SUFFIX PRODUCTS)
     *
     * Multiply each result[i] by product of elements to the RIGHT.
     *
     * rightProduct starts at 1 (identity).
     * Iterate from right to left:
     *   1. Multiply result[i] by rightProduct
     *   2. Update rightProduct by multiplying with nums[i]
     *
     * After this pass:
     *   result[i] = (prefix product) × (suffix product)
     *             = (product before i) × (product after i)
     *             = product of all except nums[i]
     *
     * WHY right to left?
     * We're accumulating product of elements AFTER each index.
     * Starting from right, we can use running variable.
     */
    std::cout << "=== RIGHT PASS ===\n";
    int rightProduct = 1;
    for (int i = n - 1; i >= 0; --i) {
        result[i] *= rightProduct;
        std::cout << "result[" << i << "] *= " << rightProduct
                  << " → " << result[i] << "\n";

        // Include nums[i] in rightProduct for next (leftward) iteration
        rightProduct *= nums[i];
    }

    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) fin >> nums[i];

    std::cout << "=== PRODUCT OF ARRAY EXCEPT SELF ===\n";
    std::cout << "Input: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << nums[i];
    std::cout << "]\n";
    std::cout << "Output[i] = product of all elements except nums[i]\n";

    auto result = productExceptSelf(nums);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "[";
    for (size_t i = 0; i < result.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << result[i];
    }
    std::cout << "]\n";

    /**
     * VERIFICATION
     *
     * For nums = [1, 2, 3, 4]:
     *   result[0] = 2×3×4 = 24
     *   result[1] = 1×3×4 = 12
     *   result[2] = 1×2×4 = 8
     *   result[3] = 1×2×3 = 6
     *   Answer: [24, 12, 8, 6]
     */

    return 0;
}
