/**
 * Subsets II - Subsets with Duplicate Handling
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * This problem combines two patterns:
 * 1. SUBSETS: Use 'start' parameter, record every state
 * 2. DUPLICATE HANDLING: Sort + skip same-level duplicates
 *
 * The key skip condition:
 *   if (i > start && nums[i] == nums[i-1]) continue;
 *
 * This says: "At this recursion level, if we've already tried a particular
 * value, don't try it again with a different index."
 *
 * ============================================================================
 * WHY i > start (NOT i > 0)
 * ============================================================================
 *
 * 'start' marks the beginning of our choices at this level.
 *
 * Consider backtrack(start=1, current=[1]):
 *   - When i=1 (first iteration), we haven't tried anything yet at this level
 *   - When i=2, we've tried nums[1], so check if nums[2] == nums[1]
 *
 * If we used i > 0 instead:
 *   - At backtrack(start=1), when i=1, we'd check nums[1] vs nums[0]
 *   - But nums[0] is in a DIFFERENT recursion level! Wrong comparison.
 *
 * ============================================================================
 * DIFFERENCE FROM PERMUTATIONS II
 * ============================================================================
 *
 * Permutations II:  if (i > 0 && nums[i] == nums[i-1] && !used[i-1]) continue;
 * Subsets II:       if (i > start && nums[i] == nums[i-1]) continue;
 *
 * Why different?
 * - Permutations uses 'used' array to track which elements are in current
 * - Subsets uses 'start' parameter instead - elements before start are
 *   considered "passed" (we can't go back to them)
 *
 * The !used[i-1] in permutations ensures we use duplicates in index order.
 * The i > start in subsets ensures we don't retry same values at same level.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time:  O(n * 2^n) worst case, much less with duplicates
 * Space: O(n) recursion depth
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>  // std::sort

void printSubset(const std::vector<int>& subset) {
    std::cout << "[";
    for (size_t i = 0; i < subset.size(); ++i) {
        std::cout << subset[i];
        if (i < subset.size() - 1) std::cout << ",";
    }
    std::cout << "]";
}

/**
 * Backtracking with duplicate handling.
 */
void backtrack(int start,
               std::vector<int>& current,
               const std::vector<int>& nums,
               std::vector<std::vector<int>>& result,
               int depth) {

    std::string indent(depth * 2, ' ');

    // Record current state (every subset is valid)
    std::cout << indent << "Record: ";
    printSubset(current);
    std::cout << "\n";
    result.push_back(current);

    for (int i = start; i < static_cast<int>(nums.size()); ++i) {
        /**
         * DUPLICATE SKIP CONDITION
         *
         * Skip nums[i] if:
         *   1. i > start (not the first element at this level)
         *   2. nums[i] == nums[i-1] (same value as previous)
         *
         * Example: nums = [1, 2, 2], start = 0
         *   i=0: 1, no skip
         *   i=1: 2, no skip (i == start? No, but i-1 is 1 which != 2)
         *   i=2: 2, check: i(2) > start(0)? YES. nums[2]==nums[1]? YES.
         *        → SKIP! We already tried value 2 at this level.
         */
        if (i > start && nums[i] == nums[i-1]) {
            std::cout << indent << "SKIP nums[" << i << "]=" << nums[i]
                      << " (same value already tried at this level)\n";
            continue;
        }

        std::cout << indent << "Include nums[" << i << "]=" << nums[i] << "\n";

        current.push_back(nums[i]);
        backtrack(i + 1, current, nums, result, depth + 1);
        current.pop_back();

        std::cout << indent << "Exclude nums[" << i << "]=" << nums[i] << "\n";
    }
}

std::vector<std::vector<int>> subsetsWithDup(std::vector<int>& nums) {
    std::vector<std::vector<int>> result;
    std::vector<int> current;

    /**
     * CRITICAL: Sort the array first!
     *
     * This brings duplicates together, enabling detection via nums[i]==nums[i-1].
     */
    std::sort(nums.begin(), nums.end());

    std::cout << "\n=== BACKTRACKING EXECUTION ===\n";
    std::cout << "Sorted nums: ";
    printSubset(nums);
    std::cout << "\n\n";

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

    std::cout << "=== SUBSETS II (with duplicates) ===\n";
    std::cout << "Input: ";
    printSubset(nums);
    std::cout << "\n";

    std::vector<std::vector<int>> result = subsetsWithDup(nums);

    std::cout << "\n=== ALL UNIQUE SUBSETS ===\n";
    std::cout << "Count: " << result.size() << "\n";
    std::cout << "[\n";
    for (size_t i = 0; i < result.size(); ++i) {
        std::cout << "  ";
        printSubset(result[i]);
        if (i < result.size() - 1) std::cout << ",";
        std::cout << "\n";
    }
    std::cout << "]\n";

    return 0;
}
