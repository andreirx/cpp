/*******************************************************************************
 * PROBLEM 66: Time Based Key-Value Store
 *
 * CORE INSIGHT:
 * Store multiple values per key, each associated with a timestamp. Retrieve
 * the value at the largest timestamp <= query timestamp. Use HASHMAP for key
 * lookup + SORTED VECTOR for binary search on timestamps.
 *
 * THE DATA STRUCTURE:
 * std::unordered_map<string, vector<pair<timestamp, value>>>
 *
 * For each key, we store a sorted list of (timestamp, value) pairs.
 * Sorted by timestamp (ascending).
 *
 * WHY SORTED VECTOR + BINARY SEARCH:
 * - Timestamps arrive in increasing order (given by problem)
 * - So push_back maintains sorted order automatically - O(1)
 * - Binary search to find largest ts <= target - O(log n)
 *
 * UNDER THE HOOD - upper_bound Binary Search:
 *
 * std::upper_bound finds the first element GREATER than target.
 * To find the largest element <= target:
 * 1. Call upper_bound(target)
 * 2. If result is begin(), no element <= target exists
 * 3. Otherwise, decrement iterator to get the answer
 *
 * Example: [1, 3, 5, 7], target = 4
 *   upper_bound returns iterator to 5 (first > 4)
 *   Decrement: iterator to 3 (largest <= 4)
 *
 * WHY UPPER_BOUND, NOT LOWER_BOUND:
 * - lower_bound: First element >= target
 * - upper_bound: First element > target
 * - We want largest <= target = (upper_bound - 1)
 * - If we used lower_bound, we'd need extra logic for exact matches
 *
 * THE PAIR COMPARISON TRICK:
 * upper_bound on pair<int, string> compares lexicographically:
 *   First by timestamp, then by value.
 * To find "first timestamp > T", we search for pair(T, MAX_STRING).
 * Any pair at timestamp T will be < (T, MAX_STRING).
 * So upper_bound((T, MAX_STRING)) finds first timestamp > T.
 *
 * This code uses '\x7f' (DEL character, ASCII 127) as MAX_STRING[0].
 * Any normal string will be < this in lexicographic order.
 *
 * COMPLEXITY:
 * - set(key, value, timestamp): O(1) amortized (push_back to vector)
 * - get(key, timestamp): O(log n) where n = entries for that key
 * - Space: O(total entries across all keys)
 *
 * ALTERNATIVE APPROACHES:
 * 1. std::map<timestamp, value> per key: O(log n) insert, O(log n) query
 *    Worse for insert since timestamps are increasing anyway.
 *
 * 2. Just vector without binary search: O(n) query (linear scan from end)
 *    Worse for query.
 *
 * EDGE CASES:
 * - Query before any entry: Return ""
 * - Query exact timestamp: Return that value
 * - Key doesn't exist: Return ""
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

class TimeMap {
    // Key -> sorted vector of (timestamp, value) pairs
    // Sorted by timestamp (ascending), maintained automatically since
    // problem guarantees timestamps are strictly increasing
    std::unordered_map<std::string,
        std::vector<std::pair<int, std::string>>> store;

public:
    TimeMap() {
        std::cout << "Created TimeMap\n\n";
    }

    void set(const std::string& key, const std::string& value, int timestamp) {
        // O(1) amortized: Just append since timestamps are increasing
        store[key].emplace_back(timestamp, value);
        std::cout << "SET(\"" << key << "\", \"" << value << "\", " << timestamp << ")\n";
        printKeyHistory(key);
    }

    std::string get(const std::string& key, int timestamp) {
        std::cout << "GET(\"" << key << "\", " << timestamp << ")\n";

        if (!store.count(key)) {
            std::cout << "  Key not found, returning \"\"\n\n";
            return "";
        }

        const auto& vec = store[key];

        // Binary search: Find first element with timestamp > target
        // Use a pair with '\x7f' to be greater than any valid value at same ts
        // This ensures upper_bound finds the first entry AFTER timestamp
        auto it = std::upper_bound(vec.begin(), vec.end(),
            std::make_pair(timestamp, std::string(1, '\x7f')));

        std::cout << "  upper_bound position: " << (it - vec.begin()) << "\n";

        if (it == vec.begin()) {
            // No timestamp <= target exists
            std::cout << "  No timestamp <= " << timestamp << ", returning \"\"\n\n";
            return "";
        }

        // Decrement to get largest timestamp <= target
        --it;
        std::cout << "  Found: ts=" << it->first << ", value=\"" << it->second << "\"\n\n";
        return it->second;
    }

private:
    void printKeyHistory(const std::string& key) {
        std::cout << "  History of \"" << key << "\": [";
        const auto& vec = store[key];
        for (size_t i = 0; i < vec.size(); i++) {
            if (i > 0) std::cout << ", ";
            std::cout << "(" << vec[i].first << ", \"" << vec[i].second << "\")";
        }
        std::cout << "]\n\n";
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

    TimeMap tm;

    std::string op;
    while (fin >> op) {
        if (op == "set") {
            std::string key, value;
            int timestamp;
            fin >> key >> value >> timestamp;
            tm.set(key, value, timestamp);
        } else if (op == "get") {
            std::string key;
            int timestamp;
            fin >> key >> timestamp;
            tm.get(key, timestamp);
        }
    }

    return 0;
}
