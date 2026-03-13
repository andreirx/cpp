/**
 * Largest Rectangle in Histogram - Monotonic Stack (Hard)
 *
 * ============================================================================
 * UNDER THE HOOD: std::stack Memory Layout
 * ============================================================================
 *
 * std::stack<int> using std::deque<int> as backing container.
 *
 * For histogram, stack stores INDICES (positions of bars):
 *
 *   heights = [2, 1, 5, 6, 2, 3]
 *
 *   Stack might contain: [1, 2, 3] meaning bars at indices 1, 2, 3
 *   Invariant: heights[1] < heights[2] < heights[3] (INCREASING)
 *
 * Why indices?
 *   - Need to compute WIDTH of rectangle: width = right_boundary - left_boundary
 *   - Left boundary = stack element below current (or -1 if stack empty)
 *   - Right boundary = current index i
 *   - Width = i - left_boundary - 1
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * For each bar, we need:
 *   1. How far LEFT can this bar extend? (until shorter bar or boundary)
 *   2. How far RIGHT can this bar extend? (until shorter bar or boundary)
 *
 *   Area with bar j as the smallest = heights[j] * (right[j] - left[j] + 1)
 *
 * Key observation: When we see a bar shorter than the previous one,
 * the previous bar can no longer extend right - its right boundary is NOW.
 *
 * Monotonic increasing stack tracks bars that can still extend right.
 * When we pop (due to shorter bar), we've found the right boundary.
 * The element below in stack is the left boundary.
 *
 * ============================================================================
 * MONOTONIC STACK INVARIANT
 * ============================================================================
 *
 * Invariant: Heights at stack indices are STRICTLY INCREASING (bottom to top)
 *
 *   Stack: [i1, i2, i3]  =>  heights[i1] < heights[i2] < heights[i3]
 *
 * Why increasing (opposite of Daily Temperatures)?
 *   - Daily Temps: Looking for NEXT GREATER element
 *   - Histogram: Looking for NEXT SMALLER element (determines right boundary)
 *
 * When we pop index j at position i:
 *   - Right boundary: i (first position where bar is shorter)
 *   - Left boundary: stack.top() after popping j (first shorter bar to left)
 *   - If stack empty after popping: left boundary is -1 (bar extends to start)
 *
 * ============================================================================
 * WIDTH CALCULATION (Critical Detail)
 * ============================================================================
 *
 * After popping bar at index j when at position i:
 *
 *   Case 1: Stack is empty after popping
 *     Width = i
 *     The bar at j extends all the way to the left edge (index 0)
 *
 *     Example: heights = [3, 2, 1], processing i=2 (height=1)
 *     After popping index 1 (height=2), stack has only index 0
 *     After popping index 0 (height=3), stack empty
 *     Bar at index 0 with height 3 has width = 1 (just itself)
 *     No wait - let's trace more carefully...
 *
 *   Case 2: Stack is NOT empty after popping
 *     Width = i - stack.top() - 1
 *
 *     Why -1? The bar extends from (stack.top() + 1) to (i - 1)
 *     stack.top() is the first shorter bar on the LEFT
 *     i is the first shorter bar on the RIGHT
 *     The bar doesn't include either boundary
 *
 *   Visual example:
 *     heights:  [1, 5, 6, 2]
 *               0  1  2  3
 *
 *     At i=3 (height=2), stack=[0,1,2]
 *     Pop index 2 (height=6): right=3, left=stack.top()=1, width=3-1-1=1
 *     Pop index 1 (height=5): right=3, left=stack.top()=0, width=3-0-1=2
 *
 *     Bar at index 1 (height=5) extends from index 1 to 2: width=2. Correct!
 *
 * ============================================================================
 * SENTINEL VALUE TRICK
 * ============================================================================
 *
 * Code processes i from 0 to n (inclusive), using h=0 at i=n.
 * This "virtual bar of height 0" at the end forces all remaining bars to pop.
 *
 * Without sentinel: Need separate cleanup loop after main loop.
 * With sentinel: Single unified loop handles everything.
 *
 * Alternative: Push -1 at start (sentinel for left boundary).
 * Common pattern: Add sentinels on both ends to simplify boundary cases.
 *
 * ============================================================================
 * WHY O(n) DESPITE NESTED LOOPS?
 * ============================================================================
 *
 * Same amortized analysis as Daily Temperatures:
 * - Each index pushed at most ONCE (in main loop body)
 * - Each index popped at most ONCE (in while loop)
 * - Total operations: O(n) pushes + O(n) pops = O(n)
 *
 * The while loop may pop multiple elements for one i, but those elements
 * are permanently removed. Across all iterations, at most n pops total.
 *
 * ============================================================================
 * COMPLEXITY ANALYSIS
 * ============================================================================
 *
 * Time:  O(n) - Each bar pushed once, popped once (amortized O(1) per bar)
 * Space: O(n) - Stack can hold up to n elements (strictly increasing heights)
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <stack>
#include <algorithm>

void printStack(std::stack<int>& stk, const std::vector<int>& heights) {
    std::stack<int> temp = stk;
    std::vector<int> v;
    while (!temp.empty()) {
        v.push_back(temp.top());
        temp.pop();
    }
    std::cout << "  Stack (indices): [";
    for (int i = v.size() - 1; i >= 0; --i) {
        if (i < static_cast<int>(v.size()) - 1) std::cout << ", ";
        std::cout << v[i] << "(h=" << heights[v[i]] << ")";
    }
    std::cout << "]\n";
}

int largestRectangleArea(std::vector<int>& heights) {
    // Stack stores INDICES of bars with increasing heights
    // Invariant: heights[stack[i]] < heights[stack[i+1]]
    std::stack<int> stk;
    int maxArea = 0;
    int n = heights.size();

    std::cout << "\n=== MONOTONIC STACK APPROACH ===\n";
    std::cout << "Maintain increasing stack of heights\n";
    std::cout << "When we see smaller height, pop and calculate\n\n";

    // Process indices 0 to n, where index n has "virtual height 0"
    // This sentinel ensures all remaining bars get processed
    for (int i = 0; i <= n; ++i) {
        // At i=n, use height 0 to flush all remaining bars from stack
        int h = (i == n) ? 0 : heights[i];

        std::cout << "Index " << i << " (height=" << h << "):\n";

        // Pop all bars taller than current height
        // These bars have found their RIGHT BOUNDARY at position i
        while (!stk.empty() && heights[stk.top()] > h) {
            // Pop the bar we're calculating area for
            int height = heights[stk.top()];
            stk.pop();

            // Calculate width:
            // - Right boundary: i (exclusive, bar can't extend here)
            // - Left boundary: stk.top() (exclusive) or -1 if stack empty
            int width;
            if (stk.empty()) {
                // Bar extends from index 0 to index i-1
                // Left boundary is "virtual index -1"
                width = i;
            } else {
                // Bar extends from (stk.top() + 1) to (i - 1)
                // Both stack.top() and i are shorter bars (boundaries)
                width = i - stk.top() - 1;
            }

            int area = height * width;
            std::cout << "  Pop: height=" << height << ", width=" << width << ", area=" << area;

            if (area > maxArea) {
                maxArea = area;
                std::cout << " * NEW MAX!";
            }
            std::cout << "\n";
        }

        // Push current index (if not sentinel)
        // This bar now waits to find its right boundary
        if (i < n) {
            stk.push(i);
            printStack(stk, heights);
        }
        std::cout << "\n";
    }

    return maxArea;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<int> heights(n);
    for (int i = 0; i < n; ++i) fin >> heights[i];

    std::cout << "=== LARGEST RECTANGLE IN HISTOGRAM ===\n";
    std::cout << "Heights: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << heights[i];
    std::cout << "]\n";

    // Visual histogram
    int maxH = *std::max_element(heights.begin(), heights.end());
    std::cout << "\nHistogram:\n";
    for (int h = maxH; h >= 1; --h) {
        std::cout << "  ";
        for (int i = 0; i < n; ++i) {
            std::cout << (heights[i] >= h ? "# " : "  ");
        }
        std::cout << "\n";
    }
    std::cout << "  ";
    for (int i = 0; i < n; ++i) std::cout << i << " ";
    std::cout << "\n";

    int result = largestRectangleArea(heights);

    std::cout << "=== RESULT ===\n";
    std::cout << "Largest rectangle area: " << result << "\n";

    return 0;
}
