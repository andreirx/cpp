/*******************************************************************************
 * CONTAINER WITH MOST WATER
 * LeetCode 11 - Medium
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * Area between lines at positions i and j:
 *   area(i, j) = (j - i) * min(height[i], height[j])
 *
 * Two variables: width (j - i) and height (min of two lines).
 * As width decreases, we need height to increase enough to compensate.
 *
 * ==============================================================================
 * GREEDY STRATEGY
 * ==============================================================================
 * Start with maximum width (left=0, right=n-1).
 * At each step, move the SHORTER line inward.
 *
 * WHY? The shorter line is the bottleneck.
 * - Keeping it and moving the taller line can ONLY decrease area.
 * - Moving the shorter line MIGHT find a taller line.
 *
 * ==============================================================================
 * PROOF SKETCH
 * ==============================================================================
 * If height[left] < height[right]:
 *   For any j with left < j < right:
 *   - Width: j - left < right - left (smaller)
 *   - Height: min(height[left], height[j]) <= height[left] (same or smaller)
 *   - Area: area(left, j) <= area(left, right)
 *
 * So all pairs (left, j) are dominated by (left, right).
 * Safe to skip them and move left++.
 *
 * ==============================================================================
 * DIFFERENCE FROM TRAPPING RAIN WATER
 * ==============================================================================
 * Container: Find BEST pair of lines, interior bars don't matter
 * Rain Water: ALL bars contribute, interior bars create valleys
 *
 ******************************************************************************/

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>

// ==============================================================================
// APPROACH 1: Brute Force (For comparison)
// ==============================================================================
int maxAreaBruteForce(const std::vector<int>& height) {
    int n = height.size();
    int maxArea = 0;

    std::cout << "\n=== BRUTE FORCE (checking all pairs) ===\n";

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int w = j - i;
            int h = std::min(height[i], height[j]);
            int area = w * h;

            if (area > maxArea) {
                maxArea = area;
                std::cout << "  New max: lines " << i << " (h=" << height[i]
                          << ") and " << j << " (h=" << height[j]
                          << "), width=" << w << ", height=" << h
                          << ", area=" << area << "\n";
            }
        }
    }

    return maxArea;
}

// ==============================================================================
// APPROACH 2: Two Pointers (Optimal)
// ==============================================================================
int maxAreaTwoPointers(const std::vector<int>& height) {
    int left = 0;
    int right = static_cast<int>(height.size()) - 1;
    int maxArea = 0;

    std::cout << "\n=== TWO POINTERS APPROACH ===\n";

    while (left < right) {
        int w = right - left;
        int h = std::min(height[left], height[right]);
        int area = w * h;

        std::cout << "L=" << left << " (h=" << height[left]
                  << "), R=" << right << " (h=" << height[right] << ")\n";
        std::cout << "  width=" << w << ", min_height=" << h
                  << ", area=" << area;

        if (area > maxArea) {
            maxArea = area;
            std::cout << " <-- NEW MAX";
        }
        std::cout << "\n";

        // Move the shorter line
        if (height[left] < height[right]) {
            std::cout << "  " << height[left] << " < " << height[right]
                      << ", move left++\n";
            left++;
        } else if (height[right] < height[left]) {
            std::cout << "  " << height[right] << " < " << height[left]
                      << ", move right--\n";
            right--;
        } else {
            // Equal heights: can move either
            std::cout << "  heights equal, move right--\n";
            right--;
        }
    }

    return maxArea;
}

// ==============================================================================
// VISUALIZATION
// ==============================================================================
void visualize(const std::vector<int>& height, int maxH, int bestL, int bestR) {
    int n = height.size();
    if (n > 30 || maxH > 12) {
        std::cout << "(Too large to visualize)\n";
        return;
    }

    std::cout << "\n=== VISUALIZATION ===\n";
    int waterLevel = std::min(height[bestL], height[bestR]);

    for (int h = maxH; h >= 1; h--) {
        std::cout << std::setw(2) << h << " ";
        for (int i = 0; i < n; i++) {
            if (height[i] >= h) {
                std::cout << "|";  // Line
            } else if (i > bestL && i < bestR && h <= waterLevel) {
                std::cout << "~";  // Water
            } else {
                std::cout << " ";
            }
        }
        std::cout << "\n";
    }

    std::cout << "   ";
    for (int i = 0; i < n; i++) {
        std::cout << (i % 10);
    }
    std::cout << "\n";

    std::cout << "   ";
    for (int i = 0; i < n; i++) {
        if (i == bestL) std::cout << "L";
        else if (i == bestR) std::cout << "R";
        else std::cout << " ";
    }
    std::cout << "\n";

    std::cout << "Legend: | = line, ~ = water level in container\n";
    std::cout << "Best container: lines " << bestL << " and " << bestR << "\n";
}

// Find the best pair for visualization
std::pair<int,int> findBestPair(const std::vector<int>& height) {
    int left = 0, right = height.size() - 1;
    int maxArea = 0;
    int bestL = 0, bestR = right;

    while (left < right) {
        int area = (right - left) * std::min(height[left], height[right]);
        if (area > maxArea) {
            maxArea = area;
            bestL = left;
            bestR = right;
        }

        if (height[left] < height[right]) {
            left++;
        } else {
            right--;
        }
    }

    return {bestL, bestR};
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;

    std::vector<int> height(n);
    int maxH = 0;
    for (int i = 0; i < n; i++) {
        fin >> height[i];
        maxH = std::max(maxH, height[i]);
    }

    std::cout << "=== CONTAINER WITH MOST WATER ===\n";
    std::cout << "Input: [";
    for (int i = 0; i < n; i++) {
        if (i > 0) std::cout << ", ";
        std::cout << height[i];
    }
    std::cout << "]\n";

    // Find best pair for visualization
    auto best = findBestPair(height);

    visualize(height, maxH, best.first, best.second);

    // Run both approaches
    int result1 = maxAreaBruteForce(height);
    int result2 = maxAreaTwoPointers(height);

    std::cout << "\n=== RESULTS ===\n";
    std::cout << "Brute force:    " << result1 << "\n";
    std::cout << "Two pointers:   " << result2 << "\n";
    std::cout << "Best pair:      lines " << best.first << " and " << best.second << "\n";

    return 0;
}
