/**
 * Top K Frequent Elements - Min Heap Solution
 *
 * Approach: Use min-heap of size k to maintain top k frequencies
 * Time Complexity: O(n log k) - each of n elements, log k heap operation
 * Space Complexity: O(n) for freq map + O(k) for heap
 *
 * This is the optimal approach.
 */

#include <vector>
#include <unordered_map>
#include <queue>

class Solution {
public:
    std::vector<int> topKFrequent(std::vector<int>& nums, int k) {
        // Step 1: Count frequencies
        std::unordered_map<int, int> freq;
        for (int num : nums) {
            freq[num]++;
        }

        // Step 2: Use min-heap of size k
        // Pair: (frequency, element)
        // Min-heap by frequency: smallest frequency on top
        auto cmp = [](const std::pair<int,int>& a, const std::pair<int,int>& b) {
            return a.first > b.first;  // Min-heap: smaller frequency = higher priority
        };

        std::priority_queue<
            std::pair<int, int>,
            std::vector<std::pair<int, int>>,
            decltype(cmp)
        > minHeap(cmp);

        for (const auto& pair : freq) {
            minHeap.push({pair.second, pair.first});  // {freq, element}

            if (static_cast<int>(minHeap.size()) > k) {
                minHeap.pop();  // Remove smallest frequency
            }
        }

        // Step 3: Extract elements from heap
        std::vector<int> result;
        result.reserve(k);
        while (!minHeap.empty()) {
            result.push_back(minHeap.top().second);
            minHeap.pop();
        }

        return result;
    }
};

/*
 * Why MIN-heap for TOP-k?
 *
 * We want to keep the k LARGEST frequencies.
 * Min-heap keeps the SMALLEST of those k on top.
 *
 * When we find a new element:
 * - If heap has < k elements: just push
 * - If heap has k elements and new freq > top freq:
 *   - Pop the smallest (it's not in top k anymore)
 *   - Push the new one
 * - If new freq <= top freq: ignore (it's not in top k)
 *
 * At the end, heap contains exactly k largest frequencies.
 *
 * Time Analysis:
 * - For each of u unique elements: O(log k) heap operation
 * - Total: O(u log k)
 * - Since u <= n: O(n log k)
 * - When k << n, this is better than O(n log n)
 */
