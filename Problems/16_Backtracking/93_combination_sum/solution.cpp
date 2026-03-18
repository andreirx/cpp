/**
 * Combination Sum - Backtracking with Unbounded Selection
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Key difference from standard subsets: ELEMENTS CAN BE REUSED.
 *
 * In standard subsets:
 *   backtrack(i + 1, ...);  // Move past element i
 *
 * In combination sum:
 *   backtrack(i, ...);      // Can still use element i
 *
 * This single change enables unlimited reuse of each candidate.
 *
 * ============================================================================
 * ALGORITHM STRUCTURE
 * ============================================================================
 *
 * State:
 *   - start: Index to consider (prevents going back, avoids [3,2] when [2,3])
 *   - remaining: How much more we need to reach target
 *   - current: The combination being built
 *
 * Transitions:
 *   - For each candidate from 'start' onwards:
 *     - Include it, reduce remaining, recurse with SAME index (reuse allowed)
 *     - Exclude it (implicitly, by moving to next iteration)
 *
 * Base cases:
 *   - remaining == 0: Found valid combination
 *   - remaining < 0: Overshot, backtrack
 *
 * ============================================================================
 * PRUNING OPTIMIZATION
 * ============================================================================
 *
 * If candidates are sorted, once we find one too large, all subsequent
 * are also too large. Use 'break' instead of 'continue'.
 *
 * Without pruning: Check all candidates even when clearly impossible
 * With pruning: Skip remaining candidates once current is too big
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time:  O(N^(T/M)) where N=candidates, T=target, M=min candidate
 *        The tree depth is at most T/M (using smallest candidate each time)
 * Space: O(T/M) for recursion stack and current combination
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>  // std::sort

void printCombination(const std::vector<int>& combo) {
    std::cout << "[";
    for (size_t i = 0; i < combo.size(); ++i) {
        std::cout << combo[i];
        if (i < combo.size() - 1) std::cout << ",";
    }
    std::cout << "]";
}

/**
 * Backtracking with unbounded selection.
 *
 * Key parameters:
 *   - start: Prevents duplicates (can't go back to earlier candidates)
 *   - remaining: Tracks how much more we need
 *   - current: The combination being built
 */
void backtrack(int start,
               int remaining,
               std::vector<int>& current,
               const std::vector<int>& candidates,
               std::vector<std::vector<int>>& result,
               int depth) {

    std::string indent(depth * 2, ' ');

    /**
     * BASE CASE: Exact match found
     */
    if (remaining == 0) {
        std::cout << indent << "FOUND: ";
        printCombination(current);
        std::cout << " (sum = target)\n";
        result.push_back(current);
        return;
    }

    /**
     * BASE CASE: Overshot
     *
     * This can happen when remaining < 0.
     * With the optimization below (break when too big), this case
     * is often avoided, but it's good to have as safety.
     */
    if (remaining < 0) {
        std::cout << indent << "OVERSHOT: remaining=" << remaining << ", backtrack\n";
        return;
    }

    for (int i = start; i < static_cast<int>(candidates.size()); ++i) {
        /**
         * PRUNING OPTIMIZATION
         *
         * If candidates are sorted and current candidate exceeds remaining,
         * all subsequent candidates are also too large.
         *
         * Use 'break' (not 'continue') because array is sorted.
         */
        if (candidates[i] > remaining) {
            std::cout << indent << "PRUNE: candidates[" << i << "]=" << candidates[i]
                      << " > remaining=" << remaining << ", skip rest\n";
            break;
        }

        std::cout << indent << "Include candidates[" << i << "]=" << candidates[i]
                  << ", remaining: " << remaining << " -> " << (remaining - candidates[i]) << "\n";

        // Make choice
        current.push_back(candidates[i]);

        /**
         * RECURSIVE CALL: Pass 'i' (NOT i+1)
         *
         * This is the KEY difference from standard subsets.
         * By passing 'i', we allow the same candidate to be used again.
         *
         * Example: candidates=[2,3], target=4
         *   - backtrack(0, 4, []) -> include 2
         *   - backtrack(0, 2, [2]) -> include 2 again!
         *   - backtrack(0, 0, [2,2]) -> FOUND!
         */
        backtrack(i, remaining - candidates[i], current, candidates, result, depth + 1);

        // Undo choice
        current.pop_back();
        std::cout << indent << "Backtrack from " << candidates[i] << "\n";
    }
}

std::vector<std::vector<int>> combinationSum(std::vector<int>& candidates, int target) {
    std::vector<std::vector<int>> result;
    std::vector<int> current;

    /**
     * SORT FOR OPTIMIZATION
     *
     * Sorting enables early termination: once a candidate exceeds
     * remaining, all subsequent candidates do too.
     */
    std::sort(candidates.begin(), candidates.end());

    std::cout << "\n=== BACKTRACKING EXECUTION ===\n";
    std::cout << "Sorted candidates: ";
    printCombination(candidates);
    std::cout << "\n";
    std::cout << "Target: " << target << "\n\n";

    backtrack(0, target, current, candidates, result, 0);

    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  n\n";
        std::cerr << "  candidates[0] candidates[1] ... candidates[n-1]\n";
        std::cerr << "  target\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open " << argv[1] << "\n";
        return 1;
    }

    int n;
    fin >> n;

    std::vector<int> candidates(n);
    for (int i = 0; i < n; ++i) {
        fin >> candidates[i];
    }

    int target;
    fin >> target;

    std::cout << "=== COMBINATION SUM ===\n";
    std::cout << "Candidates: ";
    printCombination(candidates);
    std::cout << "\n";
    std::cout << "Target: " << target << "\n";

    std::vector<std::vector<int>> result = combinationSum(candidates, target);

    std::cout << "\n=== ALL COMBINATIONS ===\n";
    std::cout << "Count: " << result.size() << "\n";
    std::cout << "[\n";
    for (size_t i = 0; i < result.size(); ++i) {
        std::cout << "  ";
        printCombination(result[i]);

        // Verify sum
        int sum = 0;
        for (int x : result[i]) sum += x;
        std::cout << " (sum=" << sum << ")";

        if (i < result.size() - 1) std::cout << ",";
        std::cout << "\n";
    }
    std::cout << "]\n";

    return 0;
}
