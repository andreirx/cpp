/*******************************************************************************
 * MERGE INTERVALS
 * LeetCode 56 - Medium
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * After sorting by start time, overlapping intervals are ADJACENT.
 *
 * Why? If intervals A and B overlap, and A.start <= B.start (due to sort),
 * then no interval C with A.start < C.start < B.start can be non-overlapping
 * with A but overlapping with B.
 *
 * Proof by contradiction:
 * - If C doesn't overlap A: C.start > A.end
 * - If C overlaps B: C.start <= B.end, which contradicts C.start > A.end
 *   only if A.end >= B.start (but then A overlaps B directly)
 *
 * This adjacency property enables single-pass merging.
 *
 * ==============================================================================
 * UNDER THE HOOD: Why Sort by START not END
 * ==============================================================================
 *
 * SORT BY START:
 *   [1,3], [2,6], [8,10]
 *   - Process left to right
 *   - If current.start <= last.end, they overlap
 *   - Merge by extending last.end = max(last.end, current.end)
 *   - Simple and intuitive
 *
 * SORT BY END would require different logic:
 *   [1,3], [2,6], [8,10] becomes [1,3], [2,6], [8,10] (same in this case)
 *   - But merging becomes backwards: need to check if earlier intervals
 *     should merge with later ones
 *   - More complex, no benefit for merging problem
 *
 * SORT BY END is useful for:
 *   - Interval scheduling (maximize non-overlapping count)
 *   - Meeting rooms (when to free resources)
 *
 * ==============================================================================
 * ALGORITHM WALKTHROUGH
 * ==============================================================================
 *
 * Input:  [[1,3], [8,10], [2,6], [15,18]]
 *
 * Step 1: Sort by start time
 *         [[1,3], [2,6], [8,10], [15,18]]
 *
 * Step 2: Initialize result with first interval
 *         result = [[1,3]]
 *
 * Step 3: Process each remaining interval
 *
 *   [2,6]: current.start=2 <= last.end=3 -> OVERLAP
 *          Merge: last.end = max(3, 6) = 6
 *          result = [[1,6]]
 *
 *   [8,10]: current.start=8 > last.end=6 -> NO OVERLAP
 *           Add new interval
 *           result = [[1,6], [8,10]]
 *
 *   [15,18]: current.start=15 > last.end=10 -> NO OVERLAP
 *            Add new interval
 *            result = [[1,6], [8,10], [15,18]]
 *
 * ==============================================================================
 * OVERLAP DETECTION GEOMETRY
 * ==============================================================================
 *
 * Two intervals [a1,b1] and [a2,b2] where a1 <= a2 (sorted by start):
 *
 * OVERLAP:     a2 <= b1
 *              [a1----b1]
 *                  [a2----b2]
 *              ^   ^
 *              a2 is within [a1,b1]
 *
 * NO OVERLAP:  a2 > b1
 *              [a1----b1]
 *                        [a2----b2]
 *              ^         ^
 *              Gap between b1 and a2
 *
 * Edge case: a2 = b1 (touching intervals)
 * - [1,3] and [3,5] -> depends on problem definition
 * - Here: considered overlapping (a2 <= b1)
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * Time:  O(n log n) for sorting + O(n) for merging = O(n log n)
 * Space: O(n) for result array (O(1) if we can modify input)
 *
 * Note: Sorting dominates. The merge pass is linear.
 *
 * ==============================================================================
 * INTERVIEW PATTERNS
 * ==============================================================================
 * 1. Interval problems often start with sorting
 * 2. Sort by start for merging, by end for scheduling
 * 3. Maintain "last" or "current" merged interval
 * 4. Two-pointer style processing after sort
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

void printIntervals(const std::vector<std::vector<int>>& intervals) {
    std::cout << "[";
    for (size_t i = 0; i < intervals.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << "[" << intervals[i][0] << "," << intervals[i][1] << "]";
    }
    std::cout << "]";
}

std::vector<std::vector<int>> merge(std::vector<std::vector<int>>& intervals) {
    if (intervals.empty()) return {};

    // Sort by start time - brings overlapping intervals adjacent
    // std::sort uses introsort: O(n log n) guaranteed
    // Default comparison for vector<int> compares lexicographically
    // So [1,5] < [2,3] because 1 < 2
    std::sort(intervals.begin(), intervals.end());

    std::cout << "\n=== AFTER SORTING BY START ===\n";
    printIntervals(intervals);
    std::cout << "\n\n";

    std::vector<std::vector<int>> merged;

    // Initialize with first interval
    merged.push_back(intervals[0]);

    std::cout << "=== MERGING PROCESS ===\n";
    std::cout << "Start with: [" << intervals[0][0] << "," << intervals[0][1] << "]\n\n";

    for (size_t i = 1; i < intervals.size(); ++i) {
        // Get reference to last merged interval (for potential extension)
        std::vector<int>& last = merged.back();
        std::vector<int>& curr = intervals[i];

        std::cout << "Current interval: [" << curr[0] << "," << curr[1] << "]\n";
        std::cout << "  Last merged: [" << last[0] << "," << last[1] << "]\n";

        // OVERLAP CHECK: current.start <= last.end
        // Since sorted by start, we know curr[0] >= last[0]
        // So only need to check if curr starts before last ends
        if (curr[0] <= last[1]) {
            // Overlapping - extend last interval
            // Take max of ends because current might be contained in last
            // Example: last=[1,10], curr=[2,5] -> merged=[1,10] not [1,5]
            int newEnd = std::max(last[1], curr[1]);
            std::cout << "  Overlap! " << curr[0] << " <= " << last[1] << "\n";
            std::cout << "  Merge -> [" << last[0] << "," << newEnd << "]\n";
            last[1] = newEnd;
        } else {
            // No overlap - add new interval to result
            std::cout << "  No overlap: " << curr[0] << " > " << last[1] << "\n";
            std::cout << "  Add new interval\n";
            merged.push_back(curr);
        }

        std::cout << "  Merged list: ";
        printIntervals(merged);
        std::cout << "\n\n";
    }

    return merged;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { std::cerr << "Usage: " << argv[0] << " <input>\n"; return 1; }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;

    std::vector<std::vector<int>> intervals(n, std::vector<int>(2));
    for (int i = 0; i < n; ++i) {
        fin >> intervals[i][0] >> intervals[i][1];
    }

    std::cout << "=== MERGE INTERVALS ===\n";
    std::cout << "Input: ";
    printIntervals(intervals);
    std::cout << "\n";

    auto result = merge(intervals);

    std::cout << "=== RESULT ===\n";
    printIntervals(result);
    std::cout << "\n";

    return 0;
}
