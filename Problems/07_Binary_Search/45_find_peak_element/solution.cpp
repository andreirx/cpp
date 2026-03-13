/**
 * Find Peak Element - Binary Search
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * A peak element is strictly greater than its neighbors.
 * Key guarantee: nums[-1] = nums[n] = -infinity (boundaries are lower than all elements)
 *
 * This means: if you're at any position and look at the slope:
 *   - If ascending (nums[mid] < nums[mid+1]): a peak MUST exist to the right
 *   - If descending (nums[mid] > nums[mid+1]): a peak MUST exist to the left (or IS mid)
 *
 * WHY is a peak guaranteed?
 *   - Start from any element
 *   - Keep moving towards the higher neighbor
 *   - You can't go out of bounds (boundaries are -infinity)
 *   - You must eventually hit a peak
 *
 * Binary search exploits this: always move towards the higher neighbor,
 * eliminating half the array each time.
 *
 * ==============================================================================
 * UNDER THE HOOD: Binary Search Mechanics
 * ==============================================================================
 * This is NOT a standard binary search for a target value.
 * It's binary search for a STRUCTURAL PROPERTY (peak = local maximum).
 *
 * The search space has a "gradient" property:
 *   - At each midpoint, we can determine which direction has a peak
 *   - We don't need to search both halves - one is guaranteed sufficient
 *
 * Midpoint calculation: mid = left + (right - left) / 2
 *   WHY THIS FORM?
 *   - (left + right) / 2 can overflow if both are near INT_MAX
 *   - left + (right - left) / 2 is mathematically equivalent but overflow-safe
 *   - Example: left = 2B, right = 2B
 *     (left + right) = 4B > INT_MAX = OVERFLOW
 *     left + (right - left)/2 = 2B + 0 = 2B = SAFE
 *
 * ==============================================================================
 * LOOP INVARIANT
 * ==============================================================================
 * At the start of each iteration:
 *   - A peak element exists in [left, right]
 *   - The boundaries outside [left, right] are effectively -infinity
 *
 * Why the invariant holds:
 *   - If nums[mid] < nums[mid+1]: we're on ascending slope
 *     -> Peak is in [mid+1, right] (could be mid+1 if it's the peak)
 *     -> left = mid + 1
 *   - If nums[mid] > nums[mid+1]: we're on descending slope
 *     -> Peak is in [left, mid] (mid itself could be the peak)
 *     -> right = mid (DON'T exclude mid!)
 *
 * Termination:
 *   - Loop ends when left == right
 *   - That position is guaranteed to be a peak
 *
 * ==============================================================================
 * WHY left < right (not left <= right)?
 * ==============================================================================
 * We use left < right because:
 *   - We're CONVERGING to a peak, not searching for exact value
 *   - When left == right, we've found the peak - no more comparisons needed
 *   - Using left <= right with right = mid would cause infinite loop
 *
 * ==============================================================================
 * WHY right = mid (not right = mid - 1)?
 * ==============================================================================
 * When nums[mid] > nums[mid+1]:
 *   - We're descending: mid could BE the peak
 *   - We can't exclude mid from consideration
 *   - right = mid keeps mid in the search space
 *
 * When nums[mid] < nums[mid+1]:
 *   - We're ascending: mid is NOT a peak (mid+1 is higher)
 *   - Safe to exclude mid
 *   - left = mid + 1
 *
 * ==============================================================================
 * WHY COMPARE mid WITH mid+1 (not mid-1)?
 * ==============================================================================
 * With mid = left + (right - left) / 2:
 *   - mid is biased towards left (floor division)
 *   - mid+1 always exists when left < right (since mid < right)
 *   - mid-1 might not exist when left == mid (would access left-1)
 *
 * If we used mid = left + (right - left + 1) / 2 (ceiling):
 *   - mid would be biased towards right
 *   - We'd compare with mid-1 instead
 *   - Either works, but floor + compare-right is the convention
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * TIME: O(log n)
 *   - Each iteration eliminates half the search space
 *   - Starting with n elements: n -> n/2 -> n/4 -> ... -> 1
 *   - Number of iterations: log2(n)
 *
 * SPACE: O(1)
 *   - Only left, right, mid pointers
 *
 * ==============================================================================
 * EDGE CASES
 * ==============================================================================
 * 1. Single element [5]: left == right initially, return 0 (it's the peak)
 * 2. Two elements [1,2]: mid=0, nums[0]<nums[1], left=1, return 1
 * 3. Two elements [2,1]: mid=0, nums[0]>nums[1], right=0, return 0
 * 4. Strictly ascending [1,2,3,4]: peak at last element (index 3)
 * 5. Strictly descending [4,3,2,1]: peak at first element (index 0)
 * 6. Multiple peaks [1,3,2,4,1]: returns ANY peak (could be 1 or 3)
 *
 * ==============================================================================
 * DUPLICATE HANDLING
 * ==============================================================================
 * Problem states: nums[i] != nums[i+1] for all valid i
 * If duplicates were allowed (nums[mid] == nums[mid+1]):
 *   - Binary search breaks - can't determine direction
 *   - Would need linear scan in worst case
 *   - Similar to "Search in Rotated Sorted Array II" with duplicates
 */

