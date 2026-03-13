/*******************************************************************************
 * PROBLEM 69: Range Module
 *
 * CORE INSIGHT:
 * Track disjoint intervals and support add/remove/query operations. Use an
 * ORDERED MAP (std::map) to store intervals sorted by start point, enabling
 * efficient interval merging with O(log n) lookups and O(k) merges.
 *
 * THE DATA STRUCTURE:
 * std::map<int, int> intervals  // start -> end
 *
 * Map is ordered by key (start), so we can find overlapping intervals quickly.
 * Intervals are half-open: [start, end) means start is included, end is not.
 *
 * INTERVAL MERGE ALGORITHM (addRange):
 *
 * To add [left, right):
 * 1. Find intervals that might overlap using upper_bound(left)
 * 2. Check previous interval: If it extends to left, merge
 * 3. Walk forward, merging all intervals that start <= right
 * 4. Final interval: [min of all starts, max of all ends]
 *
 * Example: Current = {[1,3), [5,8), [10,15)}
 *   addRange(2, 12):
 *   - [1,3) overlaps (3 >= 2): merge -> [1, 3)
 *   - [5,8) overlaps (5 <= 12): merge -> [1, 8)
 *   - [10,15) overlaps (10 <= 12): merge -> [1, 15)
 *   Result: {[1,15)}
 *
 * UNDER THE HOOD - Why upper_bound:
 * upper_bound(left) returns first interval with start > left.
 * The previous interval (if exists) might contain or touch left.
 *
 * If prev->second >= left, then prev overlaps or touches [left, right).
 *   Example: prev = [1, 5), left = 4. Since 5 >= 4, they overlap.
 *
 * INTERVAL REMOVAL ALGORITHM (removeRange):
 *
 * To remove [left, right):
 * 1. Find intervals that might overlap
 * 2. For each overlapping interval [a, b):
 *    - Keep [a, left) if a < left (left part survives)
 *    - Keep [right, b) if b > right (right part survives)
 * 3. Delete the original interval
 *
 * Example: Current = {[1, 15)}
 *   removeRange(5, 10):
 *   - [1, 15) overlaps: split into [1, 5) and [10, 15)
 *   Result: {[1,5), [10,15)}
 *
 * QUERY ALGORITHM (queryRange):
 *
 * To check if [left, right) is fully covered:
 * 1. Find the interval that could contain left: upper_bound(left), then prev
 * 2. Check if prev->end >= right
 * 3. That single interval must cover the entire query range
 *
 * WHY std::map (ORDERED MAP):
 * - Keys sorted: Can find overlapping intervals with binary search O(log n)
 * - Insert/erase: O(log n)
 * - Iteration over range: O(k) where k = intervals to merge
 * - Unordered map would require O(n) scan to find overlaps
 *
 * COMPLEXITY:
 * - addRange: O(log n + k) where k = intervals merged
 * - removeRange: O(log n + k) where k = intervals affected
 * - queryRange: O(log n)
 * - Space: O(n) where n = number of disjoint intervals
 *
 * INVARIANTS MAINTAINED:
 * 1. All intervals are disjoint (no overlaps)
 * 2. All intervals are maximal (adjacent intervals are merged)
 * 3. Map is sorted by start point
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <algorithm>

class RangeModule {
    // Ordered map: start -> end
    // Intervals are half-open: [start, end)
    std::map<int, int> intervals;

public:
    RangeModule() {
        std::cout << "Created RangeModule\n\n";
    }

    void addRange(int left, int right) {
        std::cout << "ADD_RANGE(" << left << ", " << right << ")\n";

        // Find first interval with start > left
        auto it = intervals.upper_bound(left);

        // Check previous interval for overlap/touch
        // If prev ends at or after left, they connect
        if (it != intervals.begin()) {
            auto prev = std::prev(it);
            if (prev->second >= left) {
                std::cout << "  Merging with previous [" << prev->first << ", " << prev->second << ")\n";
                left = prev->first;
                right = std::max(right, prev->second);
                intervals.erase(prev);
            }
        }

        // Merge with overlapping intervals to the right
        // Any interval with start <= right overlaps
        while (it != intervals.end() && it->first <= right) {
            std::cout << "  Merging with [" << it->first << ", " << it->second << ")\n";
            right = std::max(right, it->second);
            it = intervals.erase(it);  // Returns next iterator
        }

        intervals[left] = right;
        std::cout << "  Inserted [" << left << ", " << right << ")\n";
        printState();
    }

    bool queryRange(int left, int right) {
        std::cout << "QUERY_RANGE(" << left << ", " << right << ")\n";

        // Find first interval with start > left
        auto it = intervals.upper_bound(left);

        if (it == intervals.begin()) {
            // No interval starts at or before left
            std::cout << "  No interval starts <= " << left << " -> false\n\n";
            return false;
        }

        // Check if previous interval covers [left, right)
        auto prev = std::prev(it);
        bool result = prev->second >= right;
        std::cout << "  Checking [" << prev->first << ", " << prev->second << ")\n";
        std::cout << "  Covers [" << left << ", " << right << ")? " << (result ? "true" : "false") << "\n\n";
        return result;
    }

    void removeRange(int left, int right) {
        std::cout << "REMOVE_RANGE(" << left << ", " << right << ")\n";

        auto it = intervals.upper_bound(left);

        // Handle previous interval
        if (it != intervals.begin()) {
            auto prev = std::prev(it);
            if (prev->second > left) {
                int originalEnd = prev->second;
                std::cout << "  Trimming [" << prev->first << ", " << originalEnd << ") to [" << prev->first << ", " << left << ")\n";
                prev->second = left;  // Keep left part

                // If original interval extended past removal, add right part
                if (originalEnd > right) {
                    std::cout << "  Splitting: adding [" << right << ", " << originalEnd << ")\n";
                    intervals[right] = originalEnd;
                    printState();
                    return;
                }
            }
        }

        // Remove or trim intervals that start within [left, right)
        while (it != intervals.end() && it->first < right) {
            if (it->second <= right) {
                // Entire interval is within removal range
                std::cout << "  Removing [" << it->first << ", " << it->second << ")\n";
                it = intervals.erase(it);
            } else {
                // Interval extends past removal: keep right part
                std::cout << "  Trimming [" << it->first << ", " << it->second << ") to [" << right << ", " << it->second << ")\n";
                int end = it->second;
                intervals.erase(it);
                intervals[right] = end;
                break;
            }
        }

        printState();
    }

private:
    void printState() {
        std::cout << "  State: ";
        if (intervals.empty()) {
            std::cout << "(empty)";
        } else {
            bool first = true;
            for (auto& kv : intervals) {
                if (!first) std::cout << ", ";
                std::cout << "[" << kv.first << ", " << kv.second << ")";
                first = false;
            }
        }
        std::cout << "\n\n";
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Cannot open file: " << argv[1] << "\n";
        return 1;
    }

    RangeModule rm;

    std::string op;
    while (fin >> op) {
        int left, right;
        fin >> left >> right;

        if (op == "add") {
            rm.addRange(left, right);
        } else if (op == "query") {
            rm.queryRange(left, right);
        } else if (op == "remove") {
            rm.removeRange(left, right);
        }
    }

    return 0;
}
