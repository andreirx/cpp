/**
 * Koko Eating Bananas - Binary Search on Answer
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * This is "BINARY SEARCH ON ANSWER" - a powerful technique where:
 *   - The answer space is monotonic (if speed K works, K+1 also works)
 *   - We can efficiently CHECK if a candidate answer is valid
 *   - We binary search on the answer itself, not on array indices
 *
 * Problem transformation:
 *   - Instead of "find minimum speed"
 *   - Think "what's the smallest K where canFinish(K, H) is true?"
 *   - canFinish() is monotonic: false, false, ..., false, TRUE, true, true, ...
 *   - We're finding the BOUNDARY where it becomes true
 *
 * This pattern appears in many problems:
 *   - Capacity to ship packages (LC 1011)
 *   - Split array largest sum (LC 410)
 *   - Magnetic force between balls (LC 1552)
 *   - Any "minimize maximum" or "maximize minimum" problem
 *
 * ==============================================================================
 * UNDER THE HOOD: Binary Search Mechanics
 * ==============================================================================
 * The search space is [1, max(piles)]:
 *   - Minimum speed: 1 banana/hour (any slower is impossible)
 *   - Maximum speed: max(piles) (eating faster doesn't help - 1 pile/hour max)
 *
 * Midpoint calculation: mid = left + (right - left) / 2
 *   WHY NOT (left + right) / 2?
 *   - If left and right are near INT_MAX, left + right overflows
 *   - left + (right - left)/2 computes the same value safely
 *   - The division happens on a smaller number (right - left)
 *
 * Ceiling division for hours: (pile + speed - 1) / speed
 *   - Koko eats AT MOST 'speed' bananas per hour
 *   - For a pile of 7 bananas at speed 3: ceil(7/3) = 3 hours
 *   - Formula: ceil(a/b) = (a + b - 1) / b (integer math, no floating point)
 *   - Equivalent to: (a - 1) / b + 1 (also works, slightly different)
 *
 * ==============================================================================
 * LOOP INVARIANT
 * ==============================================================================
 * At the start of each iteration:
 *   - The answer (minimum valid speed) is in [left, right]
 *   - All speeds < left are INVALID (take too long)
 *   - All speeds > right are VALID but not minimum
 *
 * Why invariant holds:
 *   - If hoursNeeded(mid) <= H: mid works, but maybe smaller works too
 *     -> Keep mid in search space: right = mid
 *   - If hoursNeeded(mid) > H: mid doesn't work, need larger
 *     -> Exclude mid: left = mid + 1
 *
 * Termination:
 *   - Loop ends when left == right
 *   - That value is the minimum speed that works
 *
 * ==============================================================================
 * WHY left < right (not left <= right)?
 * ==============================================================================
 * We use left < right because we're CONVERGING to the answer:
 *   - We're not searching for an exact match in an array
 *   - We're finding the minimum value satisfying a condition
 *   - When left == right, we've converged - that IS the answer
 *
 * Using left <= right would cause infinite loop:
 *   - If left == mid == right and we set right = mid, nothing changes
 *
 * ==============================================================================
 * WHY RETURN left (not right)?
 * ==============================================================================
 * At termination: left == right, so either works.
 * Convention: return left (the "first valid" value).
 *
 * Mental model:
 *   - left is "first value that might work"
 *   - right is "last value we're considering"
 *   - When they meet, that's our answer
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * TIME: O(n * log(max(piles)))
 *   - Binary search: O(log(max(piles))) iterations
 *   - Each iteration: O(n) to compute total hours (sum over all piles)
 *
 *   Example: piles = [30, 11, 23, 4, 20], max = 30
 *   - Binary search range: [1, 30] -> ~5 iterations
 *   - Each iteration: 5 pile calculations
 *   - Total: ~25 operations
 *
 * SPACE: O(1)
 *   - Only storing left, right, mid, hours
 *
 * ==============================================================================
 * EDGE CASES
 * ==============================================================================
 * 1. Single pile [3], H=3: speed 1 works (3 hours for 3 bananas)
 * 2. H == n: must eat at least one pile per hour, answer = max(piles)
 * 3. Large piles: use long long for hours sum to avoid overflow
 * 4. All piles same size: answer is ceil(pile_size * n / H)
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cmath>

// Calculate total hours needed at given speed
// Returns long long to avoid overflow when summing many piles
long long hoursNeeded(const std::vector<int>& piles, int speed) {
    long long hours = 0;
    for (int pile : piles) {
        // Ceiling division: ceil(pile / speed) = (pile + speed - 1) / speed
        // WHY: Koko spends 1 hour per pile, eating at most 'speed' bananas
        // A pile of 7 at speed 3: hours = ceil(7/3) = 3
        // Using integer math avoids floating point imprecision
        hours += (pile + speed - 1) / speed;
    }
    return hours;
}

int minEatingSpeed(std::vector<int>& piles, int h) {
    // Search space: [1, max(piles)]
    // - Minimum: 1 banana/hour (slowest possible)
    // - Maximum: max(piles) (eating faster is wasteful - still 1 hour per pile)
    int left = 1;
    int right = *std::max_element(piles.begin(), piles.end());
    int iteration = 0;

    std::cout << "\n=== BINARY SEARCH ON SPEED ===\n";
    std::cout << "Search range: [" << left << ", " << right << "]\n";
    std::cout << "Target hours: " << h << "\n\n";

    // LOOP INVARIANT: Minimum valid speed is in [left, right]
    // Using < because we CONVERGE to answer (when left == right, that's it)
    while (left < right) {
        // Overflow-safe midpoint calculation
        // If left = 1 billion, right = 2 billion:
        //   (left + right) = 3 billion > INT_MAX -> OVERFLOW
        //   left + (right - left)/2 = 1B + 0.5B = 1.5B -> SAFE
        int mid = left + (right - left) / 2;

        std::cout << "Iteration " << ++iteration << ":\n";
        std::cout << "  Testing speed = " << mid << " bananas/hour\n";

        long long hours = hoursNeeded(piles, mid);

        // Show calculation details
        std::cout << "  Hours needed: ";
        for (size_t i = 0; i < piles.size(); ++i) {
            if (i > 0) std::cout << " + ";
            int h_pile = (piles[i] + mid - 1) / mid;
            std::cout << "ceil(" << piles[i] << "/" << mid << ")=" << h_pile;
        }
        std::cout << " = " << hours << "\n";

        if (hours <= h) {
            // Speed 'mid' is VALID (can finish in time)
            // But maybe a SLOWER speed also works
            // Keep mid in search space, try smaller
            std::cout << "  " << hours << " <= " << h << " -> VALID, try slower speed\n";
            std::cout << "  right = mid = " << mid << " (keep mid in search space)\n";
            right = mid;
        } else {
            // Speed 'mid' is INVALID (takes too long)
            // Need FASTER speed, exclude mid
            std::cout << "  " << hours << " > " << h << " -> INVALID, need faster speed\n";
            std::cout << "  left = mid + 1 = " << (mid + 1) << " (exclude mid)\n";
            left = mid + 1;
        }
        std::cout << "  New range: [" << left << ", " << right << "]\n\n";
    }

    // Convergence: left == right
    // This is the minimum speed that allows finishing in H hours
    std::cout << "Converged: minimum speed = " << left << "\n";
    return left;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n, h;
    fin >> n >> h;

    std::vector<int> piles(n);
    for (int i = 0; i < n; ++i) fin >> piles[i];

    std::cout << "=== KOKO EATING BANANAS ===\n";
    std::cout << "Piles: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << piles[i];
    std::cout << "]\n";
    std::cout << "Hours available: " << h << "\n";

    int result = minEatingSpeed(piles, h);

    std::cout << "=== RESULT ===\n";
    std::cout << "Minimum eating speed: " << result << " bananas/hour\n";

    return 0;
}
