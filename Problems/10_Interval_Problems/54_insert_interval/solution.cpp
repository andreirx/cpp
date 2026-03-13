/*******************************************************************************
 * INSERT INTERVAL
 * LeetCode 57 - Medium
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * The problem naturally divides into THREE PHASES:
 *
 * Phase 1: Intervals that END BEFORE new interval starts
 *          [---]  [---]  |  [newInterval]
 *          These go directly to result, unchanged.
 *
 * Phase 2: Intervals that OVERLAP with new interval
 *          Merge all overlapping intervals into one.
 *          Overlap condition: interval.start <= newInterval.end
 *
 * Phase 3: Intervals that START AFTER new interval ends
 *          [newInterval]  |  [---]  [---]
 *          These go directly to result, unchanged.
 *
 * ==============================================================================
 * UNDER THE HOOD: Overlap Geometry
 * ==============================================================================
 *
 * Given sorted intervals and newInterval = [newStart, newEnd]:
 *
 * BEFORE (no overlap):
 *   interval.end < newStart
 *   [interval]     [new]
 *            ^  <  ^
 *           end   start
 *
 * OVERLAP:
 *   interval.end >= newStart AND interval.start <= newEnd
 *   Various configurations:
 *
 *   [interval]          [new]        [result]
 *   [----]              [-------]
 *       [-------]   ->        [---]   -> [--------]
 *   [---------------]
 *
 * AFTER (no overlap):
 *   interval.start > newEnd
 *   [new]     [interval]
 *       ^  <  ^
 *      end   start
 *
 * ==============================================================================
 * ALGORITHM WALKTHROUGH
 * ==============================================================================
 *
 * Input: intervals = [[1,2],[3,5],[6,7],[8,10]], newInterval = [4,8]
 *
 * Phase 1: Add intervals ending before newInterval starts (< 4)
 *   [1,2]: end=2 < 4 -> add to result
 *   result = [[1,2]]
 *
 * Phase 2: Merge overlapping intervals (start <= 8)
 *   [3,5]: start=3 <= 8 -> overlap, merge
 *          merged = [min(3,4), max(5,8)] = [3,8]
 *   [6,7]: start=6 <= 8 -> overlap, merge
 *          merged = [min(3,6), max(8,7)] = [3,8]
 *   [8,10]: start=8 <= 8 -> overlap, merge
 *           merged = [min(3,8), max(8,10)] = [3,10]
 *   Add merged interval
 *   result = [[1,2], [3,10]]
 *
 * Phase 3: Add remaining intervals
 *   None remaining
 *   result = [[1,2], [3,10]]
 *
 * ==============================================================================
 * WHY THREE PHASES WORK
 * ==============================================================================
 *
 * The input is ALREADY SORTED by start time.
 *
 * Phase 1: We're looking for intervals.end < newInterval.start
 *          Once we find one where interval.end >= newInterval.start,
 *          ALL subsequent intervals will also satisfy this (sorted)
 *          -> Phase 1 is done, move to Phase 2
 *
 * Phase 2: We're looking for interval.start <= newInterval.end
 *          Once we find one where interval.start > newInterval.end,
 *          ALL subsequent intervals will also satisfy this (sorted)
 *          -> Phase 2 is done, move to Phase 3
 *
 * Phase 3: No more overlaps possible, just add remaining intervals.
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * Time:  O(n) - single pass through intervals
 * Space: O(n) - for result array
 *
 * Note: No sorting needed because input is pre-sorted.
 *
 * ==============================================================================
 * EDGE CASES
 * ==============================================================================
 * 1. newInterval comes before all intervals
 *    -> Phase 1 empty, Phase 2 just newInterval, Phase 3 all intervals
 *
 * 2. newInterval comes after all intervals
 *    -> Phase 1 all intervals, Phase 2 just newInterval, Phase 3 empty
 *
 * 3. newInterval overlaps all intervals
 *    -> Phase 1 empty, Phase 2 one big merge, Phase 3 empty
 *
 * 4. Empty input
 *    -> Return [newInterval]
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

std::vector<std::vector<int>> insert(std::vector<std::vector<int>>& intervals,
                                      std::vector<int>& newInterval) {
    std::vector<std::vector<int>> result;
    int i = 0, n = intervals.size();

    std::cout << "\n=== INSERT INTERVAL ALGORITHM ===\n";
    std::cout << "Three phases: before, merge, after\n\n";

    // -------------------------------------------------------------------------
    // PHASE 1: Add all intervals that END BEFORE newInterval starts
    // Condition: interval.end < newInterval.start
    // These intervals cannot overlap with newInterval
    // -------------------------------------------------------------------------
    std::cout << "Phase 1: Intervals ending before new starts\n";
    while (i < n && intervals[i][1] < newInterval[0]) {
        std::cout << "  [" << intervals[i][0] << "," << intervals[i][1] << "] ends at "
                  << intervals[i][1] << " < " << newInterval[0] << " -> add to result\n";
        result.push_back(intervals[i]);
        i++;
    }
    if (i == 0 || (i > 0 && intervals[i-1][1] < newInterval[0])) {
        std::cout << "  No more intervals before new interval\n";
    }

    // -------------------------------------------------------------------------
    // PHASE 2: Merge all overlapping intervals with newInterval
    // Overlap condition: interval.start <= newInterval.end
    //
    // Note: At this point, we know intervals[i].end >= newInterval.start
    // (otherwise Phase 1 would have consumed it)
    // So if interval.start <= newInterval.end, we have true overlap
    // -------------------------------------------------------------------------
    std::cout << "\nPhase 2: Merge overlapping intervals\n";

    // Start with newInterval, then extend by merging
    std::vector<int> merged = newInterval;

    while (i < n && intervals[i][0] <= newInterval[1]) {
        std::cout << "  [" << intervals[i][0] << "," << intervals[i][1] << "] overlaps\n";

        // Extend merged interval in both directions
        // Take minimum of starts (interval might start before newInterval)
        // Take maximum of ends (interval might end after newInterval)
        merged[0] = std::min(merged[0], intervals[i][0]);
        merged[1] = std::max(merged[1], intervals[i][1]);

        std::cout << "  Merged interval: [" << merged[0] << "," << merged[1] << "]\n";
        i++;
    }

    result.push_back(merged);
    std::cout << "  Add merged: [" << merged[0] << "," << merged[1] << "]\n";

    // -------------------------------------------------------------------------
    // PHASE 3: Add all remaining intervals (start after newInterval ends)
    // These intervals cannot overlap with newInterval
    // -------------------------------------------------------------------------
    std::cout << "\nPhase 3: Remaining intervals (starting after new ends)\n";
    while (i < n) {
        std::cout << "  Add [" << intervals[i][0] << "," << intervals[i][1] << "]\n";
        result.push_back(intervals[i]);
        i++;
    }

    return result;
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

    std::vector<int> newInterval(2);
    fin >> newInterval[0] >> newInterval[1];

    std::cout << "=== INSERT INTERVAL ===\n";
    std::cout << "Intervals: ";
    printIntervals(intervals);
    std::cout << "\n";
    std::cout << "New interval: [" << newInterval[0] << "," << newInterval[1] << "]\n";

    auto result = insert(intervals, newInterval);

    std::cout << "\n=== RESULT ===\n";
    printIntervals(result);
    std::cout << "\n";

    return 0;
}
