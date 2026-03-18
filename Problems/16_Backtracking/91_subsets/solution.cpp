/**
 * Subsets - Power Set Generation
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Subsets differ fundamentally from permutations:
 *
 * PERMUTATIONS: "Which element goes in position i?"
 *   - n choices, then n-1, then n-2...
 *   - Total: n!
 *   - Every result has exactly n elements
 *
 * SUBSETS: "Is element i included?"
 *   - 2 choices per element (include/exclude)
 *   - Total: 2^n
 *   - Results vary from 0 to n elements
 *
 * ============================================================================
 * THREE APPROACHES
 * ============================================================================
 *
 * 1. BACKTRACKING: Build subsets element by element
 *    - Record at EVERY recursion level (not just leaves)
 *    - Use 'start' parameter to avoid duplicates like {2,1}
 *
 * 2. ITERATIVE: Start with {}, double result for each element
 *    - For each new element: copy all subsets, add element to copies
 *
 * 3. BIT MANIPULATION: Map integers 0..2^n-1 to subsets
 *    - Bit i indicates whether nums[i] is included
 *
 * ============================================================================
 * UNDER THE HOOD: START PARAMETER
 * ============================================================================
 *
 * The 'start' parameter prevents generating {2,1} when {1,2} exists.
 *
 * Without start (WRONG):
 *   backtrack([])
 *   ├── add 1 → backtrack([1])
 *   │   └── add 2 → [1,2] ✓
 *   └── add 2 → backtrack([2])
 *       └── add 1 → [2,1] ✗ duplicate!
 *
 * With start:
 *   backtrack(0, [])
 *   ├── i=0: add 1 → backtrack(1, [1])
 *   │   └── i=1: add 2 → [1,2] ✓
 *   └── i=1: add 2 → backtrack(2, [2])
 *       └── (i starts at 2, can't go back to 1)
 *
 * The rule: once you pass an element, you can never go back to it.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time:  O(n * 2^n) - 2^n subsets, O(n) to copy each
 * Space: O(n) - recursion depth (excluding output)
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>

void printSubset(const std::vector<int>& subset) {
    std::cout << "[";
    for (size_t i = 0; i < subset.size(); ++i) {
        std::cout << subset[i];
        if (i < subset.size() - 1) std::cout << ",";
    }
    std::cout << "]";
}

/**
 * Backtracking approach with visualization.
 *
 * KEY DIFFERENCE FROM PERMUTATIONS:
 * - Record at EVERY level (not just when complete)
 * - Use 'start' parameter (not 'used' array)
 */
void backtrack(int start,
               std::vector<int>& current,
               const std::vector<int>& nums,
               std::vector<std::vector<int>>& result,
               int depth) {

    std::string indent(depth * 2, ' ');

    /**
     * RECORD CURRENT SUBSET
     *
     * Unlike permutations, EVERY state is a valid subset.
     * Empty set [], partial [1], complete [1,2,3] - all valid.
     */
    std::cout << indent << "Record: ";
    printSubset(current);
    std::cout << "\n";
    result.push_back(current);

    /**
     * TRY ADDING EACH REMAINING ELEMENT
     *
     * 'start' ensures we only look at elements we haven't passed.
     * This prevents duplicates: we'll get [1,2] but never [2,1].
     */
    for (size_t i = start; i < nums.size(); ++i) {
        std::cout << indent << "Include nums[" << i << "]=" << nums[i] << "\n";

        // INCLUDE element
        current.push_back(nums[i]);

        /**
         * RECURSE with i+1 (not start+1!)
         *
         * The next call can only consider elements AFTER position i.
         * This ensures each element appears at most once per subset.
         */
        backtrack(static_cast<int>(i) + 1, current, nums, result, depth + 1);

        // EXCLUDE element (backtrack)
        current.pop_back();
        std::cout << indent << "Exclude nums[" << i << "]=" << nums[i] << "\n";
    }
}

/**
 * Bit manipulation approach.
 *
 * Maps each integer from 0 to 2^n-1 to a unique subset.
 * Bit i indicates whether nums[i] is included.
 *
 * Example for n=3:
 *   mask=0b000 (0): []
 *   mask=0b001 (1): [nums[0]]
 *   mask=0b010 (2): [nums[1]]
 *   mask=0b011 (3): [nums[0], nums[1]]
 *   mask=0b100 (4): [nums[2]]
 *   mask=0b101 (5): [nums[0], nums[2]]
 *   mask=0b110 (6): [nums[1], nums[2]]
 *   mask=0b111 (7): [nums[0], nums[1], nums[2]]
 */
std::vector<std::vector<int>> subsetsBitManip(const std::vector<int>& nums) {
    std::vector<std::vector<int>> result;
    int n = static_cast<int>(nums.size());
    int total = 1 << n;  // 2^n

    std::cout << "\n=== BIT MANIPULATION APPROACH ===\n";
    std::cout << "n=" << n << ", total subsets = 2^" << n << " = " << total << "\n\n";

    for (int mask = 0; mask < total; ++mask) {
        std::vector<int> subset;

        std::cout << "mask=" << mask << " (binary: ";
        for (int b = n - 1; b >= 0; --b) {
            std::cout << ((mask >> b) & 1);
        }
        std::cout << "): ";

        for (int i = 0; i < n; ++i) {
            /**
             * Check if bit i is set in mask.
             *
             * (1 << i) creates a number with only bit i set.
             * mask & (1 << i) is non-zero iff bit i is set in mask.
             */
            if (mask & (1 << i)) {
                subset.push_back(nums[i]);
            }
        }

        printSubset(subset);
        std::cout << "\n";

        result.push_back(subset);
    }

    return result;
}

std::vector<std::vector<int>> subsets(std::vector<int>& nums) {
    std::vector<std::vector<int>> result;
    std::vector<int> current;

    std::cout << "\n=== BACKTRACKING APPROACH ===\n\n";
    backtrack(0, current, nums, result, 0);

    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  n\n";
        std::cerr << "  nums[0] nums[1] ... nums[n-1]\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open " << argv[1] << "\n";
        return 1;
    }

    int n;
    fin >> n;

    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) {
        fin >> nums[i];
    }

    std::cout << "=== SUBSETS (Power Set) ===\n";
    std::cout << "Input: ";
    printSubset(nums);
    std::cout << "\n";
    std::cout << "Expected count: 2^" << n << " = " << (1 << n) << " subsets\n";

    // Method 1: Backtracking
    std::vector<std::vector<int>> result = subsets(nums);

    std::cout << "\n=== BACKTRACKING RESULT ===\n";
    std::cout << "Count: " << result.size() << "\n";
    std::cout << "[\n";
    for (size_t i = 0; i < result.size(); ++i) {
        std::cout << "  ";
        printSubset(result[i]);
        if (i < result.size() - 1) std::cout << ",";
        std::cout << "\n";
    }
    std::cout << "]\n";

    // Method 2: Bit manipulation
    std::vector<std::vector<int>> resultBit = subsetsBitManip(nums);

    std::cout << "\n=== BIT MANIPULATION RESULT ===\n";
    std::cout << "Count: " << resultBit.size() << "\n";

    return 0;
}
