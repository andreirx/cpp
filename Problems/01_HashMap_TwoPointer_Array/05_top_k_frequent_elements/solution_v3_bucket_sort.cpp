/**
 * Top K Frequent Elements - Bucket Sort Solution (Optimal)
 *
 * Approach: Use frequency as bucket index
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 *
 * Key Insight: Maximum possible frequency is n (all elements same)
 * So we can use buckets indexed 1 to n.
 */

#include <vector>
#include <unordered_map>

class Solution {
public:
    std::vector<int> topKFrequent(std::vector<int>& nums, int k) {
        int n = nums.size();

        // Step 1: Count frequencies
        std::unordered_map<int, int> freq;
        for (int num : nums) {
            freq[num]++;
        }

        // Step 2: Create buckets indexed by frequency
        // bucket[i] = list of elements that appear exactly i times
        std::vector<std::vector<int>> buckets(n + 1);

        for (const auto& pair : freq) {
            int element = pair.first;
            int count = pair.second;
            buckets[count].push_back(element);
        }

        // Step 3: Collect top k from highest frequency buckets
        std::vector<int> result;
        result.reserve(k);

        // Start from highest possible frequency
        for (int i = n; i >= 1 && static_cast<int>(result.size()) < k; --i) {
            for (int element : buckets[i]) {
                result.push_back(element);
                if (static_cast<int>(result.size()) == k) {
                    return result;
                }
            }
        }

        return result;
    }
};

/*
 * Walkthrough:
 * nums = [1,1,1,2,2,3], k = 2
 *
 * freq = {1:3, 2:2, 3:1}
 *
 * buckets:
 *   bucket[3] = [1]     (1 appears 3 times)
 *   bucket[2] = [2]     (2 appears 2 times)
 *   bucket[1] = [3]     (3 appears 1 time)
 *
 * Collect from high to low:
 *   bucket[6]: empty
 *   bucket[5]: empty
 *   bucket[4]: empty
 *   bucket[3]: add 1 → result = [1]
 *   bucket[2]: add 2 → result = [1, 2]  // k=2 reached!
 *
 * Return [1, 2]
 *
 * Why O(n)?
 * - Counting: O(n)
 * - Creating buckets: O(u) where u = unique ≤ n
 * - Collecting: O(u) at most
 * - Total: O(n)
 */
