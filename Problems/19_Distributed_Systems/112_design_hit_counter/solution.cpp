/**
 * Design Hit Counter
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Count hits in sliding 300-second window. Two approaches:
 *
 * 1. Queue: Store all timestamps, remove expired on query
 *    - Simple but O(n) space
 *
 * 2. Circular Array: Fixed 300 slots with modular indexing
 *    - O(1) space, elegant
 *
 * ============================================================================
 * CIRCULAR ARRAY EXPLAINED
 * ============================================================================
 *
 * Array: [slot 0] [slot 1] ... [slot 299]
 *
 * timestamp 301 maps to slot 301 % 300 = 1
 * timestamp 601 maps to slot 601 % 300 = 1 (overwrites old)
 *
 * Each slot stores:
 *   - timestamps[i]: The actual timestamp of last hit at slot i
 *   - counts[i]: Number of hits at that timestamp
 *
 * On getHits, check if each slot's timestamp is within window.
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>
#include <array>

/**
 * HitCounter using circular array
 *
 * O(1) space - only 300 slots regardless of hit count
 */
class HitCounter {
private:
    static const int WINDOW_SIZE = 300;
    std::array<int, WINDOW_SIZE> timestamps;
    std::array<int, WINDOW_SIZE> counts;

public:
    HitCounter() {
        timestamps.fill(0);
        counts.fill(0);
        std::cout << "[HitCounter] Initialized with " << WINDOW_SIZE << " second window\n";
    }

    /**
     * Record a hit at given timestamp
     *
     * Uses modular indexing: timestamp % 300 gives slot
     * If slot has different timestamp, reset count
     * If same timestamp, increment count
     */
    void hit(int timestamp) {
        int idx = timestamp % WINDOW_SIZE;

        if (timestamps[idx] != timestamp) {
            // New timestamp at this slot - reset
            timestamps[idx] = timestamp;
            counts[idx] = 1;
            std::cout << "[hit] t=" << timestamp << " -> slot " << idx << " (new slot)\n";
        } else {
            // Same timestamp - increment
            counts[idx]++;
            std::cout << "[hit] t=" << timestamp << " -> slot " << idx << " (count=" << counts[idx] << ")\n";
        }
    }

    /**
     * Get total hits in past 300 seconds
     *
     * Iterate all slots, sum counts where timestamp is within window.
     * O(300) = O(1) since window size is constant.
     */
    int getHits(int timestamp) {
        int total = 0;

        std::cout << "[getHits] t=" << timestamp << " | window=[" << (timestamp - WINDOW_SIZE + 1) << ", " << timestamp << "]\n";

        for (int i = 0; i < WINDOW_SIZE; ++i) {
            // Check if this slot's timestamp is within window
            // Window: [timestamp - 299, timestamp] inclusive
            if (timestamp - timestamps[i] < WINDOW_SIZE) {
                total += counts[i];
            }
        }

        std::cout << "  Total hits: " << total << "\n";
        return total;
    }
};

/**
 * Alternative: Queue-based implementation
 * Simpler to understand, but O(n) space
 */
class HitCounterQueue {
private:
    std::queue<int> hits;
    static const int WINDOW_SIZE = 300;

public:
    void hit(int timestamp) {
        hits.push(timestamp);
    }

    int getHits(int timestamp) {
        // Remove expired hits
        while (!hits.empty() && hits.front() <= timestamp - WINDOW_SIZE) {
            hits.pop();
        }
        return static_cast<int>(hits.size());
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  n (number of operations)\n";
        std::cerr << "  operation timestamp\n";
        std::cerr << "Operations: hit, getHits\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open " << argv[1] << "\n";
        return 1;
    }

    std::cout << "=== DESIGN HIT COUNTER ===\n";
    std::cout << "Input file: " << argv[1] << "\n\n";

    HitCounter counter;

    int n;
    fin >> n;

    for (int i = 0; i < n; ++i) {
        std::string op;
        int timestamp;
        fin >> op >> timestamp;

        if (op == "hit") {
            counter.hit(timestamp);
        } else if (op == "getHits") {
            counter.getHits(timestamp);
        }
    }

    std::cout << "\n=== DONE ===\n";

    return 0;
}
