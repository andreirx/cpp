/**
 * 3Sum - Sort + Fix One + Two Pointers
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Reduce 3Sum to Two Sum II:
 *   - Fix one element nums[i]
 *   - Find two elements nums[j], nums[k] such that nums[j] + nums[k] = -nums[i]
 *   - This is exactly Two Sum II on the remaining array!
 *
 * WHY SORT?
 *   1. Enables two-pointer technique for inner Two Sum
 *   2. Makes duplicate skipping trivial (duplicates are adjacent)
 *   3. Allows early termination (if nums[i] > 0, no solution possible)
 *
 * ============================================================================
 * DUPLICATE HANDLING
 * ============================================================================
 *
 * The problem asks for UNIQUE triplets. Sorted array makes this easy:
 *
 * After sorting: [-4, -1, -1, 0, 1, 2]
 *
 * For i: Skip if nums[i] == nums[i-1]
 *   - We already found all triplets starting with this value
 *
 * For left/right: After finding triplet, skip while values repeat
 *   - Prevents adding same triplet again
 *
 * WHY skip AFTER finding (not before)?
 *   - Before: might skip the first valid occurrence
 *   - After: we've recorded the triplet, now avoid duplicates
 *
 * ============================================================================
 * EARLY TERMINATION
 * ============================================================================
 *
 * After sorting, if nums[i] > 0:
 *   - All elements from i onwards are positive
 *   - Sum of three positives can't be zero
 *   - STOP immediately
 *
 * This is a significant optimization for arrays with many positives.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time:  O(n²)
 *   - Sorting: O(n log n)
 *   - Outer loop: O(n) iterations
 *   - Inner two-pointer: O(n) per outer iteration
 *   - Total: O(n log n + n × n) = O(n²)
 *
 * Space: O(1) or O(n) depending on sorting implementation
 *   - std::sort uses introsort, typically O(log n) stack space
 *   - Output not counted in space complexity
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>  // std::sort

void printArray(const std::vector<int>& nums) {
    std::cout << "[";
    for (size_t i = 0; i < nums.size(); ++i) {
        std::cout << nums[i];
        if (i < nums.size() - 1) std::cout << ", ";
    }
    std::cout << "]";
}

/**
 * Visualize array with three markers: i (fixed), L (left), R (right)
 */
void printArrayWithMarkers(const std::vector<int>& nums, int i, int left, int right) {
    std::cout << "  [";
    for (size_t idx = 0; idx < nums.size(); ++idx) {
        if (idx == static_cast<size_t>(i)) std::cout << "i:";
        else if (idx == static_cast<size_t>(left)) std::cout << "L:";
        else if (idx == static_cast<size_t>(right)) std::cout << "R:";
        else std::cout << "  ";
        std::cout << nums[idx];
        if (idx < nums.size() - 1) std::cout << ", ";
    }
    std::cout << "]\n";
}

