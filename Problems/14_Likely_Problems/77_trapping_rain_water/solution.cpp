/*******************************************************************************
 * TRAPPING RAIN WATER
 * LeetCode 42 - Hard
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * Water at each position is bounded by the MINIMUM of:
 *   - Maximum height to the LEFT
 *   - Maximum height to the RIGHT
 *
 * water[i] = max(0, min(maxLeft[i], maxRight[i]) - height[i])
 *
 * ==============================================================================
 * WHY THIS FORMULA?
 * ==============================================================================
 * Think of it physically:
 * - Water rises to the level of the shorter wall
 * - If both walls are taller than current bar, water fills to min(walls)
 * - If current bar is taller than min(walls), no water (bar sticks out)
 *
 * ==============================================================================
 * THREE APPROACHES
 * ==============================================================================
 *
 * 1. DP Arrays: Precompute maxLeft[], maxRight[], then calculate water
 *    Time: O(n), Space: O(n)
 *
 * 2. Two Pointers: Process from side with smaller known boundary
 *    Time: O(n), Space: O(1) -- OPTIMAL
 *
 * 3. Monotonic Stack: Find pools layer by layer (horizontal processing)
 *    Time: O(n), Space: O(n)
 *
 * ==============================================================================
 * TWO POINTERS INSIGHT
 * ==============================================================================
 * If height[left] < height[right]:
 *   - Right has a taller wall, so water at left is bounded by maxLeft
 *   - We can safely compute water[left] and move left++
 *
 * If height[right] <= height[left]:
 *   - Left has a taller wall, so water at right is bounded by maxRight
 *   - We can safely compute water[right] and move right--
 *
 ******************************************************************************/

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>
#include <stack>

// ==============================================================================
// APPROACH 1: DP Arrays (Easy to understand)
// ==============================================================================
int trapDP(std::vector<int>& height) {
    int n = height.size();
    if (n < 3) return 0;

    std::vector<int> maxLeft(n), maxRight(n);

    std::cout << "\n=== DP APPROACH ===\n";

    // Forward pass: compute max from left
    maxLeft[0] = height[0];
    for (int i = 1; i < n; i++) {
        maxLeft[i] = std::max(maxLeft[i-1], height[i]);
    }

    std::cout << "maxLeft:  [";
    for (int i = 0; i < n; i++) {
        if (i > 0) std::cout << ", ";
        std::cout << maxLeft[i];
    }
    std::cout << "]\n";

    // Backward pass: compute max from right
    maxRight[n-1] = height[n-1];
    for (int i = n-2; i >= 0; i--) {
        maxRight[i] = std::max(maxRight[i+1], height[i]);
    }

    std::cout << "maxRight: [";
    for (int i = 0; i < n; i++) {
        if (i > 0) std::cout << ", ";
        std::cout << maxRight[i];
    }
    std::cout << "]\n";

    // Calculate water at each position
    int water = 0;
    std::cout << "\nWater calculation:\n";
    for (int i = 0; i < n; i++) {
        int w = std::min(maxLeft[i], maxRight[i]) - height[i];
        std::cout << "  i=" << i << ": min(" << maxLeft[i] << "," << maxRight[i]
                  << ") - " << height[i] << " = " << w << "\n";
        water += w;
    }

    return water;
}

// ==============================================================================
// APPROACH 2: Two Pointers (Optimal - O(1) space)
// ==============================================================================
int trapTwoPointers(std::vector<int>& height) {
    int n = height.size();
    if (n < 3) return 0;

    int left = 0, right = n - 1;
    int maxLeft = 0, maxRight = 0;
    int water = 0;

    std::cout << "\n=== TWO POINTERS APPROACH ===\n";

    while (left < right) {
        std::cout << "left=" << left << " (h=" << height[left]
                  << "), right=" << right << " (h=" << height[right] << ")\n";

        if (height[left] < height[right]) {
            // Right side has taller (or equal) bar
            // Water at left is bounded by maxLeft
            if (height[left] >= maxLeft) {
                std::cout << "  height[left]=" << height[left]
                          << " >= maxLeft=" << maxLeft << ", update maxLeft\n";
                maxLeft = height[left];
            } else {
                int w = maxLeft - height[left];
                std::cout << "  water += " << maxLeft << " - " << height[left]
                          << " = " << w << "\n";
                water += w;
            }
            left++;
        } else {
            // Left side has taller bar
            // Water at right is bounded by maxRight
            if (height[right] >= maxRight) {
                std::cout << "  height[right]=" << height[right]
                          << " >= maxRight=" << maxRight << ", update maxRight\n";
                maxRight = height[right];
            } else {
                int w = maxRight - height[right];
                std::cout << "  water += " << maxRight << " - " << height[right]
                          << " = " << w << "\n";
                water += w;
            }
            right--;
        }
    }

    return water;
}

