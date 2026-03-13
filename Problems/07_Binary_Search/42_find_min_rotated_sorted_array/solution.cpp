/**
 * Find Minimum in Rotated Sorted Array
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * The minimum element is at the "rotation point" - where the array wraps around.
 * In a rotated sorted array [4, 5, 6, 7, 0, 1, 2]:
 *   - Elements before rotation point are LARGER than elements after
 *   - The minimum is the first element of the second sorted portion
 *
 * Key observation: Compare nums[mid] with nums[right]
 *   - If nums[mid] > nums[right]: rotation point (and min) is in RIGHT half
 *   - If nums[mid] <= nums[right]: rotation point (and min) is in LEFT half or IS mid
 *
 * WHY compare with nums[right] (not nums[left])?
 *   - Comparing with nums[left] is ambiguous when array is already sorted
 *   - Example: [1,2,3,4,5] - nums[left] < nums[mid] but min is on LEFT
 *   - nums[right] comparison always tells us which side has the minimum
 *
 * ==============================================================================
 * UNDER THE HOOD: Binary Search Mechanics
 * ==============================================================================
 * This is a "find leftmost boundary" variant of binary search.
 *
 * Standard binary search finds an exact match.
 * This variant finds a BOUNDARY where a condition changes:
 *   - Condition: elements that are greater than the minimum
 *   - We're finding where "greater than min" becomes "equal to min"
 *
 * The overflow-safe mid calculation:
 *   mid = left + (right - left) / 2
 *
 *   WHY THIS MATTERS:
 *   - (left + right) can overflow if both are near INT_MAX
 *   - left + (right - left)/2 avoids this because (right - left) is always valid
 *   - Mathematically identical: left + (right - left)/2 = (2*left + right - left)/2 = (left + right)/2
 *
 * ==============================================================================
 * LOOP INVARIANT
 * ==============================================================================
 * At the start of each iteration:
 *   - The minimum element is in [left, right] (inclusive)
 *   - The subarray [left, right] contains the rotation point (or is sorted)
 *
 * Why the invariant holds:
 *   - If nums[mid] > nums[right]: min is in (mid, right], so left = mid + 1
 *   - If nums[mid] <= nums[right]: min is in [left, mid], so right = mid
 *
 * Termination:
 *   - Loop ends when left == right
 *   - At that point, left (or right) points to the minimum
 *
 * ==============================================================================
 * WHY left < right (not left <= right)?
 * ==============================================================================
 * We use left < right because:
 *   - We're NOT searching for an exact match
 *   - We're CONVERGING to a single position
 *   - When left == right, we've found the answer - no comparison needed
 *   - Using <= would cause infinite loop: if we set right = mid and left == mid == right
 *
 * This is the "converge to answer" pattern vs. "find exact match" pattern.
 *
 * ==============================================================================
 * WHY right = mid (not right = mid - 1)?
 * ==============================================================================
 * When nums[mid] <= nums[right]:
 *   - We know min is in [left, mid]
 *   - mid COULD BE the minimum
 *   - We cannot exclude it, so right = mid (keep mid in search space)
 *
 * When nums[mid] > nums[right]:
 *   - We know mid is NOT the minimum (something smaller exists to its right)
 *   - Safe to exclude mid, so left = mid + 1
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * TIME: O(log n)
 *   - Each iteration halves the search space
 *   - After k iterations: n / 2^k elements remain
 *   - When n / 2^k = 1, k = log2(n)
 *
 * SPACE: O(1)
 *   - Only left, right, mid pointers
 *
 * ==============================================================================
 * EDGE CASES
 * ==============================================================================
 * 1. Not rotated [1,2,3,4,5]: nums[mid] < nums[right] always, converges to left
 * 2. Single element [5]: left == right initially, loop doesn't run, return nums[0]
 * 3. Two elements [2,1]: mid=0, nums[0]>nums[1], left=1, converge to min
 * 4. Rotated at end [2,1]: same as above
 */

#include <iostream>
#include <fstream>
#include <vector>

int findMin(std::vector<int>& nums) {
    int left = 0, right = nums.size() - 1;
    int iteration = 0;

    std::cout << "\n=== BINARY SEARCH FOR MINIMUM ===\n";
    std::cout << "Key: Compare nums[mid] with nums[right] to find rotation point\n\n";

    // LOOP INVARIANT: Minimum is in [left, right]
    // Using < (not <=) because we CONVERGE to answer, not searching for exact match
    // When left == right, that position IS the answer
    while (left < right) {
        // Overflow-safe midpoint:
        // left + (right - left) / 2 avoids integer overflow
        // (left + right) could exceed INT_MAX if both are large
        int mid = left + (right - left) / 2;

        std::cout << "Iteration " << ++iteration << ":\n";
        std::cout << "  left=" << left << ", right=" << right << ", mid=" << mid << "\n";
        std::cout << "  Values: nums[left]=" << nums[left] << ", nums[mid]=" << nums[mid] << ", nums[right]=" << nums[right] << "\n";

        // Visualize current state
        std::cout << "  [";
        for (size_t i = 0; i < nums.size(); ++i) {
            if (i > 0) std::cout << " ";
            if (static_cast<int>(i) == left) std::cout << "L";
            if (static_cast<int>(i) == mid) std::cout << "M";
            if (static_cast<int>(i) == right) std::cout << "R";
            std::cout << nums[i];
        }
        std::cout << "]\n";

        if (nums[mid] > nums[right]) {
            // CASE 1: nums[mid] > nums[right]
            // The right portion [mid..right] is NOT sorted (contains rotation)
            // This means: rotation point is somewhere in (mid, right]
            // Therefore: minimum is in (mid, right]
            // Safe to exclude mid because something smaller exists to its right
            std::cout << "  " << nums[mid] << " > " << nums[right] << " -> rotation point in right half\n";
            std::cout << "  Min is in (mid, right], so left = mid + 1\n";
            left = mid + 1;
        } else {
            // CASE 2: nums[mid] <= nums[right]
            // The right portion [mid..right] IS sorted
            // This means: rotation point is in [left, mid] OR we're in the smaller sorted portion
            // mid COULD be the minimum, cannot exclude it
            std::cout << "  " << nums[mid] << " <= " << nums[right] << " -> right half is sorted\n";
            std::cout << "  Min is in [left, mid], so right = mid (keeping mid in search)\n";
            right = mid;
        }
        std::cout << "\n";
    }

    // Convergence: left == right, both point to minimum
    std::cout << "Converged: left = right = " << left << "\n";
    std::cout << "Minimum value: " << nums[left] << "\n";
    return nums[left];
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) fin >> nums[i];

    std::cout << "=== FIND MIN IN ROTATED SORTED ARRAY ===\n";
    std::cout << "Array: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << nums[i];
    std::cout << "]\n";

    int result = findMin(nums);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Minimum: " << result << "\n";

    return 0;
}
