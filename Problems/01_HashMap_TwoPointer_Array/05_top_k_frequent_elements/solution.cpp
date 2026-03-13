/**
 * Top K Frequent Elements - HashMap + Min-Heap
 * 
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Two-phase approach:
 *   Phase 1: Count frequencies using HashMap - O(n)
 *   Phase 2: Extract top K using Min-Heap of size K - O(n log k)
 *
 * WHY MIN-HEAP (not max-heap)?
 *
 * Counter-intuitive but more efficient:
 *   - Maintain heap of size K (top K candidates so far)
 *   - When heap exceeds K, remove MINIMUM element
 *   - Min-heap makes removal of minimum O(log k)
 *   - After processing all, heap contains exactly top K
 *
 * Max-heap approach would require:
 *   - Add all n elements: O(n log n)
 *   - Extract top K: O(k log n)
 *   - Total: O(n log n) - worse than min-heap's O(n log k)
 *
 * ============================================================================
 * UNDER THE HOOD: std::priority_queue
 * ============================================================================
 *
 * std::priority_queue<T, Container, Compare> is a heap adapter.
 *
 * Default (max-heap):
 *   priority_queue<int> pq;
 *   - Uses std::less<int> comparator
 *   - top() returns largest element
 *
 * Min-heap configuration:
 *   priority_queue<int, vector<int>, greater<int>> pq;
 *   - Uses std::greater<int> comparator
 *   - top() returns smallest element
 *
 * MEMORY LAYOUT (heap as vector):
 *   Index:    0   1   2   3   4   5   6
 *   Values:  [3] [5] [4] [8] [7] [9] [6]
 *
 *   Tree view (min-heap):
 *           3
 *         /   \
 *        5     4
 *       / \   / \
 *      8   7 9   6
 *
 *   Parent of i: (i-1)/2
 *   Left child:  2i+1
 *   Right child: 2i+2
 *
 * OPERATIONS:
 *   push():  O(log n) - add at end, bubble up (heapify-up)
 *   pop():   O(log n) - swap top with end, remove end, bubble down
 *   top():   O(1) - just return root element
 *
 * ============================================================================
 * ALTERNATIVE: BUCKET SORT - O(n)
 * ============================================================================
 *
 * Even better for this problem:
 *   - Frequencies range from 1 to n
 *   - Create n+1 buckets, bucket[i] = elements with frequency i
 *   - Iterate buckets from high to low, collect K elements
 *
 * Why min-heap version is still taught:
 *   - More general pattern (works with any numeric frequency)
 *   - Better for streaming data
 *   - Common interview building block
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time: O(n log k)
 *   - Frequency counting: O(n)
 *   - Heap operations: n elements, each O(log k)
 *   - Total: O(n + n log k) = O(n log k)
 *
 * Space: O(n + k)
 *   - HashMap: O(n) for frequencies
 *   - Heap: O(k) size limit
 *
 * When k is small (e.g., k=3), this is nearly O(n).
 * When k ≈ n, degrades to O(n log n).
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <queue>  // std::priority_queue

/**
 * Debug print: show heap contents
 *
 * NOTE: To print heap contents, we must destructively pop elements.
 * We save them and push back after printing.
 * This is O(k log k) - acceptable for debugging only.
 */
void printHeap(std::priority_queue<std::pair<int,int>,
               std::vector<std::pair<int,int>>,
               std::greater<std::pair<int,int>>>& pq) {
    std::vector<std::pair<int,int>> temp;
    std::cout << "  Min-Heap (freq, val): [";
    while (!pq.empty()) {
        auto p = pq.top();
        pq.pop();
        temp.push_back(p);
    }
    for (size_t i = 0; i < temp.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << "(" << temp[i].first << "," << temp[i].second << ")";
        pq.push(temp[i]);  // Restore heap
    }
    std::cout << "]\n";
}

std::vector<int> topKFrequent(std::vector<int>& nums, int k) {
    /**
     * PHASE 1: COUNT FREQUENCIES
     *
     * unordered_map<value, count>
     * Each lookup/insert is O(1) average.
     *
     * freq[n]++ does:
     * 1. Find or create entry for key n (default-constructs int to 0)
     * 2. Increment the value
     */
    std::unordered_map<int, int> freq;

    std::cout << "\n=== STEP 1: Count Frequencies ===\n";
    for (int n : nums) {
        freq[n]++;
    }

    std::cout << "  Frequency map: {";
    bool first = true;
    for (const auto& p : freq) {
        if (!first) std::cout << ", ";
        std::cout << p.first << ":" << p.second;
        first = false;
    }
    std::cout << "}\n";

    /**
     * PHASE 2: MIN-HEAP OF SIZE K
     *
     * Type: priority_queue<pair<freq, value>, vector<...>, greater<...>>
     *
     * WHY pair<freq, value> (not <value, freq>)?
     *   - Heap compares by first element
     *   - We want to compare by frequency
     *   - Put frequency first so comparison works correctly
     *
     * WHY std::greater (not default std::less)?
     *   - Default priority_queue is max-heap (largest on top)
     *   - greater<> makes it min-heap (smallest on top)
     *   - We want to evict smallest frequency when heap overflows
     */
    std::priority_queue<std::pair<int,int>,
                       std::vector<std::pair<int,int>>,
                       std::greater<std::pair<int,int>>> minHeap;

    std::cout << "\n=== STEP 2: Build Min-Heap of size K ===\n";
    std::cout << "K = " << k << "\n\n";

    for (const auto& p : freq) {
        int val = p.first;
        int count = p.second;

        std::cout << "Processing: value=" << val << ", freq=" << count << "\n";

        /**
         * ADD TO HEAP
         *
         * push() does:
         * 1. Append element to end of underlying vector
         * 2. Bubble up: swap with parent while larger than parent
         * 3. Maintains heap property: parent ≤ children (for min-heap)
         *
         * Time: O(log k) where k is heap size
         */
        minHeap.push({count, val});
        std::cout << "  After push:\n";
        printHeap(minHeap);

        /**
         * MAINTAIN SIZE LIMIT
         *
         * If heap grows beyond k, remove minimum.
         * The minimum has lowest frequency - not in top K.
         *
         * This is the KEY INSIGHT:
         * By keeping only k elements and always removing minimum,
         * we guarantee remaining k elements have highest frequencies.
         */
        if (static_cast<int>(minHeap.size()) > k) {
            auto removed = minHeap.top();
            minHeap.pop();  // O(log k)
            std::cout << "  Heap size > K, removed min: (" << removed.first << "," << removed.second << ")\n";
            printHeap(minHeap);
        }
        std::cout << "\n";
    }

    /**
     * EXTRACT RESULTS
     *
     * Heap contains exactly K elements with highest frequencies.
     * Order doesn't matter for this problem.
     */
    std::vector<int> result;
    while (!minHeap.empty()) {
        result.push_back(minHeap.top().second);  // .second is the value
        minHeap.pop();
    }
    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int n, k;
    fin >> n >> k;
    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) fin >> nums[i];

    std::cout << "=== TOP K FREQUENT ELEMENTS ===\n";
    std::cout << "nums = [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << nums[i];
    std::cout << "], k = " << k << "\n";

    auto result = topKFrequent(nums, k);

    std::cout << "=== RESULT ===\n";
    std::cout << "Top " << k << " frequent: [";
    for (size_t i = 0; i < result.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << result[i];
    }
    std::cout << "]\n";

    return 0;
}