std::vector<std::vector<int>> threeSum(std::vector<int>& nums) {
    std::vector<std::vector<int>> result;
    int n = nums.size();

    /**
     * STEP 1: SORT
     *
     * std::sort uses introsort (hybrid of quicksort, heapsort, insertion sort).
     * Average O(n log n), worst O(n log n) guaranteed.
     *
     * After sorting, we can use:
     *   - Two-pointer technique (relies on sorted order)
     *   - Adjacent duplicate detection (equal values are neighbors)
     *   - Early termination (remaining elements known to be larger)
     */
    std::cout << "\n=== STEP 1: SORT THE ARRAY ===\n";
    std::cout << "Before: "; printArray(nums); std::cout << "\n";
    std::sort(nums.begin(), nums.end());
    std::cout << "After:  "; printArray(nums); std::cout << "\n";

    std::cout << "\n=== STEP 2: FIX i, USE TWO POINTERS FOR j,k ===\n";

    /**
     * OUTER LOOP: Fix first element
     *
     * i ranges from 0 to n-3 (need at least 2 elements after i for triplet)
     *
     * For each i:
     *   - We're looking for j, k such that nums[i] + nums[j] + nums[k] = 0
     *   - Rearranged: nums[j] + nums[k] = -nums[i]
     *   - This is Two Sum II with target = -nums[i]
     */
    for (int i = 0; i < n - 2; ++i) {
        /**
         * DUPLICATE SKIP FOR i
         *
         * If nums[i] == nums[i-1], we've already found all triplets
         * that start with this value. Skip to avoid duplicates.
         *
         * WHY i > 0 check?
         * When i = 0, there's no nums[i-1] to compare.
         */
        if (i > 0 && nums[i] == nums[i - 1]) {
            std::cout << "\ni=" << i << ": Skip (duplicate of nums[" << i-1 << "]=" << nums[i] << ")\n";
            continue;
        }

        /**
         * EARLY TERMINATION
         *
         * If nums[i] > 0 and array is sorted:
         *   - All elements from index i onwards are > 0
         *   - Sum of three positives cannot be zero
         *   - No more solutions possible
         *
         * This is a huge optimization when array has many positives.
         */
        if (nums[i] > 0) {
            std::cout << "\ni=" << i << ": nums[i]=" << nums[i] << " > 0, no solution possible. STOP.\n";
            break;
        }

        std::cout << "\n--- i=" << i << ", nums[i]=" << nums[i] << ", target for pair: " << -nums[i] << " ---\n";

        /**
         * TWO POINTERS SETUP
         *
         * Search space: nums[i+1 ... n-1]
         * left: smallest available element (i+1)
         * right: largest available element (n-1)
         */
        int left = i + 1;
        int right = n - 1;

        /**
         * INNER LOOP: Two Sum II
         *
         * Find all pairs (left, right) where:
         *   nums[left] + nums[right] = -nums[i]
         *
         * Same logic as Two Sum II:
         *   - Sum too small → move left right
         *   - Sum too big → move right left
         *   - Sum matches → record and skip duplicates
         */
        while (left < right) {
            int sum = nums[i] + nums[left] + nums[right];

            printArrayWithMarkers(nums, i, left, right);
            std::cout << "  Sum: " << nums[i] << " + " << nums[left] << " + " << nums[right] << " = " << sum << "\n";

            if (sum == 0) {
                std::cout << "  FOUND TRIPLET: [" << nums[i] << ", " << nums[left] << ", " << nums[right] << "]\n";

                /**
                 * RECORD TRIPLET
                 *
                 * Initializer list creates vector in place, avoiding copy.
                 * emplace_back would be slightly more efficient but less readable.
                 */
                result.push_back({nums[i], nums[left], nums[right]});

                /**
                 * SKIP DUPLICATES AFTER FINDING
                 *
                 * Move pointers past duplicate values to avoid recording
                 * same triplet again.
                 *
                 * Example: [-2, 0, 0, 2, 2]
                 *   Find [-2, 0, 2]
                 *   Skip both 0s and both 2s to avoid duplicate triplet
                 */
                while (left < right && nums[left] == nums[left + 1]) {
                    std::cout << "  Skip duplicate left: " << nums[left] << "\n";
                    ++left;
                }
                while (left < right && nums[right] == nums[right - 1]) {
                    std::cout << "  Skip duplicate right: " << nums[right] << "\n";
                    --right;
                }

                // Move both pointers after skipping duplicates
                ++left;
                --right;

            } else if (sum < 0) {
                std::cout << "  Sum < 0, move L right\n";
                ++left;
            } else {
                std::cout << "  Sum > 0, move R left\n";
                --right;
            }
        }
    }

    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;

    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) {
        fin >> nums[i];
    }

    std::cout << "=== 3SUM ===\n";
    std::cout << "Input: "; printArray(nums); std::cout << "\n";

    auto result = threeSum(nums);

    std::cout << "\n=== FINAL RESULT ===\n";
    std::cout << "Found " << result.size() << " triplet(s):\n";
    for (const auto& triplet : result) {
        std::cout << "  [" << triplet[0] << ", " << triplet[1] << ", " << triplet[2] << "]\n";
    }

    return 0;
}
