/**
 * Two Sum - HashMap Solution (Optimal)
 *
 * Approach: Single pass with hash table storing complement
 * Time Complexity: O(n) average, O(n²) worst case (hash collisions)
 * Space Complexity: O(n)
 *
 * Key Insight: For each num, we need target - num to exist
 */

#include <vector>
#include <unordered_map>

class Solution {
public:
    std::vector<int> twoSum(std::vector<int>& nums, int target) {
        // Map: value -> index
        std::unordered_map<int, int> seen;

        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            int complement = target - nums[i];

            // Check if complement was seen before
            auto it = seen.find(complement);
            if (it != seen.end()) {
                return {it->second, i};  // Found pair
            }

            // Remember current element
            seen[nums[i]] = i;
        }

        return {};  // No solution
    }
};

/*
 * Walkthrough with Example:
 * nums = [2, 7, 11, 15], target = 9
 *
 * i=0, num=2:
 *   complement = 9 - 2 = 7
 *   7 not in seen
 *   seen = {2: 0}
 *
 * i=1, num=7:
 *   complement = 9 - 7 = 2
 *   2 IS in seen at index 0 ✓
 *   Return [0, 1]
 *
 * Why check BEFORE insert?
 * - Prevents finding the same element (e.g., [3,3], target=6 works correctly)
 * - First 3 added to map, second 3 finds the first
 */

// Alternative: Two-pass approach (less elegant but sometimes clearer)
class SolutionTwoPass {
public:
    std::vector<int> twoSum(std::vector<int>& nums, int target) {
        std::unordered_map<int, int> numToIndex;

        // First pass: build the map
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            numToIndex[nums[i]] = i;  // Later index overwrites
        }

        // Second pass: look for complement
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            int complement = target - nums[i];
            auto it = numToIndex.find(complement);
            // Make sure we don't use the same element
            if (it != numToIndex.end() && it->second != i) {
                return {i, it->second};
            }
        }

        return {};
    }
};

/*
 * Discussion Points:
 *
 * 1. Hash Table Implementation Details:
 *    - unordered_map uses separate chaining (linked list per bucket)
 *    - Load factor default is 1.0, rehash when exceeded
 *    - Average O(1), worst O(n) for degenerate hash function
 *
 * 2. Why unordered_map over map?
 *    - map is red-black tree: O(log n) operations
 *    - unordered_map is hash table: O(1) average
 *    - Use map when you need ordered iteration
 *
 * 3. Custom hash function (if asked):
 *    struct MyHash {
 *        size_t operator()(int x) const {
 *            return std::hash<int>{}(x);
 *        }
 *    };
 */
