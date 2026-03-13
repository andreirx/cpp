/*******************************************************************************
 * NON-OVERLAPPING INTERVALS (Minimum Removals)
 * LeetCode 435 - Medium
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * This is the INTERVAL SCHEDULING MAXIMIZATION problem in disguise.
 *
 * Minimum removals = Total intervals - Maximum non-overlapping intervals
 *
 * GREEDY STRATEGY: Always keep the interval that ENDS EARLIEST.
 *
 * Why? An interval that ends earlier leaves MORE ROOM for subsequent intervals.
 * This is optimal because we're not "wasting" time that could accommodate
 * another interval.
 *
 * ==============================================================================
 * UNDER THE HOOD: Why Sort by END (not START)
 * ==============================================================================
 *
 * Consider: [[1,100], [2,3], [3,4]]
 *
 * SORT BY START: [[1,100], [2,3], [3,4]]
 *   Keep [1,100] (first one)
 *   [2,3] overlaps (2 < 100) -> remove
 *   [3,4] overlaps (3 < 100) -> remove
 *   Result: keep 1, remove 2  <- WRONG! We could keep [2,3] and [3,4]
 *
 * SORT BY END: [[2,3], [3,4], [1,100]]
 *   Keep [2,3] (ends earliest at 3)
 *   [3,4]: start=3 >= lastEnd=3 -> no overlap, keep
 *   [1,100]: start=1 < lastEnd=4 -> overlap, remove
 *   Result: keep 2, remove 1  <- CORRECT!
 *
 * THE GREEDY CHOICE:
 * - Among overlapping intervals, keep the one ending earliest
 * - Since we sorted by end, the first one always ends earliest
 * - So we keep each interval unless it overlaps with the previous kept one
 *
 * ==============================================================================
 * PROOF OF CORRECTNESS (Exchange Argument)
 * ==============================================================================
 *
 * Claim: Greedy produces maximum non-overlapping set.
 *
 * Proof: Let G = greedy solution, O = optimal solution.
 * Suppose O differs from G at position k (first difference).
 *
 * G chose interval g_k, O chose o_k, and g_k != o_k.
 * Since greedy chose g_k, we know g_k.end <= o_k.end
 * (because we sorted by end and g_k was available).
 *
 * Exchange: Replace o_k with g_k in O.
 * - g_k doesn't overlap with o_{k-1} (greedy verified this)
 * - g_k.end <= o_k.end, so g_k doesn't create new overlaps with o_{k+1}
 * - New solution is still valid and has same size
 *
 * Repeat until O = G. Therefore G is optimal.
 *
 * ==============================================================================
 * ALGORITHM WALKTHROUGH
 * ==============================================================================
 *
 * Input: [[1,2], [2,3], [3,4], [1,3]]
 *
 * Step 1: Sort by end time
 *         [[1,2], [2,3], [1,3], [3,4]]
 *
 * Step 2: Greedy selection
 *   Keep [1,2], lastEnd = 2
 *   [2,3]: start=2 >= lastEnd=2 -> KEEP, lastEnd = 3
 *   [1,3]: start=1 < lastEnd=3 -> REMOVE (overlaps)
 *   [3,4]: start=3 >= lastEnd=3 -> KEEP, lastEnd = 4
 *
 * Result: Removed 1 interval
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * Time:  O(n log n) for sorting + O(n) for greedy pass = O(n log n)
 * Space: O(1) if we can sort in place, O(log n) for sort stack
 *
 * ==============================================================================
 * INTERVIEW VARIATIONS
 * ==============================================================================
 * 1. "Maximum non-overlapping intervals" - same algorithm, return count instead
 * 2. "Activity selection" - identical problem with different story
 * 3. "Meeting room scheduling" - how many meetings can one person attend
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

int eraseOverlapIntervals(std::vector<std::vector<int>>& intervals) {
    if (intervals.empty()) return 0;

    // -------------------------------------------------------------------------
    // KEY: Sort by END time, not start time
    // This enables greedy: "keep interval with earliest end"
    // -------------------------------------------------------------------------
    // C++14 allows generic lambdas: [](const auto& a, const auto& b)
    // C++11 requires explicit types:
    std::sort(intervals.begin(), intervals.end(),
              [](const std::vector<int>& a, const std::vector<int>& b) {
                  return a[1] < b[1];
              });

    std::cout << "\n=== GREEDY APPROACH ===\n";
    std::cout << "Sort by end time, keep earliest ending intervals\n";
    std::cout << "\nSorted intervals:\n";
    for (const auto& i : intervals) {
        std::cout << "  [" << i[0] << ", " << i[1] << "]\n";
    }
    std::cout << "\n";

    int removals = 0;

    // Track end time of last kept interval
    int lastEnd = intervals[0][1];

    std::cout << "Keep: [" << intervals[0][0] << ", " << intervals[0][1] << "] (first)\n";

    for (size_t i = 1; i < intervals.size(); ++i) {
        int start = intervals[i][0];
        int end = intervals[i][1];

        std::cout << "\nInterval [" << start << ", " << end << "]: ";

        // NO OVERLAP: current starts at or after last ends
        // Intervals are [inclusive, exclusive) in standard interpretation
        // If start >= lastEnd, no overlap
        if (start >= lastEnd) {
            std::cout << "start " << start << " >= lastEnd " << lastEnd << " -> KEEP\n";
            lastEnd = end;
        } else {
            // OVERLAP: current starts before last ends
            // Remove current interval (we already committed to keeping previous)
            // Why remove current instead of previous?
            // Because previous ends earlier (we sorted by end)
            // Keeping earlier-ending interval is always better or equal
            std::cout << "start " << start << " < lastEnd " << lastEnd << " -> REMOVE\n";
            removals++;
        }
    }

    return removals;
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

    std::cout << "=== NON-OVERLAPPING INTERVALS ===\n";
    std::cout << "Original intervals:\n";
    for (const auto& i : intervals) {
        std::cout << "  [" << i[0] << ", " << i[1] << "]\n";
    }

    int result = eraseOverlapIntervals(intervals);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Minimum removals: " << result << "\n";

    return 0;
}
