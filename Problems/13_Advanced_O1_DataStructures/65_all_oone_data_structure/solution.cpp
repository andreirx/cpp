/*******************************************************************************
 * PROBLEM 65: All O'one Data Structure
 *
 * CORE INSIGHT:
 * Track string counts with O(1) inc, dec, getMaxKey, getMinKey. Use a DOUBLY
 * LINKED LIST of buckets where each bucket holds all strings with the same count.
 * List is sorted by count: front = min, back = max.
 *
 * THE BUCKET DOUBLY-LINKED LIST:
 * Instead of tracking each string individually, group by count:
 *
 *   [count=1: {a,b}] <-> [count=2: {c}] <-> [count=5: {d,e}]
 *        ^                                       ^
 *      front (min)                            back (max)
 *
 * WHY DOUBLY-LINKED LIST OF BUCKETS:
 * 1. getMinKey(): Return any string from front bucket - O(1)
 * 2. getMaxKey(): Return any string from back bucket - O(1)
 * 3. Moving a string from count C to C+1:
 *    - The next bucket either IS C+1 or we need to create it
 *    - Insert after current bucket: O(1) in doubly-linked list
 *    - No traversal needed because we track where each key IS
 *
 * DATA STRUCTURES:
 * 1. std::list<Bucket> buckets: Doubly-linked list of count buckets
 *    - Each bucket has: count, set of keys at that count
 *    - Sorted by count (ascending left to right)
 *
 * 2. std::unordered_map<string, list<Bucket>::iterator> keyToBucket
 *    - Maps each key directly to its bucket
 *    - O(1) to find where any key lives
 *
 * UNDER THE HOOD - Why This Works:
 *
 * inc("a") when "a" has count C:
 * 1. Find bucket via keyToBucket["a"] - O(1)
 * 2. Look at next bucket in list:
 *    - If it has count C+1: Insert "a" there - O(1)
 *    - Otherwise: Create new bucket with count C+1, insert between - O(1)
 * 3. Remove "a" from current bucket - O(1) (set erase)
 * 4. If current bucket is now empty, erase it from list - O(1)
 * 5. Update keyToBucket["a"] to new bucket iterator - O(1)
 *
 * dec("a") is symmetric but goes to previous bucket (count C-1).
 * If count becomes 0, remove key entirely.
 *
 * WHY O(1) FOR ALL OPERATIONS:
 * - inc(key): Hash lookup + constant list/set operations = O(1)
 * - dec(key): Same as inc = O(1)
 * - getMaxKey(): buckets.back().keys.begin() = O(1)
 * - getMinKey(): buckets.front().keys.begin() = O(1)
 *
 * WHY BUCKETS, NOT DIRECT COUNT TRACKING:
 * Direct approach: Map key->count, need to find min/max count.
 * - Finding min/max would require scanning all keys = O(n)
 * - Or maintaining sorted structure = O(log n) operations
 *
 * Bucket approach: Buckets ARE the sorted structure.
 * - But we only create buckets for counts that exist
 * - Moving between adjacent counts is O(1) via list pointers
 *
 * ITERATOR STABILITY:
 * std::list iterators remain valid after:
 * - Insert of other elements
 * - Erase of other elements
 * This is why keyToBucket iterators stay valid when we modify the list.
 * std::vector would invalidate all iterators on insert/erase.
 *
 * COMPLEXITY:
 * - Time: O(1) for inc, dec, getMaxKey, getMinKey
 * - Space: O(n) for n unique keys, plus O(distinct_counts) buckets
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <list>
#include <unordered_map>
#include <unordered_set>

class AllOne {
    struct Bucket {
        int count;
        std::unordered_set<std::string> keys;
    };

    std::list<Bucket> buckets;
    std::unordered_map<std::string, std::list<Bucket>::iterator> keyToBucket;

public:
    AllOne() {
        std::cout << "Created AllOne data structure\n\n";
    }

    void inc(const std::string& key) {
        std::cout << "INC(\"" << key << "\")\n";

        if (!keyToBucket.count(key)) {
            // New key: insert into count=1 bucket at front
            // If front bucket isn't count=1, create it
            if (buckets.empty() || buckets.front().count != 1) {
                buckets.push_front({1, {}});
            }
            buckets.front().keys.insert(key);
            keyToBucket[key] = buckets.begin();
        } else {
            // Existing key: move to next count bucket
            auto curr = keyToBucket[key];
            auto next = std::next(curr);

            // Create bucket for count+1 if needed
            // Check if next bucket exists AND has the right count
            if (next == buckets.end() || next->count != curr->count + 1) {
                next = buckets.insert(next, {curr->count + 1, {}});
            }

            // Move key to next bucket
            next->keys.insert(key);
            keyToBucket[key] = next;

            // Remove from current bucket
            curr->keys.erase(key);
            if (curr->keys.empty()) {
                buckets.erase(curr);
            }
        }

        printState();
    }

    void dec(const std::string& key) {
        std::cout << "DEC(\"" << key << "\")\n";

        if (!keyToBucket.count(key)) {
            std::cout << "  Key not found\n\n";
            return;
        }

        auto curr = keyToBucket[key];

        if (curr->count == 1) {
            // Remove key entirely (count would become 0)
            keyToBucket.erase(key);
        } else {
            // Move to previous count bucket
            auto prev = buckets.end();
            if (curr != buckets.begin()) {
                prev = std::prev(curr);
            }

            // Create bucket for count-1 if needed
            if (curr == buckets.begin() || prev->count != curr->count - 1) {
                prev = buckets.insert(curr, {curr->count - 1, {}});
            }

            // Move key to previous bucket
            prev->keys.insert(key);
            keyToBucket[key] = prev;
        }

        // Remove from current bucket
        curr->keys.erase(key);
        if (curr->keys.empty()) {
            buckets.erase(curr);
        }

        printState();
    }

    std::string getMaxKey() {
        std::string result = buckets.empty() ? "" : *buckets.back().keys.begin();
        std::cout << "GET_MAX_KEY() = \"" << result << "\"\n\n";
        return result;
    }

    std::string getMinKey() {
        std::string result = buckets.empty() ? "" : *buckets.front().keys.begin();
        std::cout << "GET_MIN_KEY() = \"" << result << "\"\n\n";
        return result;
    }

private:
    void printState() {
        std::cout << "  Bucket list: ";
        if (buckets.empty()) {
            std::cout << "(empty)";
        } else {
            bool first = true;
            for (auto& bucket : buckets) {
                if (!first) std::cout << " <-> ";
                std::cout << "[" << bucket.count << ":{";
                bool firstKey = true;
                for (auto& k : bucket.keys) {
                    if (!firstKey) std::cout << ",";
                    std::cout << k;
                    firstKey = false;
                }
                std::cout << "}]";
                first = false;
            }
        }
        std::cout << "\n\n";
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

    AllOne allOne;

    std::string op;
    while (fin >> op) {
        if (op == "inc") {
            std::string key;
            fin >> key;
            allOne.inc(key);
        } else if (op == "dec") {
            std::string key;
            fin >> key;
            allOne.dec(key);
        } else if (op == "max") {
            allOne.getMaxKey();
        } else if (op == "min") {
            allOne.getMinKey();
        }
    }

    return 0;
}
