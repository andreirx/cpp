/**
 * Permutations - Core Backtracking Template
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Building a permutation = filling n positions with n distinct elements.
 * At each position, we can place any element not yet used.
 *
 * This creates a DECISION TREE:
 *   - Each level = one position to fill
 *   - Each branch = one element choice
 *   - Each leaf = one complete permutation
 *
 * BACKTRACKING means: after exploring one branch, UNDO the choice and try
 * the next branch. This systematic exploration guarantees we find all solutions.
 *
 * ============================================================================
 * THE TEMPLATE (memorize this)
 * ============================================================================
 *
 *   void backtrack(state) {
 *       if (is_complete(state)) {
 *           record(state);
 *           return;
 *       }
 *       for (choice : available_choices) {
 *           make_choice(state, choice);
 *           backtrack(state);
 *           undo_choice(state, choice);   // THE BACKTRACK STEP
 *       }
 *   }
 *
 * ============================================================================
 * UNDER THE HOOD: RECURSION STACK
 * ============================================================================
 *
 * For nums = [1,2,3], the call stack grows and shrinks:
 *
 *   Call Stack:                Current State:
 *   ─────────────────────────────────────────
 *   backtrack([])              current=[], used=[F,F,F]
 *   └── backtrack([1])         current=[1], used=[T,F,F]
 *       └── backtrack([1,2])   current=[1,2], used=[T,T,F]
 *           └── backtrack([1,2,3]) → RECORD! then return
 *           (stack unwinds, undo choice 3)
 *       (stack unwinds, undo choice 2, try 3)
 *       └── backtrack([1,3])   current=[1,3], used=[T,F,T]
 *           └── backtrack([1,3,2]) → RECORD!
 *       ... and so on
 *
 * Stack depth = O(n), exactly the length of the permutation being built.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time:  O(n * n!) - n! permutations, O(n) to copy each to result
 * Space: O(n) - recursion depth + current vector (excluding output)
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

/**
 * Print a single permutation.
 */
void printPermutation(const std::vector<int>& perm) {
    std::cout << "[";
    for (size_t i = 0; i < perm.size(); ++i) {
        std::cout << perm[i];
        if (i < perm.size() - 1) std::cout << ",";
    }
    std::cout << "]";
}

/**
 * Print current state for visualization.
 */
void printState(const std::vector<int>& current,
                const std::vector<bool>& used,
                int depth) {
    // Indentation shows recursion depth
    std::string indent(depth * 2, ' ');

    std::cout << indent << "current=";
    printPermutation(current);

    std::cout << " used=[";
    for (size_t i = 0; i < used.size(); ++i) {
        std::cout << (used[i] ? "T" : "F");
        if (i < used.size() - 1) std::cout << ",";
    }
    std::cout << "]\n";
}

/**
 * Core backtracking function.
 *
 * Parameters:
 *   current - the permutation being built
 *   used    - tracks which elements are already in current
 *   nums    - original input array
 *   result  - accumulates all complete permutations
 *   depth   - recursion depth (for visualization)
 *
 * INVARIANT: current contains exactly the elements where used[i] == true
 */
void backtrack(std::vector<int>& current,
               std::vector<bool>& used,
               const std::vector<int>& nums,
               std::vector<std::vector<int>>& result,
               int depth) {

    std::string indent(depth * 2, ' ');

    /**
     * BASE CASE: Permutation complete
     *
     * When current has n elements, we've made n choices.
     * This is a complete permutation - record it.
     */
    if (current.size() == nums.size()) {
        std::cout << indent << "COMPLETE: ";
        printPermutation(current);
        std::cout << "\n";

        /**
         * IMPORTANT: Push a COPY of current.
         *
         * current is passed by reference and will change as we backtrack.
         * push_back makes a copy, so result stores the snapshot.
         */
        result.push_back(current);
        return;
    }

    /**
     * RECURSIVE CASE: Try each unused element
     *
     * For each element nums[i]:
     *   - If already used, skip it
     *   - Otherwise: use it, recurse, then UN-use it (backtrack)
     */
    for (size_t i = 0; i < nums.size(); ++i) {
        /**
         * PRUNING: Skip used elements
         *
         * This is the simplest form of pruning. More complex problems
         * add additional constraints here (e.g., N-Queens checks attacks).
         */
        if (used[i]) {
            continue;
        }

        std::cout << indent << "Choosing nums[" << i << "]=" << nums[i] << "\n";

        /**
         * MAKE CHOICE
         *
         * Mark element as used and add to current permutation.
         * These two operations must stay synchronized.
         */
        used[i] = true;
        current.push_back(nums[i]);

        printState(current, used, depth + 1);

        /**
         * RECURSE
         *
         * Now fill the next position. The recursive call will explore
         * all possibilities with this element fixed in position.
         */
        backtrack(current, used, nums, result, depth + 1);

        /**
         * UNDO CHOICE (BACKTRACK)
         *
         * This is the KEY step that makes backtracking work.
         * We restore state to BEFORE the choice, allowing the loop
         * to try the next element in the same position.
         *
         * Think of it as: "We've explored all permutations starting
         * with nums[i] at this position. Now let's try other elements."
         */
        current.pop_back();
        used[i] = false;

        std::cout << indent << "Backtracked from " << nums[i] << "\n";
    }
}

/**
 * Main entry point - sets up state and calls backtrack.
 */
std::vector<std::vector<int>> permute(std::vector<int>& nums) {
    std::vector<std::vector<int>> result;
    std::vector<int> current;
    std::vector<bool> used(nums.size(), false);

    std::cout << "\n=== BACKTRACKING EXECUTION ===\n\n";

    backtrack(current, used, nums, result, 0);

    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  n\n";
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

    std::cout << "=== PERMUTATIONS ===\n";
    std::cout << "Input: [";
    for (int i = 0; i < n; ++i) {
        std::cout << nums[i];
        if (i < n - 1) std::cout << ",";
    }
    std::cout << "]\n";
    std::cout << "Expected count: " << n << "! = ";
    int factorial = 1;
    for (int i = 2; i <= n; ++i) factorial *= i;
    std::cout << factorial << " permutations\n";

    std::vector<std::vector<int>> result = permute(nums);

    std::cout << "\n=== ALL PERMUTATIONS ===\n";
    std::cout << "Count: " << result.size() << "\n";
    std::cout << "[\n";
    for (size_t i = 0; i < result.size(); ++i) {
        std::cout << "  ";
        printPermutation(result[i]);
        if (i < result.size() - 1) std::cout << ",";
        std::cout << "\n";
    }
    std::cout << "]\n";

    return 0;
}
