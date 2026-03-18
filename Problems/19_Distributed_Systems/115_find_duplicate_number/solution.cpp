/**
 * Find the Duplicate Number - Floyd's Cycle Detection
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Treat array as implicit linked list:
 * - Index i points to index nums[i]
 * - Since values are in [1,n], all pointers are valid
 * - Duplicate value = two indices point to same node = cycle!
 *
 * The duplicate number is the cycle entry point.
 *
 * ============================================================================
 * FLOYD'S ALGORITHM
 * ============================================================================
 *
 * Phase 1: Find intersection point
 * - Slow moves 1 step: slow = nums[slow]
 * - Fast moves 2 steps: fast = nums[nums[fast]]
 * - Eventually they meet inside cycle
 *
 * Phase 2: Find cycle entry
 * - Reset slow to start
 * - Move both 1 step until they meet
 * - Meeting point is the duplicate
 *
 * ============================================================================
 * WHY IT WORKS
 * ============================================================================
 *
 * Let μ = distance from start to cycle entry
 * Let λ = cycle length
 *
 * At first meeting:
 * - Slow traveled: μ + k₁ (some steps into cycle)
 * - Fast traveled: 2(μ + k₁)
 * - Fast - Slow = μ + k₁ = multiple of λ
 *
 * Meeting point is exactly μ steps before cycle entry (around the cycle).
 * So traveling μ more steps from meeting point = cycle entry.
 * Traveling μ steps from start = also cycle entry.
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <vector>

/**
 * Find duplicate using Floyd's cycle detection.
 *
 * Time: O(n)
 * Space: O(1)
 */
int findDuplicate(std::vector<int>& nums) {
    std::cout << "=== FLOYD'S CYCLE DETECTION ===\n\n";

    // Phase 1: Find intersection point
    std::cout << "Phase 1: Finding intersection point\n";

    int slow = nums[0];
    int fast = nums[0];

    std::cout << "  Start: slow=" << slow << ", fast=" << fast << "\n";

    int step = 0;
    do {
        slow = nums[slow];
        fast = nums[nums[fast]];
        ++step;
        std::cout << "  Step " << step << ": slow=" << slow << ", fast=" << fast << "\n";
    } while (slow != fast);

    std::cout << "  Intersection at value: " << slow << "\n\n";

    // Phase 2: Find cycle entry
    std::cout << "Phase 2: Finding cycle entry (duplicate)\n";

    slow = nums[0];
    std::cout << "  Reset slow to nums[0]=" << slow << "\n";

    step = 0;
    while (slow != fast) {
        slow = nums[slow];
        fast = nums[fast];
        ++step;
        std::cout << "  Step " << step << ": slow=" << slow << ", fast=" << fast << "\n";
    }

    std::cout << "  Cycle entry (duplicate): " << slow << "\n";

    return slow;
}

/**
 * Visualize the implicit linked list structure.
 */
void visualizeGraph(const std::vector<int>& nums) {
    std::cout << "=== IMPLICIT GRAPH ===\n";
    std::cout << "Index → nums[index]\n";
    for (size_t i = 0; i < nums.size(); ++i) {
        std::cout << "  " << i << " → " << nums[i] << "\n";
    }
    std::cout << "\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  n (size of array)\n";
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

    std::cout << "=== FIND THE DUPLICATE NUMBER ===\n";
    std::cout << "Input file: " << argv[1] << "\n";
    std::cout << "Array: [";
    for (int i = 0; i < n; ++i) {
        std::cout << nums[i];
        if (i < n - 1) std::cout << ", ";
    }
    std::cout << "]\n\n";

    visualizeGraph(nums);

    int duplicate = findDuplicate(nums);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "The duplicate number is: " << duplicate << "\n";

    return 0;
}
