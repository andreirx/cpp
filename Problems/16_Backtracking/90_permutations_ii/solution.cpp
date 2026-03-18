/**
 * Permutations II - Backtracking with Duplicate Handling
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Problem: Input may contain duplicates, but output must be unique permutations.
 *
 * Example: [1, 1, 2]
 *   Without duplicate handling: [1,1,2] generated twice
 *     - First 1 at pos 0, second 1 at pos 1
 *     - Second 1 at pos 0, first 1 at pos 1
 *     Both produce [1,1,2] - DUPLICATE!
 *
 * Solution: SORT + SKIP
 *   1. Sort the array (duplicates become adjacent)
 *   2. Among duplicates, only use the leftmost available one
 *
 * ============================================================================
 * THE KEY SKIP CONDITION
 * ============================================================================
 *
 *   if (i > 0 && nums[i] == nums[i-1] && !used[i-1]) continue;
 *
 * In English: "Skip nums[i] if it's a duplicate AND the previous duplicate
 * is NOT already in the current permutation."
 *
 * WHY THIS WORKS:
 *   Consider duplicates at indices i-1 and i.
 *   If used[i-1] == false, it means i-1 is still available.
 *   If we use i now, we'd get the same result as using i-1 first.
 *   By always using the earlier index first, we canonicalize.
 *
 * ALTERNATIVE: if (i > 0 && nums[i] == nums[i-1] && used[i-1]) continue;
 *   This also works! It says: "Skip if previous duplicate IS used."
 *   Both eliminate duplicates, just prune at different tree branches.
 *
 * ============================================================================
 * UNDER THE HOOD: DECISION TREE PRUNING
 * ============================================================================
 *
 * nums = [1a, 1b, 2]  (subscripts to distinguish duplicates)
 *
 * WITHOUT pruning:
 *                       []
 *           /           |           \
 *        [1a]         [1b]          [2]
 *       /    \       /    \        /   \
 *    [1a,1b][1a,2] [1b,1a][1b,2] [2,1a][2,1b]
 *
 * WITH pruning (!used[i-1]):
 *                       []
 *           /           |           \
 *        [1a]         [1b]          [2]
 *       /    \         X           /   \
 *    [1a,1b][1a,2]   SKIP!      [2,1a][2,1b]
 *                                        X
 *                                      SKIP!
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time:  O(n * n!) worst case, but typically much less with duplicates
 *        Actual count: n! / (k1! * k2! * ...) where ki is count of ith unique
 * Space: O(n) recursion depth
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>  // std::sort

void printPermutation(const std::vector<int>& perm) {
    std::cout << "[";
    for (size_t i = 0; i < perm.size(); ++i) {
        std::cout << perm[i];
        if (i < perm.size() - 1) std::cout << ",";
    }
    std::cout << "]";
}

void printState(const std::vector<int>& current,
                const std::vector<bool>& used,
                const std::vector<int>& nums,
                int depth) {
    std::string indent(depth * 2, ' ');

    std::cout << indent << "current=";
    printPermutation(current);

    std::cout << " used=[";
    for (size_t i = 0; i < used.size(); ++i) {
        std::cout << (used[i] ? "T" : "F");
        if (i < used.size() - 1) std::cout << ",";
    }
    std::cout << "]";

    std::cout << " nums=[";
    for (size_t i = 0; i < nums.size(); ++i) {
        std::cout << nums[i];
        if (i < nums.size() - 1) std::cout << ",";
    }
    std::cout << "]\n";
}

/**
 * Core backtracking with duplicate handling.
 *
 * The only difference from Permutations I is the skip condition.
 */
void backtrack(std::vector<int>& current,
               std::vector<bool>& used,
               const std::vector<int>& nums,
               std::vector<std::vector<int>>& result,
               int depth) {

    std::string indent(depth * 2, ' ');

    // Base case: permutation complete
    if (current.size() == nums.size()) {
        std::cout << indent << "COMPLETE: ";
        printPermutation(current);
        std::cout << "\n";
        result.push_back(current);
        return;
    }

    for (size_t i = 0; i < nums.size(); ++i) {
        // Skip already-used elements
        if (used[i]) {
            continue;
        }

        /**
         * DUPLICATE SKIP CONDITION
         *
         * Skip nums[i] if:
         *   1. It equals the previous element (duplicate)
         *   2. The previous element is NOT used
         *
         * This ensures among duplicates, we always pick in left-to-right order.
         *
         * Example: nums = [1, 1, 2], considering position 0
         *   i=0: No skip (i not > 0)
         *   i=1: nums[1]==nums[0]? YES (both are 1)
         *        used[0] == false? YES (first 1 not used)
         *        → SKIP! We must use index 0 before index 1
         */
        if (i > 0 && nums[i] == nums[i-1] && !used[i-1]) {
            std::cout << indent << "SKIP nums[" << i << "]=" << nums[i]
                      << " (duplicate, and nums[" << (i-1) << "] not used)\n";
            continue;
        }

        std::cout << indent << "Choose nums[" << i << "]=" << nums[i] << "\n";

        // Make choice
        used[i] = true;
        current.push_back(nums[i]);

        printState(current, used, nums, depth + 1);

        // Recurse
        backtrack(current, used, nums, result, depth + 1);

        // Undo choice (backtrack)
        current.pop_back();
        used[i] = false;

        std::cout << indent << "Backtracked from " << nums[i] << "\n";
    }
}

std::vector<std::vector<int>> permuteUnique(std::vector<int>& nums) {
    std::vector<std::vector<int>> result;
    std::vector<int> current;
    std::vector<bool> used(nums.size(), false);

    /**
     * CRITICAL: Sort the array first!
     *
     * This brings duplicates together, making them adjacent.
     * Without sorting, the skip condition (nums[i] == nums[i-1])
     * wouldn't reliably detect all duplicates.
     */
    std::sort(nums.begin(), nums.end());

    std::cout << "\n=== BACKTRACKING EXECUTION ===\n";
    std::cout << "Sorted nums: ";
    printPermutation(nums);
    std::cout << "\n\n";

    backtrack(current, used, nums, result, 0);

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

    std::cout << "=== PERMUTATIONS II (with duplicates) ===\n";
    std::cout << "Input: ";
    printPermutation(nums);
    std::cout << "\n";

    std::vector<std::vector<int>> result = permuteUnique(nums);

    std::cout << "\n=== ALL UNIQUE PERMUTATIONS ===\n";
    std::cout << "Count: " << result.size() << "\n";
    std::cout << "[\n";
    for (size_t i = 0; i < result.size(); ++i) {
        std::cout << "  ";
        printPermutation(result[i]);
        if (i < result.size() - 1) std::cout << ",";
        std::cout << "\n";
    }
    std::cout << "]\n";

    return 0;
}
