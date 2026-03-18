/**
 * Combination Sum II - Bounded Selection Backtracking
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * Find all unique combinations where each element is used at most once.
 * Two challenges:
 *   1. Bounded selection: Each array element used at most once
 *   2. Duplicate elimination: Input may contain duplicates, output must not
 *
 * Solution:
 *   1. Sort array - groups duplicates together
 *   2. Use i+1 in recursion - prevents reusing same element
 *   3. Skip when i > start && arr[i] == arr[i-1] - prevents duplicate combos
 *
 * ============================================================================
 * UNDER THE HOOD: The Skip Logic
 * ============================================================================
 * Consider sorted array [1, 1, 2] and target 3:
 *
 * WITHOUT skip logic:
 *   Branch 1: Pick arr[0]=1, then pick arr[1]=1, then arr[2]=2 -> [1,1,2] X
 *   Branch 2: Pick arr[0]=1, then pick arr[2]=2 -> [1,2]
 *   Branch 3: Pick arr[1]=1, then pick arr[2]=2 -> [1,2]  DUPLICATE!
 *
 * WITH skip logic (i > start && arr[i] == arr[i-1]):
 *   At level 0: i=0 (first), explore [1,...]
 *               i=1, but i(1) > start(0) && arr[1]==arr[0], SKIP
 *   At level 1: i=1 is OK because start=1, so i > start is false
 *               This allows [1,1,2] from first branch
 *
 * The key insight: "i > start" means "not the first choice at THIS level"
 * We allow duplicates WITHIN a branch (going deeper)
 * We disallow duplicates AT the same level (trying alternatives)
 *
 * ============================================================================
 * UNDER THE HOOD: Backtracking State Management
 * ============================================================================
 * The path vector is modified in place:
 *   push_back() -> explore -> pop_back()
 *
 * This is O(1) per operation vs O(n) for creating new vectors.
 * The pattern is called "choose-explore-unchoose" or "backtracking template".
 *
 * Stack frame at each recursion level:
 *   - start index (what to try next)
 *   - remaining target (what we still need)
 *   - implicit: current path state (shared across all frames)
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(2^n) worst case - each element included or not
 *       With pruning: Often much better in practice
 *
 * Space: O(n) recursion depth + O(n) path storage
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <sstream>

// Global for visualization
int recursionDepth = 0;

/**
 * backtrack - Core recursive function
 *
 * @param candidates Sorted array of candidate numbers
 * @param start      Index to start considering (avoids reusing earlier elements)
 * @param remaining  Target sum still needed
 * @param path       Current combination being built
 * @param result     Accumulator for valid combinations
 *
 * HOW IT WORKS:
 * 1. Base case: remaining == 0 means we found a valid combination
 * 2. For each candidate from 'start' onwards:
 *    - Skip if duplicate at same level
 *    - Prune if candidate > remaining (sorted array optimization)
 *    - Include candidate, recurse with i+1, then backtrack
 */
void backtrack(const std::vector<int>& candidates, int start, int remaining,
               std::vector<int>& path, std::vector<std::vector<int>>& result) {

    std::string indent(recursionDepth * 2, ' ');

    // BASE CASE: Found a valid combination
    if (remaining == 0) {
        std::cout << indent << "SUCCESS! Found combination: [";
        for (size_t i = 0; i < path.size(); ++i) {
            if (i > 0) std::cout << ",";
            std::cout << path[i];
        }
        std::cout << "]\n";
        result.push_back(path);
        return;
    }

    std::cout << indent << "Exploring from index " << start
              << ", need " << remaining << ", path=[";
    for (size_t i = 0; i < path.size(); ++i) {
        if (i > 0) std::cout << ",";
        std::cout << path[i];
    }
    std::cout << "]\n";

    for (int i = start; i < static_cast<int>(candidates.size()); ++i) {

        // DUPLICATE SKIP: Same value at same recursion level
        // i > start means "not the first candidate we're trying at this level"
        // This prevents [1a,2] and [1b,2] when both 1s are identical
        if (i > start && candidates[i] == candidates[i - 1]) {
            std::cout << indent << "  Skip index " << i << " (duplicate of "
                      << (i-1) << " at same level)\n";
            continue;
        }

        // PRUNING: Array is sorted, so if current > remaining, all later are too
        // This is a significant optimization - break, not continue
        if (candidates[i] > remaining) {
            std::cout << indent << "  Pruning at index " << i << " ("
                      << candidates[i] << " > " << remaining << ")\n";
            break;  // Not continue! All subsequent are larger.
        }

        std::cout << indent << "  Try index " << i << " (value "
                  << candidates[i] << ")\n";

        // CHOOSE: Add current candidate to path
        path.push_back(candidates[i]);

        recursionDepth++;

        // EXPLORE: Recurse with i+1 (not i!) to prevent reusing same element
        // Subtracting from remaining tracks how much more we need
        backtrack(candidates, i + 1, remaining - candidates[i], path, result);

        recursionDepth--;

        // UNCHOOSE: Remove current candidate (backtrack)
        path.pop_back();
        std::cout << indent << "  Backtrack from index " << i << "\n";
    }
}

/**
 * combinationSum2 - Main algorithm entry point
 *
 * @param candidates Array of candidate numbers (may have duplicates)
 * @param target     Target sum to achieve
 * @return All unique combinations that sum to target
 */
std::vector<std::vector<int>> combinationSum2(std::vector<int> candidates, int target) {
    std::vector<std::vector<int>> result;
    std::vector<int> path;

    // CRITICAL: Sort to enable duplicate detection and pruning
    // After sorting: duplicates are adjacent, larger values are at end
    std::sort(candidates.begin(), candidates.end());

    std::cout << "Sorted candidates: [";
    for (size_t i = 0; i < candidates.size(); ++i) {
        if (i > 0) std::cout << ",";
        std::cout << candidates[i];
    }
    std::cout << "]\n\n";

    backtrack(candidates, 0, target, path, result);

    return result;
}

/**
 * main - File I/O and orchestration
 *
 * Input format:
 *   Line 1: target
 *   Line 2: space-separated candidates
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format: target\\n candidates (space-separated)\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int target;
    fin >> target;
    fin.ignore();  // Skip newline

    std::vector<int> candidates;
    std::string line;
    std::getline(fin, line);
    std::istringstream iss(line);
    int num;
    while (iss >> num) {
        candidates.push_back(num);
    }

    std::cout << "=== COMBINATION SUM II ===\n";
    std::cout << "Target: " << target << "\n";
    std::cout << "Candidates: [";
    for (size_t i = 0; i < candidates.size(); ++i) {
        if (i > 0) std::cout << ",";
        std::cout << candidates[i];
    }
    std::cout << "]\n\n";

    auto result = combinationSum2(candidates, target);

    std::cout << "\n=== FINAL RESULT ===\n";
    std::cout << "Found " << result.size() << " combination(s):\n";
    for (const auto& combo : result) {
        std::cout << "[";
        for (size_t i = 0; i < combo.size(); ++i) {
            if (i > 0) std::cout << ",";
            std::cout << combo[i];
        }
        std::cout << "]\n";
    }

    return 0;
}
