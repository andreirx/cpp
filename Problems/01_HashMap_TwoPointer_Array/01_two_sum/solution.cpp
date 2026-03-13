/**
 * Two Sum - HashMap Complement Lookup
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * For each element nums[i], we need to find if (target - nums[i]) exists.
 * This is a SEARCH problem. Options:
 *   - Brute force: O(n) search for each element → O(n²) total
 *   - HashMap: O(1) search for each element → O(n) total
 *
 * KEY OBSERVATION: We can search AND record in single pass.
 * When we reach nums[i], all nums[0..i-1] are already in HashMap.
 * If complement exists, it must be at some j < i (already recorded).
 *
 * ============================================================================
 * UNDER THE HOOD: std::unordered_map
 * ============================================================================
 *
 * unordered_map is a hash table (like Problem 00):
 *   - Internal array of buckets
 *   - Each key hashed to bucket index
 *   - Collision handled by chaining
 *
 * MEMORY LAYOUT:
 *   unordered_map<int, int> seen;
 *   ┌─────────────────────────────────────┐
 *   │ buckets array (vector-like)         │
 *   │ [bucket 0] → (key,val) → (key,val)  │
 *   │ [bucket 1] → empty                  │
 *   │ [bucket 2] → (key,val)              │
 *   │ ...                                 │
 *   └─────────────────────────────────────┘
 *
 * Operations:
 *   - seen.find(key): returns iterator to entry or end() - O(1) avg
 *   - seen[key] = val: insert or update - O(1) avg
 *
 * WHY unordered_map over map:
 *   - unordered_map: hash table, O(1) average
 *   - map: red-black tree, O(log n) guaranteed
 *   We don't need ordering, so hash table wins.
 *
 * ============================================================================
 * ALGORITHM WALKTHROUGH
 * ============================================================================
 *
 * nums = [2, 7, 11, 15], target = 9
 *
 * i=0: nums[0]=2
 *      complement = 9 - 2 = 7
 *      seen = {} → 7 not found
 *      seen = {2→0}
 *
 * i=1: nums[1]=7
 *      complement = 9 - 7 = 2
 *      seen = {2→0} → 2 FOUND at index 0!
 *      Return [0, 1]
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time:  O(n) - single pass, O(1) hash operations per element
 * Space: O(n) - worst case: store all n elements before finding pair
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>  // Hash table: O(1) average insert/lookup
#include <iomanip>

void printArray(const std::vector<int>& nums, const std::string& label) {
    std::cout << label << ": [";
    for (size_t i = 0; i < nums.size(); ++i) {
        std::cout << nums[i];
        if (i < nums.size() - 1) std::cout << ", ";
    }
    std::cout << "]\n";
}

/**
 * Print HashMap contents for visualization.
 *
 * NOTE: unordered_map iteration order is NOT insertion order.
 * It depends on bucket layout and hash function.
 * This is fine - we only care about O(1) lookup.
 */
void printHashMap(const std::unordered_map<int, int>& map) {
    std::cout << "  HashMap state: {";
    bool first = true;
    for (const auto& pair : map) {
        if (!first) std::cout << ", ";
        std::cout << pair.first << "→idx" << pair.second;
        first = false;
    }
    std::cout << "}\n";
}

std::vector<int> twoSum(std::vector<int>& nums, int target) {
    /**
     * Map: value → index
     *
     * WHY value as key (not index)?
     * We're searching by VALUE (the complement).
     * We need to answer: "Does value X exist? If so, at what index?"
     */
    std::unordered_map<int, int> seen;

    std::cout << "\n=== ALGORITHM EXECUTION ===\n";
    std::cout << "Target: " << target << "\n\n";

    for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
        /**
         * COMPLEMENT CALCULATION
         *
         * If nums[i] + nums[j] = target, then nums[j] = target - nums[i].
         * So we search for (target - nums[i]) in our recorded values.
         */
        int complement = target - nums[i];

        std::cout << "Step " << i << ": Processing nums[" << i << "] = " << nums[i] << "\n";
        std::cout << "  Looking for complement: " << target << " - " << nums[i] << " = " << complement << "\n";

        /**
         * HASH LOOKUP
         *
         * unordered_map::find() returns:
         *   - Iterator to the entry if key exists
         *   - end() iterator if key doesn't exist
         *
         * Under the hood:
         * 1. Hash the key: bucket_idx = hash(complement) % num_buckets
         * 2. Traverse bucket's linked list
         * 3. Compare keys until match or end of list
         *
         * Average O(1), worst O(n) if all keys collide.
         */
        auto it = seen.find(complement);
        if (it != seen.end()) {
            // Found! it->first is key (complement value), it->second is index
            std::cout << "  FOUND! complement " << complement << " exists at index " << it->second << "\n";
            std::cout << "  Answer: [" << it->second << ", " << i << "]\n";

            // Return as initializer list - constructs vector in place
            return {it->second, i};
        }

        std::cout << "  Not found. Adding " << nums[i] << "→idx" << i << " to HashMap\n";

        /**
         * RECORD CURRENT ELEMENT
         *
         * seen[nums[i]] = i does:
         * 1. Hash nums[i] to find bucket
         * 2. Check if key exists in bucket
         * 3. If exists: update value
         * 4. If not: insert new (key, value) pair
         *
         * WHY record AFTER search?
         * Prevents matching element with itself.
         * If target = 6, nums = [3, 2, 4], we don't want to return [0, 0].
         */
        seen[nums[i]] = i;
        printHashMap(seen);
        std::cout << "\n";
    }

    // No solution found - return empty vector
    return {};
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  n\n";
        std::cerr << "  nums[0] nums[1] ... nums[n-1]\n";
        std::cerr << "  target\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open " << argv[1] << "\n";
        return 1;
    }

    int n;
    fin >> n;

    /**
     * std::vector memory layout:
     * - Contiguous heap allocation
     * - Elements stored sequentially: nums[0], nums[1], ...
     * - O(1) random access via pointer arithmetic
     */
    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) {
        fin >> nums[i];
    }

    int target;
    fin >> target;

    std::cout << "=== TWO SUM ===\n";
    std::cout << "Input file: " << argv[1] << "\n";
    printArray(nums, "Array");
    std::cout << "Target: " << target << "\n";

    std::vector<int> result = twoSum(nums, target);

    std::cout << "\n=== FINAL RESULT ===\n";
    if (result.empty()) {
        std::cout << "No solution found!\n";
    } else {
        std::cout << "Indices: [" << result[0] << ", " << result[1] << "]\n";
        std::cout << "Values: nums[" << result[0] << "]=" << nums[result[0]]
                  << " + nums[" << result[1] << "]=" << nums[result[1]]
                  << " = " << nums[result[0]] + nums[result[1]] << "\n";
    }

    return 0;
}
