/**
 * Contains Duplicate - HashSet Membership Check
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Duplicate detection is a MEMBERSHIP problem:
 *   "Have I seen this element before?"
 *
 * Data structure choice:
 *   - Array scan: O(n) per check → O(n²) total
 *   - Sorted array + binary search: O(n log n) sort + O(log n) checks
 *   - HashSet: O(1) per check → O(n) total ✓
 *
 * HashSet is optimal for "have I seen X?" queries.
 *
 * ============================================================================
 * UNDER THE HOOD: std::unordered_set
 * ============================================================================
 *
 * Same structure as unordered_map, but stores only keys (no values).
 *
 * MEMORY LAYOUT:
 *   ┌────────────────────────────────────────┐
 *   │ buckets array                          │
 *   │ [0] → empty                            │
 *   │ [1] → 7 → 15  (collision chain)        │
 *   │ [2] → 2                                │
 *   │ [3] → 11                               │
 *   │ ...                                    │
 *   └────────────────────────────────────────┘
 *
 * Operations:
 *   - insert(x): Add x to set, O(1) average
 *   - count(x): Returns 1 if exists, 0 otherwise, O(1) average
 *   - find(x): Returns iterator to x or end(), O(1) average
 *
 * WHY count() instead of find()?
 *   Both work. count() returns bool-like 0/1.
 *   find() returns iterator (useful if you need the element).
 *   For simple existence check, either is fine.
 *
 * ============================================================================
 * ALGORITHM
 * ============================================================================
 *
 * Single pass:
 *   For each element x:
 *     1. Check if x in set → if yes, DUPLICATE FOUND
 *     2. Add x to set
 *
 * Order matters: check BEFORE adding.
 * If we add first, element would always be "found".
 *
 * ============================================================================
 * ALTERNATIVE: SORTING
 * ============================================================================
 *
 * Sort array, then check adjacent pairs:
 *   for i in 1..n-1:
 *     if nums[i] == nums[i-1]: return true
 *
 * Time: O(n log n) for sort
 * Space: O(1) if in-place sort (but modifies input)
 *
 * Tradeoff:
 *   - HashSet: O(n) time, O(n) space
 *   - Sorting: O(n log n) time, O(1) space
 *
 * Choose based on constraints. Usually O(n) time preferred.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Time: O(n)
 *   - Single pass through array
 *   - Each set operation: O(1) average
 *   - Worst case (all collisions): O(n²) but extremely rare
 *
 * Space: O(n)
 *   - Set stores up to n elements
 *   - If duplicate found early, could be less
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_set>  // HashSet for O(1) membership

bool containsDuplicate(std::vector<int>& nums) {
    /**
     * HASHSET FOR SEEN ELEMENTS
     *
     * Tracks all elements we've encountered so far.
     *
     * unordered_set internally:
     *   - Hash table with buckets
     *   - Each bucket is linked list of elements
     *   - Load factor triggers rehashing (like unordered_map)
     */
    std::unordered_set<int> seen;

    std::cout << "\n=== HASHSET APPROACH ===\n";
    std::cout << "Add each number, check if already seen\n\n";

    for (size_t i = 0; i < nums.size(); ++i) {
        int num = nums[i];
        std::cout << "Index " << i << ": value=" << num << "\n";

        /**
         * MEMBERSHIP CHECK
         *
         * seen.count(num) returns:
         *   - 1 if num exists in set
         *   - 0 if num does not exist
         *
         * Under the hood:
         * 1. Hash num to bucket index
         * 2. Search bucket's chain for num
         * 3. Return 1 if found, 0 if chain exhausted
         *
         * Alternative: seen.find(num) != seen.end()
         * Same complexity, slightly more verbose.
         */
        if (seen.count(num)) {
            std::cout << "  Already in set! DUPLICATE FOUND\n";
            return true;
        }

        /**
         * ADD TO SET
         *
         * seen.insert(num) does:
         * 1. Hash num to find bucket
         * 2. Check if already exists (to maintain set property)
         * 3. If not exists, add to bucket chain
         * 4. Possibly rehash if load factor exceeded
         *
         * Returns pair<iterator, bool>:
         *   - iterator: position of element
         *   - bool: true if inserted, false if already existed
         *
         * We ignore return since we already checked existence.
         */
        seen.insert(num);
        std::cout << "  Added to set. Set size: " << seen.size() << "\n";

        // Visualize set contents (limited to avoid clutter)
        if (seen.size() <= 10) {
            std::cout << "  Set: {";
            bool first = true;
            for (int n : seen) {
                if (!first) std::cout << ", ";
                std::cout << n;
                first = false;
            }
            std::cout << "}\n";
        }
        std::cout << "\n";
    }

    std::cout << "No duplicates found\n";
    return false;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int n;
    fin >> n;
    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) fin >> nums[i];

    std::cout << "=== CONTAINS DUPLICATE ===\n";
    std::cout << "Array: [";
    for (int i = 0; i < n; ++i) std::cout << (i > 0 ? ", " : "") << nums[i];
    std::cout << "]\n";

    bool result = containsDuplicate(nums);

    std::cout << "\n=== RESULT ===\n";
    std::cout << "Contains duplicate: " << (result ? "YES" : "NO") << "\n";

    return 0;
}
