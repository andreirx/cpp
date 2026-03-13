/*******************************************************************************
 * PROBLEM 67: Snapshot Array
 *
 * CORE INSIGHT:
 * Implement an array that supports snapshots. Don't copy the entire array on
 * each snap() - that would be O(n) per snapshot. Instead, use DELTA STORAGE:
 * only record changes, then binary search to reconstruct any past state.
 *
 * THE DATA STRUCTURE:
 * vector<vector<pair<snap_id, value>>> history
 *
 * For each index, we store a list of (snapshot_id, value) pairs.
 * Only store an entry when the value changes at that snapshot.
 *
 * DELTA STORAGE EXPLAINED:
 * Instead of: snapshot[snap_id] = copy of entire array  // O(n) per snap
 * We use:     history[index] = list of (snap_id, value) // O(1) per change
 *
 * Example: Array of length 3, operations:
 *   set(0, 5)    -> history[0] = [(0, 5)]
 *   snap()       -> snap_id becomes 1
 *   set(0, 10)   -> history[0] = [(0, 5), (1, 10)]
 *   snap()       -> snap_id becomes 2
 *   set(1, 7)    -> history[1] = [(2, 7)]  // index 1 never changed before
 *
 * get(0, snap_id=0) -> Binary search history[0] for largest snap <= 0 -> 5
 * get(0, snap_id=1) -> Binary search history[0] for largest snap <= 1 -> 10
 *
 * UNDER THE HOOD - Binary Search for Reconstruction:
 *
 * To get(index, snap_id):
 * 1. Look at history[index]: sorted list of (snap, val)
 * 2. Find the largest snap_id <= target snap_id
 * 3. That value is the array[index] at that snapshot
 *
 * Use upper_bound to find first snap > target, then decrement.
 *
 * INITIAL VALUE HANDLING:
 * Each index starts with value 0. We record this as snap_id = -1:
 *   history[i] = [(-1, 0)]
 *
 * This ensures get() always finds an entry, even if the index was never set.
 *
 * DEDUPLICATION OPTIMIZATION:
 * If set() is called multiple times at the same snap_id:
 *   - Only store ONE entry per (index, snap_id) pair
 *   - If last entry has same snap_id, update in place instead of appending
 *
 * This prevents history from growing with repeated sets between snaps.
 *
 * WHY DELTA STORAGE WINS:
 * Scenario: Array of 10^6 elements, 10^4 snapshots, 10^3 changes per snapshot.
 *
 * Full copy approach: 10^6 * 10^4 = 10^10 storage
 * Delta storage: 10^3 * 10^4 = 10^7 storage (1000x better)
 *
 * COMPLEXITY:
 * - snap(): O(1) - Just increment counter
 * - set(index, val): O(1) amortized - Append or update last entry
 * - get(index, snap_id): O(log S) where S = changes to that index
 * - Space: O(total set operations) not O(array_length * snapshots)
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <climits>

class SnapshotArray {
    int snapId;
    // For each index: list of (snapshot_id, value) pairs
    // Sorted by snapshot_id, values only recorded when changed
    std::vector<std::vector<std::pair<int, int>>> history;

public:
    SnapshotArray(int length) : snapId(0) {
        history.resize(length);
        for (auto& h : history) {
            // Initial value 0 at "snap -1" ensures get() always finds something
            h.push_back({-1, 0});
        }
        std::cout << "Created SnapshotArray of length " << length << "\n";
        std::cout << "  All elements initialized to 0\n\n";
    }

    void set(int index, int val) {
        std::cout << "SET(" << index << ", " << val << ") at snapId=" << snapId << "\n";

        // Deduplication: If last entry is at current snapId, update in place
        // This prevents redundant entries from repeated sets before snap()
        if (history[index].back().first == snapId) {
            std::cout << "  Updating existing entry\n";
            history[index].back().second = val;
        } else {
            std::cout << "  Appending new entry\n";
            history[index].push_back({snapId, val});
        }

        printIndexHistory(index);
    }

    int snap() {
        // O(1): Just increment the snapshot counter
        // No copying of array state
        int result = snapId++;
        std::cout << "SNAP() = " << result << ", next snapId=" << snapId << "\n\n";
        return result;
    }

    int get(int index, int snap_id) {
        std::cout << "GET(" << index << ", " << snap_id << ")\n";

        const auto& vec = history[index];

        // Binary search: Find first entry with snap > snap_id
        // pair comparison: (snap_id, INT_MAX) is greater than any (snap_id, val)
        auto it = std::upper_bound(vec.begin(), vec.end(),
            std::make_pair(snap_id, INT_MAX));

        std::cout << "  upper_bound position: " << (it - vec.begin()) << "\n";

        // Move back to get entry with snap <= snap_id
        // We're guaranteed to find one because of the initial (-1, 0) entry
        --it;
        int result = it->second;
        std::cout << "  Found entry: (snap=" << it->first << ", val=" << result << ")\n";
        std::cout << "  Returning " << result << "\n\n";

        return result;
    }

private:
    void printIndexHistory(int index) {
        std::cout << "  History[" << index << "]: [";
        const auto& vec = history[index];
        for (size_t i = 0; i < vec.size(); i++) {
            if (i > 0) std::cout << ", ";
            std::cout << "(snap=" << vec[i].first << ", val=" << vec[i].second << ")";
        }
        std::cout << "]\n\n";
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

    int length;
    fin >> length;

    SnapshotArray arr(length);

    std::string op;
    while (fin >> op) {
        if (op == "set") {
            int index, val;
            fin >> index >> val;
            arr.set(index, val);
        } else if (op == "snap") {
            arr.snap();
        } else if (op == "get") {
            int index, snap_id;
            fin >> index >> snap_id;
            arr.get(index, snap_id);
        }
    }

    return 0;
}