// ==============================================================================
// APPROACH 3: Monotonic Stack (Horizontal layers)
// ==============================================================================
int trapStack(std::vector<int>& height) {
    int n = height.size();
    if (n < 3) return 0;

    std::stack<int> st;  // Indices in decreasing height order
    int water = 0;

    std::cout << "\n=== STACK APPROACH ===\n";

    for (int i = 0; i < n; i++) {
        std::cout << "i=" << i << " (h=" << height[i] << "), stack=[";
        std::stack<int> temp = st;
        std::vector<int> v;
        while (!temp.empty()) { v.push_back(temp.top()); temp.pop(); }
        for (int j = v.size()-1; j >= 0; j--) {
            if (j < (int)v.size()-1) std::cout << ",";
            std::cout << v[j];
        }
        std::cout << "]\n";

        while (!st.empty() && height[i] > height[st.top()]) {
            int mid = st.top();
            st.pop();

            if (st.empty()) {
                std::cout << "  popped mid=" << mid << ", stack empty, no left wall\n";
                break;
            }

            int leftIdx = st.top();
            int width = i - leftIdx - 1;
            int bounded = std::min(height[leftIdx], height[i]) - height[mid];

            std::cout << "  pool: left=" << leftIdx << " (h=" << height[leftIdx]
                      << "), mid=" << mid << " (h=" << height[mid]
                      << "), right=" << i << " (h=" << height[i] << ")\n";
            std::cout << "    width=" << width << ", bounded_height=" << bounded
                      << ", water=" << width * bounded << "\n";

            water += width * bounded;
        }

        st.push(i);
    }

    return water;
}

// ==============================================================================
// VISUALIZATION
// ==============================================================================
void visualize(const std::vector<int>& height, int maxH) {
    if (height.size() > 40 || maxH > 15) {
        std::cout << "(Too large to visualize)\n";
        return;
    }

    // Compute water levels
    int n = height.size();
    std::vector<int> waterLevel(n, 0);

    if (n >= 3) {
        std::vector<int> maxLeft(n), maxRight(n);
        maxLeft[0] = height[0];
        for (int i = 1; i < n; i++)
            maxLeft[i] = std::max(maxLeft[i-1], height[i]);
        maxRight[n-1] = height[n-1];
        for (int i = n-2; i >= 0; i--)
            maxRight[i] = std::max(maxRight[i+1], height[i]);
        for (int i = 0; i < n; i++)
            waterLevel[i] = std::min(maxLeft[i], maxRight[i]);
    }

    std::cout << "\n=== VISUALIZATION ===\n";

    // Print from top to bottom
    for (int h = maxH; h >= 1; h--) {
        std::cout << std::setw(2) << h << " ";
        for (int i = 0; i < n; i++) {
            if (height[i] >= h) {
                std::cout << "#";  // Bar
            } else if (waterLevel[i] >= h) {
                std::cout << "~";  // Water
            } else {
                std::cout << " ";  // Empty
            }
        }
        std::cout << "\n";
    }

    std::cout << "   ";
    for (int i = 0; i < n; i++) {
        std::cout << (i % 10);
    }
    std::cout << "\n";

    std::cout << "Legend: # = bar, ~ = water\n";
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

    std::cout << "=== TRAPPING RAIN WATER ===\n";
    std::cout << "Input: [";
    for (int i = 0; i < n; i++) {
        if (i > 0) std::cout << ", ";
        std::cout << height[i];
    }
    std::cout << "]\n";

    visualize(height, maxH);

    // Run all three approaches
    std::vector<int> copy1 = height, copy2 = height, copy3 = height;

    int result1 = trapDP(copy1);
    int result2 = trapTwoPointers(copy2);
    int result3 = trapStack(copy3);

    std::cout << "\n=== RESULTS ===\n";
    std::cout << "DP approach:          " << result1 << " units\n";
    std::cout << "Two pointers:         " << result2 << " units\n";
    std::cout << "Stack approach:       " << result3 << " units\n";

    return 0;
}
