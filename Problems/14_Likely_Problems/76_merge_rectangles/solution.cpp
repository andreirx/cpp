/*******************************************************************************
 * MERGE RECTANGLES (Rectangle Area Union)
 * LeetCode 850 - Hard
 *
 * ==============================================================================
 * CORE INSIGHT
 * ==============================================================================
 * Combine two 1D interval algorithms for 2D:
 * - X-AXIS: Sweep line (from Meeting Rooms II)
 * - Y-AXIS: Merge intervals at each x position (from Merge Intervals)
 *
 * Decompose 2D area into vertical strips. Each strip has fixed x-range and
 * variable y-coverage. Area = sum of (strip_width * merged_y_height).
 *
 * ==============================================================================
 * ALGORITHM STRUCTURE
 * ==============================================================================
 *
 * 1. EVENTS: Each rectangle [x1,y1,x2,y2] creates two events:
 *    - At x1: OPEN event (add y-interval [y1,y2])
 *    - At x2: CLOSE event (remove y-interval [y1,y2])
 *
 * 2. SWEEP: Process events left-to-right by x-coordinate
 *    - At each x, calculate area contribution from previous segment
 *    - Update active y-intervals (add or remove)
 *    - Compute merged y-height for next segment
 *
 * 3. MERGE Y-INTERVALS: Standard merge intervals algorithm
 *    - Sort intervals by y1
 *    - Merge overlapping intervals
 *    - Sum lengths of merged intervals
 *
 * ==============================================================================
 * WHY THIS FUSION WORKS
 * ==============================================================================
 *
 * From Meeting Rooms II:
 *   - Events at time points with +1 (start) and -1 (end)
 *   - Here: events at x-coordinates with add/remove y-interval
 *
 * From Merge Intervals:
 *   - Sort intervals, merge overlapping
 *   - Here: applied to y-intervals at each x position
 *
 * ==============================================================================
 * COMPLEXITY ANALYSIS
 * ==============================================================================
 * Time:  O(n^2 log n) - n events, each triggers O(n log n) merge
 * Space: O(n) - events, active intervals
 *
 * For n <= 200, this is efficient. Segment tree can improve to O(n log n).
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <set>
#include <climits>
#include <string>

const long long MOD = 1000000007;

// Event structure for sweep line
struct Event {
    int x;       // x-coordinate of the event
    int y1, y2;  // y-interval [y1, y2]
    int type;    // 1 = OPEN (rectangle starts), -1 = CLOSE (rectangle ends)

    // For debugging
    void print() const {
        std::cout << "  x=" << x << " y=[" << y1 << "," << y2 << "] "
                  << (type == 1 ? "OPEN" : "CLOSE") << "\n";
    }
};

// Comparator for events: sort by x, then OPEN before CLOSE at same x
bool eventCmp(const Event& a, const Event& b) {
    if (a.x != b.x) return a.x < b.x;
    // At same x: process OPEN (type=1) before CLOSE (type=-1)
    // This ensures we add intervals before removing at the same x
    return a.type > b.type;
}

// ==============================================================================
// MERGE Y-INTERVALS (Direct application of Merge Intervals algorithm)
// ==============================================================================
// Input: multiset of active y-intervals
// Output: total height covered by merged intervals
//
// This is the EXACT Merge Intervals algorithm applied to y-coordinates
long long getMergedHeight(const std::multiset<std::pair<int,int>>& active) {
    if (active.empty()) return 0;

    // Copy to vector (already sorted by first element in multiset)
    std::vector<std::pair<int,int>> intervals(active.begin(), active.end());

    std::cout << "    Active y-intervals before merge: ";
    for (const auto& p : intervals) {
        std::cout << "[" << p.first << "," << p.second << "] ";
    }
    std::cout << "\n";

    // MERGE INTERVALS ALGORITHM
    // Sort by start (multiset already sorted)
    // Merge overlapping intervals
    long long height = 0;
    int start = intervals[0].first;
    int end = intervals[0].second;

    for (size_t i = 1; i < intervals.size(); i++) {
        if (intervals[i].first <= end) {
            // Overlapping: extend end
            // This is the key merge step: new_end = max(current_end, interval_end)
            end = std::max(end, intervals[i].second);
        } else {
            // Gap: finalize previous interval, start new
            height += end - start;
            start = intervals[i].first;
            end = intervals[i].second;
        }
    }

    // Don't forget last interval
    height += end - start;

    std::cout << "    Merged height: " << height << "\n";

    return height;
}

// ==============================================================================
// MAIN ALGORITHM: 2D Sweep Line with Y-Interval Merging
// ==============================================================================
long long rectangleArea(std::vector<std::vector<int>>& rectangles) {
    if (rectangles.empty()) return 0;

    // STEP 1: Create events from rectangles
    // Each rectangle generates two events (like meeting start/end)
    std::vector<Event> events;
    for (const auto& rect : rectangles) {
        int x1 = rect[0], y1 = rect[1];
        int x2 = rect[2], y2 = rect[3];

        // OPEN event at x1: rectangle starts, add y-interval
        events.push_back({x1, y1, y2, 1});

        // CLOSE event at x2: rectangle ends, remove y-interval
        events.push_back({x2, y1, y2, -1});
    }

    // STEP 2: Sort events by x-coordinate
    // This is the sweep line setup (like sorting meetings by start time)
    std::sort(events.begin(), events.end(), eventCmp);

    std::cout << "\n=== EVENTS (sorted by x) ===\n";
    for (const auto& e : events) {
        e.print();
    }
    std::cout << "\n";

    // STEP 3: Sweep line processing
    // active: multiset of currently active y-intervals
    // Using multiset to handle duplicate y-intervals from different rectangles
    std::multiset<std::pair<int,int>> active;

    long long totalArea = 0;
    int prevX = events[0].x;

    std::cout << "=== SWEEP LINE PROCESSING ===\n";

    // Process events grouped by x-coordinate
    size_t i = 0;
    while (i < events.size()) {
        int currX = events[i].x;

        std::cout << "\nAt x=" << currX << ":\n";

        // Calculate area contribution from segment [prevX, currX]
        // Area = width * merged_y_height
        if (currX > prevX && !active.empty()) {
            long long width = currX - prevX;
            long long height = getMergedHeight(active);
            long long segmentArea = width * height;

            std::cout << "  Segment [" << prevX << "," << currX << "]:\n";
            std::cout << "    width = " << width << ", height = " << height << "\n";
            std::cout << "    segment area = " << segmentArea << "\n";

            totalArea = (totalArea + segmentArea) % MOD;
        }

        // Process all events at this x
        while (i < events.size() && events[i].x == currX) {
            const Event& e = events[i];

            if (e.type == 1) {
                // OPEN: add y-interval to active set
                active.insert({e.y1, e.y2});
                std::cout << "  ADD interval [" << e.y1 << "," << e.y2 << "]\n";
            } else {
                // CLOSE: remove y-interval from active set
                // find() returns iterator to ONE instance (handles duplicates correctly)
                auto it = active.find({e.y1, e.y2});
                if (it != active.end()) {
                    active.erase(it);
                    std::cout << "  REMOVE interval [" << e.y1 << "," << e.y2 << "]\n";
                }
            }

            i++;
        }

        std::cout << "  Active intervals after processing: ";
        for (const auto& p : active) {
            std::cout << "[" << p.first << "," << p.second << "] ";
        }
        std::cout << "\n";

        prevX = currX;
    }

    return totalArea % MOD;
}

// ==============================================================================
// VARIANT B: BOUNDING BOX (Container for all rectangles)
// ==============================================================================
// The SIMPLEST rectangle problem: find min/max coordinates
// Time: O(n), Space: O(1)
//
// This is what "largest rectangle containing all rectangles" means.
// No sweep line needed - just one pass through all rectangles.
std::vector<int> boundingBox(const std::vector<std::vector<int>>& rectangles) {
    if (rectangles.empty()) return {};

    int minX = INT_MAX, minY = INT_MAX;
    int maxX = INT_MIN, maxY = INT_MIN;

    std::cout << "\n=== BOUNDING BOX COMPUTATION ===\n";

    for (size_t i = 0; i < rectangles.size(); i++) {
        const auto& rect = rectangles[i];
        std::cout << "  Rect " << i << " [" << rect[0] << "," << rect[1]
                  << "," << rect[2] << "," << rect[3] << "]: ";

        // Track extremes
        minX = std::min(minX, rect[0]);
        minY = std::min(minY, rect[1]);
        maxX = std::max(maxX, rect[2]);
        maxY = std::max(maxY, rect[3]);

        std::cout << "bounds now [" << minX << "," << minY
                  << "," << maxX << "," << maxY << "]\n";
    }

    long long area = (long long)(maxX - minX) * (maxY - minY);
    std::cout << "  Final bounding box: [" << minX << "," << minY
              << "," << maxX << "," << maxY << "]\n";
    std::cout << "  Bounding box area: " << area << "\n";

    return {minX, minY, maxX, maxY};
}

// ==============================================================================
// VARIANT C: INTERSECTION (Common region inside all rectangles)
// ==============================================================================
// Find the rectangle that is INSIDE all input rectangles.
// Time: O(n), Space: O(1)
//
// Opposite of bounding box:
// - Bounding box: min of lefts, max of rights
// - Intersection: max of lefts, min of rights
std::vector<int> intersection(const std::vector<std::vector<int>>& rectangles) {
    if (rectangles.empty()) return {};

    // Start with first rectangle as the intersection
    int x1 = rectangles[0][0], y1 = rectangles[0][1];
    int x2 = rectangles[0][2], y2 = rectangles[0][3];

    std::cout << "\n=== INTERSECTION COMPUTATION ===\n";
    std::cout << "  Start with rect 0: [" << x1 << "," << y1 << "," << x2 << "," << y2 << "]\n";

    for (size_t i = 1; i < rectangles.size(); i++) {
        const auto& rect = rectangles[i];

        // Intersection: take MAX of left/bottom, MIN of right/top
        x1 = std::max(x1, rect[0]);
        y1 = std::max(y1, rect[1]);
        x2 = std::min(x2, rect[2]);
        y2 = std::min(y2, rect[3]);

        std::cout << "  Intersect with rect " << i << " [" << rect[0] << "," << rect[1]
                  << "," << rect[2] << "," << rect[3] << "]: ";

        if (x1 >= x2 || y1 >= y2) {
            std::cout << "EMPTY (no common region)\n";
            return {};  // No intersection
        }

        std::cout << "[" << x1 << "," << y1 << "," << x2 << "," << y2 << "]\n";
    }

    long long area = (long long)(x2 - x1) * (y2 - y1);
    std::cout << "  Final intersection: [" << x1 << "," << y1
              << "," << x2 << "," << y2 << "]\n";
    std::cout << "  Intersection area: " << area << "\n";

    return {x1, y1, x2, y2};
}

// ==============================================================================
// VISUALIZATION: Print rectangles on a grid
// ==============================================================================
void visualize(const std::vector<std::vector<int>>& rectangles, int maxX, int maxY) {
    if (maxX > 50 || maxY > 20) {
        std::cout << "(Grid too large for visualization)\n";
        return;
    }

    // Create grid
    std::vector<std::vector<char>> grid(maxY + 1, std::vector<char>(maxX + 1, '.'));

    // Mark rectangles
    char label = 'A';
    for (const auto& rect : rectangles) {
        int x1 = rect[0], y1 = rect[1];
        int x2 = rect[2], y2 = rect[3];

        for (int y = y1; y < y2 && y <= maxY; y++) {
            for (int x = x1; x < x2 && x <= maxX; x++) {
                if (grid[y][x] == '.') {
                    grid[y][x] = label;
                } else {
                    grid[y][x] = '*';  // Overlap
                }
            }
        }
        label++;
    }

    // Print grid (Y-axis inverted for screen)
    std::cout << "\n=== VISUALIZATION ===\n";
    for (int y = maxY; y >= 0; y--) {
        std::cout << y % 10 << " ";
        for (int x = 0; x <= maxX; x++) {
            std::cout << grid[y][x];
        }
        std::cout << "\n";
    }
    std::cout << "  ";
    for (int x = 0; x <= maxX; x++) {
        std::cout << x % 10;
    }
    std::cout << "\n";
    std::cout << "Legend: . = empty, A-Z = rectangle, * = overlap\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;

    std::vector<std::vector<int>> rectangles(n, std::vector<int>(4));
    int maxX = 0, maxY = 0;

    for (int i = 0; i < n; i++) {
        fin >> rectangles[i][0] >> rectangles[i][1]
            >> rectangles[i][2] >> rectangles[i][3];
        maxX = std::max(maxX, rectangles[i][2]);
        maxY = std::max(maxY, rectangles[i][3]);
    }

    std::cout << "=== MERGE RECTANGLES (Rectangle Area Union) ===\n";
    std::cout << "Input rectangles [x1,y1,x2,y2]:\n";
    for (int i = 0; i < n; i++) {
        std::cout << "  Rectangle " << i << ": ["
                  << rectangles[i][0] << "," << rectangles[i][1] << ","
                  << rectangles[i][2] << "," << rectangles[i][3] << "]\n";
    }

    visualize(rectangles, maxX, maxY);

    long long result = rectangleArea(rectangles);

    std::cout << "\n=== AREA UNION RESULT ===\n";
    std::cout << "Total covered area: " << result << "\n";

    // Calculate naive sum for comparison
    long long naiveSum = 0;
    for (const auto& rect : rectangles) {
        naiveSum += (long long)(rect[2] - rect[0]) * (rect[3] - rect[1]);
    }
    std::cout << "Sum of individual areas (with overlaps): " << naiveSum << "\n";
    std::cout << "Overlap reduction: " << (naiveSum - result) << "\n";

    // Compute variants
    std::vector<int> bbox = boundingBox(rectangles);
    std::vector<int> inter = intersection(rectangles);

    // Summary comparison
    std::cout << "\n=== SUMMARY: THREE RECTANGLE PROBLEMS ===\n";
    std::cout << "+-----------------+------------------+------------+\n";
    std::cout << "| Problem         | Result           | Complexity |\n";
    std::cout << "+-----------------+------------------+------------+\n";
    std::cout << "| Area Union      | " << result << std::string(17 - std::to_string(result).length(), ' ')
              << "| O(n log n) |\n";

    if (!bbox.empty()) {
        long long bboxArea = (long long)(bbox[2] - bbox[0]) * (bbox[3] - bbox[1]);
        std::cout << "| Bounding Box    | " << bboxArea << std::string(17 - std::to_string(bboxArea).length(), ' ')
                  << "| O(n)       |\n";
    }

    if (!inter.empty()) {
        long long interArea = (long long)(inter[2] - inter[0]) * (inter[3] - inter[1]);
        std::cout << "| Intersection    | " << interArea << std::string(17 - std::to_string(interArea).length(), ' ')
                  << "| O(n)       |\n";
    } else {
        std::cout << "| Intersection    | EMPTY            | O(n)       |\n";
    }
    std::cout << "+-----------------+------------------+------------+\n";

    return 0;
}
