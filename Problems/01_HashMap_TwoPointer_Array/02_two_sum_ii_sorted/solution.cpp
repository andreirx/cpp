/**
 * Two Sum II (Sorted Array) - Two Pointers Technique
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * The array is SORTED. This changes everything.
 *
 * Sorted property guarantees:
 *   - nums[left] ≤ nums[left+1] ≤ ... ≤ nums[right-1] ≤ nums[right]
 *
 * Two-pointer approach:
 *   - left starts at smallest element (index 0)
 *   - right starts at largest element (index n-1)
 *   - Current sum = nums[left] + nums[right]
 *
 * Decision logic (THIS IS THE KEY):
 *   - If sum == target: FOUND IT
 *   - If sum < target: need larger sum → move left pointer right
 *   - If sum > target: need smaller sum → move right pointer left
 *
 * WHY THIS WORKS:
 * Consider sum < target case. Why move left right (not right left)?
 *   - nums[right] is already the largest available
 *   - To increase sum, we must increase nums[left]
 *   - Next larger element is nums[left+1] (sorted!)
 *   - Moving right LEFT would decrease sum further
 *
 * ============================================================================
 * WHY NOT HASHMAP?
 * ============================================================================
 *
 * HashMap approach (from Two Sum I) works but wastes the sorted property.
 *   - HashMap: O(n) time, O(n) space
 *   - Two pointers: O(n) time, O(1) space
 *
 * Sorted array enables O(1) space because we can make decisions
 * based on comparison rather than lookup.
 *
 * ============================================================================
 * PROOF OF CORRECTNESS
 * ============================================================================
 *
 * Claim: If a valid pair (i, j) exists with i < j, we will find it.
 *
 * Proof by invariant:
 *   - Invariant: The answer indices satisfy left ≤ answer_i < answer_j ≤ right
 *   - Initially: left = 0, right = n-1, so invariant holds
 *   - Each step: we eliminate indices that CANNOT be part of answer
 *
 * When we move left right (sum too small):
 *   - We claim answer_i ≠ left (current left)
 *   - Why? If answer_i = left, then for any j > left:
 *     nums[left] + nums[j] ≤ nums[left] + nums[right] < target
 *     Contradiction: no valid j exists for this left
 *   - So answer_i > left, invariant preserved
 *
 * Similar argument for moving right left when sum too large.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time:  O(n) - each pointer moves at most n times, total 2n moves max
 * Space: O(1) - only two integer pointers
 *
 * This is OPTIMAL for this problem:
 *   - Must examine each element at least once → Ω(n)
 *   - Cannot use less than O(1) space
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>

/**
 * Visualize array with pointer positions.
 *
 * [L] marks left pointer, (R) marks right pointer.
 * Shows how the search space shrinks.
 */
void printArrayWithPointers(const std::vector<int>& nums, int left, int right) {
    std::cout << "  Array: [";
    for (size_t i = 0; i < nums.size(); ++i) {
        if (i == static_cast<size_t>(left) && i == static_cast<size_t>(right)) {
            std::cout << "(" << nums[i] << ")";  // Both pointers meet
        } else if (i == static_cast<size_t>(left)) {
            std::cout << "[" << nums[i] << "]";  // Left pointer
        } else if (i == static_cast<size_t>(right)) {
            std::cout << "(" << nums[i] << ")";  // Right pointer
        } else {
            std::cout << " " << nums[i] << " ";
        }
        if (i < nums.size() - 1) std::cout << ", ";
    }
    std::cout << "]\n";

    // Show pointer labels beneath
    std::cout << "          ";
    for (size_t i = 0; i < nums.size(); ++i) {
        if (i == static_cast<size_t>(left)) std::cout << " L  ";
        else if (i == static_cast<size_t>(right)) std::cout << " R  ";
        else std::cout << "    ";
        if (i < nums.size() - 1) std::cout << "  ";
    }
    std::cout << "\n";
}

std::vector<int> twoSum(std::vector<int>& nums, int target) {
    /**
     * POINTER INITIALIZATION
     *
     * left = 0: smallest element (sorted array)
     * right = n-1: largest element
     *
     * This gives us the maximum range to search.
     * Sum of extremes: if too small, only way to increase is move left.
     *                  if too large, only way to decrease is move right.
     */
    int left = 0;
    int right = static_cast<int>(nums.size()) - 1;
    int step = 0;

    std::cout << "\n=== TWO POINTERS ALGORITHM ===\n";
    std::cout << "Target: " << target << "\n";
    std::cout << "[L] = left pointer, (R) = right pointer\n\n";

    /**
     * MAIN LOOP
     *
     * Continue while pointers haven't crossed.
     * When left == right, only one element remains - can't form pair.
     *
     * Loop invariant: if solution exists, it satisfies left ≤ i < j ≤ right
     */
    while (left < right) {
        int sum = nums[left] + nums[right];

        std::cout << "Step " << step++ << ":\n";
        printArrayWithPointers(nums, left, right);
        std::cout << "  Sum: nums[" << left << "] + nums[" << right << "] = "
                  << nums[left] << " + " << nums[right] << " = " << sum << "\n";

        if (sum == target) {
            /**
             * FOUND THE PAIR
             *
             * Return 1-indexed as per problem requirement.
             * The pair is unique (problem guarantees exactly one solution).
             */
            std::cout << "  FOUND! Sum equals target!\n";
            return {left + 1, right + 1};  // 1-indexed

        } else if (sum < target) {
            /**
             * SUM TOO SMALL - NEED LARGER
             *
             * Current sum < target, need to increase it.
             *
             * Options:
             * 1. Increase nums[left] by moving left right
             * 2. Increase nums[right] by moving right right... but right is at max!
             *
             * nums[right] is already the largest element.
             * Only way to increase sum is to increase the smaller addend.
             * Move left pointer to next larger element.
             *
             * WHY NOT move right?
             * Moving right left would DECREASE nums[right], making sum even smaller.
             */
            std::cout << "  Sum " << sum << " < target " << target << " move LEFT pointer right\n\n";
            ++left;

        } else {
            /**
             * SUM TOO LARGE - NEED SMALLER
             *
             * Current sum > target, need to decrease it.
             *
             * nums[left] is already the smallest element in current range.
             * Only way to decrease sum is to decrease nums[right].
             * Move right pointer to next smaller element.
             */
            std::cout << "  Sum " << sum << " > target " << target << " move RIGHT pointer left\n\n";
            --right;
        }
    }

    // No solution found (shouldn't happen per problem constraints)
    return {};
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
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

    int target;
    fin >> target;

    std::cout << "=== TWO SUM II (SORTED) ===\n";
    std::cout << "Input file: " << argv[1] << "\n";

    std::vector<int> result = twoSum(nums, target);

    std::cout << "\n=== FINAL RESULT ===\n";
    if (result.empty()) {
        std::cout << "No solution found!\n";
    } else {
        std::cout << "1-indexed answer: [" << result[0] << ", " << result[1] << "]\n";
    }

    return 0;
}
