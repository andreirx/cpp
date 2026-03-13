/**
 * Search in Rotated Sorted Array
 * 
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * A rotated sorted array has TWO sorted subarrays. At any midpoint, at least
 * one half is guaranteed to be sorted (not containing the rotation point).
 *
 * Original:   [1, 2, 3, 4, 5, 6, 7]
 * Rotated 3:  [4, 5, 6, 7, 1, 2, 3]
 *              ^^^^^^^^   ^^^^^^^
 *              sorted     sorted
 *              (left)     (right)
 *
 * The rotation point is the only place where nums[i] > nums[i+1].
 * By identifying which half is sorted, we can determine if target lies
 * within that sorted range, allowing us to eliminate half the search space.
 *
 * ==============================================================================
 * UNDER THE HOOD: Binary Search Mechanics
 * ==============================================================================
 * Binary search works by maintaining a search interval [left, right] and
 * repeatedly halving it. Each iteration:
 *
 *   1. Compute mid = left + (right - left) / 2
 *      WHY NOT (left + right) / 2?
 *      - If left and right are large (near INT_MAX), left + right overflows
 *      - Example: left = 2 billion, right = 2 billion
 *        left + right = 4 billion > INT_MAX (2.1 billion) = OVERFLOW!
 *      - left + (right - left) / 2 computes the same value without overflow
 *      - (right - left) is always non-negative and fits in int
 *
 *   2. Compare nums[mid] with target
 *   3. Update left or right to eliminate half the space
 *
 * ==============================================================================
 * LOOP INVARIANT
 * ==============================================================================
 * At the start of each iteration:
 *   - If target exists in nums, it lies within [left, right]
 *   - left <= right (search space is non-empty)
 *
 * Termination:
 *   - We either find target (return mid)
 *   - Or left > right (search space empty, target doesn't exist)
 *
 * ==============================================================================
 * WHY left <= right (not left < right)?
 * ==============================================================================
 * We use left <= right because:
 *   - We're searching for an EXACT match
 *   - When left == right, there's still one element to check
 *   - If we used left < right, we'd miss the case where target is at that position
 *
 * Contrast with "find minimum" which uses left < right:
 *   - That problem converges to a single element
 *   - When left == right, that IS the answer, no more checking needed
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * TIME: O(log n)
 *   - Each iteration eliminates half the search space
 *   - Starting with n elements: n -> n/2 -> n/4 -> ... -> 1
 *   - Number of halvings: log2(n)
 *   - Mathematical proof: After k iterations, search space = n / 2^k
 *     When n / 2^k = 1, we have k = log2(n)
 *
 * SPACE: O(1)
 *   - Only storing left, right, mid pointers
 *
 * ==============================================================================
 * EDGE CASES
 * ==============================================================================
 * 1. Array not rotated: [1,2,3,4,5] - works because right half is always sorted
 * 2. Single element: handled by left <= right condition
 * 3. Two elements: handled correctly by the half-determination logic
 * 4. Target at rotation point: found via the sorted-half logic
 * 5. Target doesn't exist: left crosses right, return -1
 */

#include <iostream>
#include <fstream>
#include <vector>

void printArray(const std::vector<int>& nums, int left, int right, int mid) {
    std::cout << "  [";
    for (size_t i = 0; i < nums.size(); ++i) {
        if (i > 0) std::cout << " ";
        if (static_cast<int>(i) == left) std::cout << "L";
        if (static_cast<int>(i) == mid) std::cout << "M";
        if (static_cast<int>(i) == right) std::cout << "R";
        std::cout << nums[i];
    }
    std::cout << "]\n";
}

int search(std::vector<int>& nums, int target) {
    int left = 0, right = nums.size() - 1;
    int iteration = 0;

    std::cout << "\n=== BINARY SEARCH ON ROTATED ARRAY ===\n";
    std::cout << "Target: " << target << "\n\n";

    // LOOP INVARIANT: If target exists, it's in [left, right]
    // Using <= because single-element case (left == right) still needs checking
    while (left <= right) {
        // Overflow-safe midpoint calculation:
        // mid = left + (right - left) / 2
        // This avoids (left + right) which can overflow when both are large
        int mid = left + (right - left) / 2;

        std::cout << "Iteration " << ++iteration << ":\n";
        std::cout << "  left=" << left << ", right=" << right << ", mid=" << mid << "\n";
        printArray(nums, left, right, mid);
        std::cout << "  nums[mid]=" << nums[mid] << "\n";

        if (nums[mid] == target) {
            std::cout << "  FOUND at index " << mid << "!\n";
            return mid;
        }

        // CRITICAL DECISION: Which half is sorted?
        // In a rotated array, the rotation point divides it into two sorted subarrays.
        // At most ONE of [left..mid] or [mid..right] contains the rotation point.
        // The other half is guaranteed sorted.

        if (nums[left] <= nums[mid]) {
            // Left half [left..mid] is sorted
            // WHY nums[left] <= nums[mid] (not <)?
            // - When left == mid (two elements), we need to consider it sorted
            // - Example: [3, 1] with left=0, mid=0: nums[0] <= nums[0] is true
            std::cout << "  Left half [" << left << ".." << mid << "] is sorted\n";

            // Can we find target in the sorted left half?
            // Target must be: nums[left] <= target < nums[mid]
            // We use < nums[mid] because we already checked nums[mid] != target
            if (target >= nums[left] && target < nums[mid]) {
                std::cout << "  Target " << target << " in range [" << nums[left] << ".." << nums[mid] << "), go LEFT\n";
                right = mid - 1;  // Eliminate right half, including mid (already checked)
            } else {
                std::cout << "  Target " << target << " NOT in left range, go RIGHT\n";
                left = mid + 1;   // Target must be in right half (if it exists)
            }
        } else {
            // Right half [mid..right] is sorted
            // This means left half contains the rotation point
            std::cout << "  Right half [" << mid << ".." << right << "] is sorted\n";

            // Can we find target in the sorted right half?
            // Target must be: nums[mid] < target <= nums[right]
            if (target > nums[mid] && target <= nums[right]) {
                std::cout << "  Target " << target << " in range (" << nums[mid] << ".." << nums[right] << "], go RIGHT\n";
                left = mid + 1;   // Search in right half
            } else {
                std::cout << "  Target " << target << " NOT in right range, go LEFT\n";
                right = mid - 1;  // Target must be in left half (if it exists)
            }
        }
        std::cout << "\n";
    }

    // left > right: search space exhausted, target not found
    std::cout << "  Target not found (search space exhausted)\n";
    return -1;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n, target;
    fin >> n >> target;
    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) fin >> nums[i];

    std::cout << "=== SEARCH IN ROTATED SORTED ARRAY ===\n";
    std::cout << "Array: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << nums[i];
    std::cout << "]\n";
    std::cout << "Target: " << target << "\n";

    int result = search(nums, target);

    std::cout << "\n=== RESULT ===\n";
    if (result != -1) {
        std::cout << "Found at index: " << result << "\n";
    } else {
        std::cout << "Not found, return -1\n";
    }

    return 0;
}
