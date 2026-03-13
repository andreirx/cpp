/**
 * Contains Duplicate - Hash Set Solution (Optimal Time)
 *
 * Approach: Track seen elements in hash set
 * Time Complexity: O(n) average
 * Space Complexity: O(n)
 */

#include <vector>
#include <unordered_set>

class Solution {
public:
    bool containsDuplicate(std::vector<int>& nums) {
        std::unordered_set<int> seen;

        for (int num : nums) {
            // If already in set, found duplicate
            if (seen.count(num)) {
                return true;
            }
            seen.insert(num);
        }

        return false;
    }
};

// One-liner alternative (no early exit)
class SolutionOneLiner {
public:
    bool containsDuplicate(std::vector<int>& nums) {
        return std::unordered_set<int>(nums.begin(), nums.end()).size() != nums.size();
    }
};

/*
 * Analysis:
 *
 * Early-exit version:
 * - Best case: O(1) if first two elements are same
 * - Average case: O(n) with early exit on duplicate
 * - Worst case: O(n) when all unique
 *
 * One-liner:
 * - Always O(n) - processes all elements to build set
 * - Cleaner code but no early exit
 *
 * For interview: Use early-exit version and mention the trade-off.
 */

// Using insert return value (C++11)
class SolutionInsertReturn {
public:
    bool containsDuplicate(std::vector<int>& nums) {
        std::unordered_set<int> seen;

        for (int num : nums) {
            // insert returns pair<iterator, bool>
            // second is false if element already existed
            auto result = seen.insert(num);
            if (!result.second) {
                return true;
            }
        }

        return false;
    }
};