#include <iostream>
#include <fstream>
#include <vector>

int findPeakElement(std::vector<int>& nums) {
    int left = 0, right = nums.size() - 1;
    int iteration = 0;

    std::cout << "\n=== BINARY SEARCH FOR PEAK ===\n";
    std::cout << "Key: Follow the ascending slope - it leads to a peak\n";
    std::cout << "Boundary condition: nums[-1] = nums[n] = -infinity\n\n";

    // LOOP INVARIANT: A peak exists in [left, right]
    // Using < because we CONVERGE to the peak (when left == right, we found it)
    while (left < right) {
        // Overflow-safe midpoint: avoids (left + right) overflow
        // mid is biased left (floor division), so mid+1 is always valid when left < right
        int mid = left + (right - left) / 2;

        std::cout << "Iteration " << ++iteration << ":\n";
        std::cout << "  left=" << left << ", right=" << right << ", mid=" << mid << "\n";
        std::cout << "  nums[mid]=" << nums[mid] << ", nums[mid+1]=" << nums[mid+1] << "\n";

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

        if (nums[mid] > nums[mid + 1]) {
            // DESCENDING slope: nums[mid] > nums[mid+1]
            // We're going downhill to the right
            // A peak exists at mid OR to its left
            // mid COULD be the peak (if nums[mid-1] < nums[mid])
            // Cannot exclude mid from search space
            std::cout << "  " << nums[mid] << " > " << nums[mid+1] << " (descending)\n";
            std::cout << "  Peak is at mid or to the left -> right = mid\n";
            right = mid;
        } else {
            // ASCENDING slope: nums[mid] < nums[mid+1]
            // We're going uphill to the right
            // A peak MUST exist to the right of mid
            // mid is NOT a peak (mid+1 is higher), safe to exclude
            std::cout << "  " << nums[mid] << " < " << nums[mid+1] << " (ascending)\n";
            std::cout << "  Peak is to the right -> left = mid + 1\n";
            left = mid + 1;
        }
        std::cout << "\n";
    }

    // Convergence: left == right
    // This position is guaranteed to be a peak
    std::cout << "Converged at index " << left << ", value = " << nums[left] << "\n";

    // Verify it's a peak (for educational purposes)
    bool leftOk = (left == 0) || (nums[left] > nums[left-1]);
    bool rightOk = (left == static_cast<int>(nums.size())-1) || (nums[left] > nums[left+1]);
    std::cout << "Verification: ";
    if (left > 0) std::cout << nums[left-1] << " < ";
    std::cout << nums[left];
    if (left < static_cast<int>(nums.size())-1) std::cout << " > " << nums[left+1];
    std::cout << " -> " << (leftOk && rightOk ? "VALID PEAK" : "ERROR") << "\n";

    return left;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) fin >> nums[i];

    std::cout << "=== FIND PEAK ELEMENT ===\n";
    std::cout << "Array: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << nums[i];
    std::cout << "]\n";
    std::cout << "Peak: element greater than both neighbors\n";
    std::cout << "(Boundaries are treated as -infinity)\n";

    int result = findPeakElement(nums);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Peak at index: " << result << " (value: " << nums[result] << ")\n";

    return 0;
}
