/**
 * Daily Temperatures - Monotonic Stack
 *
 * ============================================================================
 * UNDER THE HOOD: std::stack Memory Layout
 * ============================================================================
 *
 * std::stack<int> using std::deque<int> as backing container.
 *
 * For this problem, stack stores INDICES (not values):
 *
 *   Why indices instead of values?
 *   - We need to compute DISTANCE: result[i] = j - i
 *   - Storing indices lets us: (1) look up temps[idx], (2) compute distance
 *   - Storing values would lose position information
 *
 *   Stack contents at some point:
 *   indices: [0, 2, 4]   <- stored in stack
 *   temps:   [73, 74, 75, 71, 69, 72, 76, 73]
 *   meaning: days 0, 2, 4 are "waiting" for a warmer day
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Problem: For each day i, find the first day j > i where temps[j] > temps[i]
 *
 * Naive O(n^2): For each i, scan forward until warmer day found.
 *
 * Key observation: If we're at day j and temps[j] > temps[i] for i < j,
 * then day j "answers the question" for all previous cooler days.
 *
 * Strategy:
 * - Maintain stack of days "waiting" for a warmer day
 * - When we find a warmer day, resolve all pending cooler days
 * - Stack naturally handles the "most recent first" resolution
 *
 * Visual example:
 *   temps = [73, 74, 75, 71, 69, 72, 76, 73]
 *
 *   Day 0 (73): No previous. Push 0.            Stack: [0]
 *   Day 1 (74): 74 > 73. Day 0 resolved!        Stack: [] -> [1]
 *   Day 2 (75): 75 > 74. Day 1 resolved!        Stack: [] -> [2]
 *   Day 3 (71): 71 < 75. Waiting.               Stack: [2, 3]
 *   Day 4 (69): 69 < 71. Waiting.               Stack: [2, 3, 4]
 *   Day 5 (72): 72 > 69, 72 > 71. Both resolved! Stack: [2] -> [2, 5]
 *   Day 6 (76): 76 > 72, 76 > 75. Both resolved! Stack: [] -> [6]
 *   Day 7 (73): 73 < 76. Waiting.               Stack: [6, 7]
 *
 * ============================================================================
 * MONOTONIC STACK INVARIANT
 * ============================================================================
 *
 * Invariant: Stack indices have DECREASING temperatures (from bottom to top)
 *
 *   Stack: [i1, i2, i3]  =>  temps[i1] >= temps[i2] >= temps[i3]
 *
 * Why decreasing?
 * - If temps[i2] > temps[i1], then i1 would have been resolved when we saw i2
 * - Only temperatures that couldn't be resolved remain in stack
 * - Each new day either: (1) resolves some waiting days, or (2) joins the wait
 *
 * Why this invariant gives correct answer:
 * - When day j resolves day i, j is the FIRST warmer day after i
 * - Any day between i and j must have been: (a) resolved already, or (b) colder
 * - The stack ordering ensures we process in correct temporal order
 *
 * ============================================================================
 * WHY O(n) DESPITE NESTED LOOPS?
 * ============================================================================
 *
 * Code structure:
 *   for (int i = 0; i < n; ++i) {          // Outer: O(n) iterations
 *       while (!stk.empty() && ...) {      // Inner: How many times total?
 *           stk.pop();
 *       }
 *       stk.push(i);
 *   }
 *
 * Amortized analysis:
 * - Each index is pushed EXACTLY ONCE (in outer loop)
 * - Each index is popped AT MOST ONCE (in while loop)
 * - Total pushes = n, Total pops <= n
 * - Total operations = O(n)
 *
 * The while loop may run many times for one i, but those elements are gone.
 * Across all iterations, while loop runs at most n times TOTAL.
 *
 * This is the classic "each element pushed/popped once" argument.
 *
 * ============================================================================
 * COMPLEXITY ANALYSIS
 * ============================================================================
 *
 * Time:  O(n) - Each element pushed and popped at most once (amortized O(1))
 * Space: O(n) - Stack can hold up to n elements (strictly decreasing sequence)
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <stack>

void printStack(std::stack<int>& stk, const std::vector<int>& temps) {
    // Print indices AND their temperatures for clarity
    std::stack<int> temp = stk;
    std::vector<int> indices;
    while (!temp.empty()) {
        indices.push_back(temp.top());
        temp.pop();
    }
    std::cout << "  Stack (indices): [";
    for (int i = indices.size() - 1; i >= 0; --i) {
        if (i < static_cast<int>(indices.size()) - 1) std::cout << ", ";
        std::cout << indices[i] << "(" << temps[indices[i]] << " deg)";
    }
    std::cout << "]\n";
}

std::vector<int> dailyTemperatures(std::vector<int>& temps) {
    int n = temps.size();
    std::vector<int> result(n, 0);  // Default 0 = no warmer day found

    // Stack stores INDICES of days waiting for a warmer day
    // Invariant: temps[stack[i]] >= temps[stack[i+1]] (decreasing from bottom)
    std::stack<int> stk;

    std::cout << "\n=== MONOTONIC STACK ALGORITHM ===\n";
    std::cout << "Stack maintains indices of unresolved (waiting) days\n";
    std::cout << "Pop when we find a warmer day\n\n";

    for (int i = 0; i < n; ++i) {
        std::cout << "Day " << i << ": " << temps[i] << " deg\n";

        // While current day is warmer than top of stack:
        // Resolve all waiting days that are colder
        //
        // Why while (not if)? One warm day can resolve MULTIPLE cooler days.
        // Example: After [75, 71, 69], seeing 72 resolves both 69 and 71.
        while (!stk.empty() && temps[i] > temps[stk.top()]) {
            int prevIdx = stk.top();
            stk.pop();

            // Distance = current day - waiting day
            result[prevIdx] = i - prevIdx;

            std::cout << "  " << temps[i] << " deg > " << temps[prevIdx] << " deg at day " << prevIdx << "\n";
            std::cout << "  -> Day " << prevIdx << " waits " << result[prevIdx] << " days\n";
        }

        // Current day now waits for its warmer day
        // If no warmer day ever comes, result[i] stays 0 (initialized value)
        stk.push(i);
        printStack(stk, temps);

        // Show result so far
        std::cout << "  Result: [";
        for (int j = 0; j < n; ++j) {
            if (j > 0) std::cout << ", ";
            std::cout << result[j];
        }
        std::cout << "]\n\n";
    }

    // Days remaining in stack have no warmer day
    // Their result[i] remains 0 (default value)

    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<int> temps(n);
    for (int i = 0; i < n; ++i) fin >> temps[i];

    std::cout << "=== DAILY TEMPERATURES ===\n";
    std::cout << "Temperatures: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << temps[i];
    std::cout << "]\n";
    std::cout << "Find: Days to wait for warmer temperature\n";

    auto result = dailyTemperatures(temps);

    std::cout << "=== RESULT ===\n";
    std::cout << "Wait days: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << result[i];
    std::cout << "]\n";

    return 0;
}
