/**
 * Hash Table Implementation - Separate Chaining with State Visualization
 *
 * ============================================================================
 * UNDER THE HOOD: Memory Layout
 * ============================================================================
 *
 * The hash table is a contiguous array of buckets (std::vector):
 *
 *     buckets (std::vector<std::list<...>>)
 *     ┌─────────────────────────────────────────────────────────────┐
 *     │ [0]        [1]        [2]        [3]    ...    [capacity-1] │
 *     │  │          │          │          │                │        │
 *     │  ▼          ▼          ▼          ▼                ▼        │
 *     │ list       list       list       list            list       │
 *     │  │          ∅          │          ∅               ∅        │
 *     │  ▼                     ▼                                    │
 *     │(k,v)──►(k,v)        (k,v)                                   │
 *     └─────────────────────────────────────────────────────────────┘
 *
 * Each bucket is a std::list (doubly-linked list) of (key, value) pairs.
 * WHY list? O(1) insertion/deletion anywhere, no invalidation of iterators.
 *
 * ============================================================================
 * HOW: Hash Function
 * ============================================================================
 *
 * hash(key) = ((key % capacity) + capacity) % capacity
 *
 * The double modulo handles negative keys:
 *   - key = -5, capacity = 7
 *   - (-5 % 7) = -5  (C++ preserves sign of dividend)
 *   - (-5 + 7) % 7 = 2
 *
 * This maps ANY integer to range [0, capacity-1].
 *
 * ============================================================================
 * WHY: Separate Chaining
 * ============================================================================
 *
 * When hash(k1) == hash(k2) for k1 != k2 (collision):
 *   - Open Addressing: probe for next empty slot (cache-friendly but complex)
 *   - Separate Chaining: append to linked list (simple, handles clustering well)
 *
 * Trade-offs:
 *   - Chaining: extra memory for pointers, but simple deletion
 *   - Open Addressing: better cache locality, but tombstone issues on delete
 *
 * ============================================================================
 * WHY: Load Factor & Resizing
 * ============================================================================
 *
 * Load Factor (α) = size / capacity
 *
 * Expected chain length = α (assuming uniform hashing)
 *
 * When α > 0.75:
 *   - Average chain length degrades lookups from O(1) toward O(n/capacity)
 *   - Double capacity to reduce α by half
 *   - Rehash ALL elements (their bucket index changes because hash uses capacity)
 *
 * Amortized cost of n insertions with doubling: O(n)
 *   - Resize at n/2, n/4, n/8, ... elements
 *   - Total rehashing work: n/2 + n/4 + n/8 + ... < n
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 *
 * Average case (uniform hashing, α ≤ 0.75):
 *   - put():    O(1) - hash + list traversal (expected length ≈ α)
 *   - get():    O(1) - hash + list traversal
 *   - remove(): O(1) - hash + list traversal + list erase (O(1) for list)
 *
 * Worst case (all keys hash to same bucket):
 *   - All operations: O(n)
 *
 * Space: O(n) for n key-value pairs, plus O(capacity) for bucket array
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <list>      // Doubly-linked list: O(1) insert/erase anywhere
#include <vector>    // Dynamic array: O(1) random access
#include <utility>   // std::pair

class HashTable {
    /**
     * MEMORY LAYOUT:
     *
     * buckets is a std::vector, which internally holds:
     *   - pointer to heap-allocated array of std::list objects
     *   - size (current number of elements)
     *   - capacity (allocated slots)
     *
     * Each std::list internally holds:
     *   - pointer to first node
     *   - pointer to last node
     *   - size counter
     *
     * Each list node holds:
     *   - prev pointer (8 bytes on 64-bit)
     *   - next pointer (8 bytes)
     *   - data: std::pair<int, int> (8 bytes)
     *
     * Total overhead per entry: ~24 bytes for list node structure
     * This is the cost of O(1) deletion.
     */
    std::vector<std::list<std::pair<int, int>>> buckets;

    int size;              // Current number of key-value pairs
    int capacity;          // Number of buckets
    double maxLoadFactor;  // Threshold for resize (typically 0.75)

    /**
     * HASH FUNCTION
     *
     * Maps any integer to bucket index [0, capacity-1].
     *
     * Double modulo trick handles negative integers:
     * C++ modulo can return negative value if dividend is negative.
     * Adding capacity before second modulo guarantees positive result.
     *
     * Example: hash(-5) with capacity=7
     *   (-5 % 7) = -5  (C++ behavior)
     *   (-5 + 7) = 2
     *   2 % 7 = 2      (bucket index)
     *
     * NOTE: A production hash table would use a better hash function
     * (e.g., murmur3, xxHash) to reduce clustering. Simple modulo
     * works poorly when keys have patterns (e.g., all multiples of 7).
     */
    int hash(int key) {
        return ((key % capacity) + capacity) % capacity;
    }

    /**
     * RESIZE (REHASH) OPERATION
     *
     * WHY: When load factor exceeds threshold, performance degrades.
     *      Expected chain length = α = size/capacity.
     *      If α = 2, average lookup scans 2 nodes. Too slow.
     *
     * HOW:
     * 1. Save old buckets array
     * 2. Create new array with 2x capacity
     * 3. Re-insert every key-value pair
     *    - CRITICAL: hash(key) returns DIFFERENT bucket for new capacity
     *    - Must recompute bucket for every entry
     *
     * COST: O(n) to rehash n elements
     *
     * AMORTIZED ANALYSIS:
     * If we insert n elements, resize happens at sizes 1, 2, 4, 8, ...
     * Total rehashing: 1 + 2 + 4 + ... + n/2 < n
     * So n insertions cost O(n) total → O(1) amortized per insert.
     */
    void resize() {
        std::cout << "  RESIZING: " << capacity << " -> " << capacity * 2 << "\n";
        int oldCapacity = capacity;
        capacity *= 2;

        // std::move transfers ownership of internal list data without copying.
        // After move, oldBuckets owns the data; buckets is empty but valid.
        std::vector<std::list<std::pair<int, int>>> oldBuckets = std::move(buckets);

        // Reinitialize buckets with new capacity.
        // assign() clears existing content and creates 'capacity' empty lists.
        buckets.assign(capacity, {});
        size = 0;  // Will be recomputed by putInternal

        // Rehash all existing entries.
        // Their bucket index will change because hash() uses new capacity.
        for (auto& bucket : oldBuckets) {
            for (auto& kv : bucket) {
                putInternal(kv.first, kv.second, false);
            }
        }
    }

    /**
     * INTERNAL PUT (no resize check, optional verbose)
     *
     * HOW IT WORKS:
     * 1. Compute bucket index via hash function
     * 2. Linear scan the chain (linked list) for existing key
     *    - If found: update value in place, return
     * 3. If not found: append new (key, value) to end of chain
     *
     * WHY linear scan works:
     * With load factor ≤ 0.75, expected chain length ≈ 0.75.
     * Most chains have 0 or 1 elements → O(1) average lookup.
     *
     * WHY append to end (not front):
     * Either works for correctness. Front insertion (push_front) is
     * marginally faster but affects iteration order. We use push_back
     * for predictable ordering in visualization.
     */
    void putInternal(int key, int value, bool verbose) {
        int idx = hash(key);

        // Linear search through chain for existing key
        for (auto& kv : buckets[idx]) {
            if (kv.first == key) {
                // Key exists: update value in place
                if (verbose) {
                    std::cout << "  Key " << key << " exists at bucket " << idx
                              << ", updating value " << kv.second << " -> " << value << "\n";
                }
                kv.second = value;
                return;  // No size change
            }
        }

        // Key not found: insert new entry
        if (verbose) {
            std::cout << "  hash(" << key << ") = " << idx << "\n";
            if (!buckets[idx].empty()) {
                // Collision: bucket already has entries
                std::cout << "  Collision! Bucket " << idx << " has "
                          << buckets[idx].size() << " element(s)\n";
            }
            std::cout << "  Inserting (" << key << ", " << value << ") at bucket " << idx << "\n";
        }

        // std::list::push_back is O(1) - appends new node at tail
        buckets[idx].push_back({key, value});
        size++;
    }

public:
    /**
     * CONSTRUCTOR
     *
     * WHY prime initial capacity?
     * Prime numbers reduce clustering for certain key patterns.
     * If keys are all multiples of 4 and capacity is 8, they all
     * hash to buckets 0 or 4. Prime capacity spreads them better.
     *
     * 0.75 load factor is a common choice balancing:
     *   - Space efficiency (higher α = less wasted buckets)
     *   - Time efficiency (lower α = shorter chains)
     */
    HashTable(int initialCapacity = 7) : size(0), capacity(initialCapacity), maxLoadFactor(0.75) {
        // vector::resize allocates and default-constructs 'capacity' empty lists
        buckets.resize(capacity);
        std::cout << "Created HashTable with capacity " << capacity << "\n";
        std::cout << "Max load factor: " << maxLoadFactor << "\n\n";
    }

    /**
     * PUT OPERATION
     *
     * 1. Insert or update the key-value pair
     * 2. Check load factor
     * 3. Resize if threshold exceeded
     *
     * COMPLEXITY:
     * - Average: O(1) for insert + O(1) amortized for resize
     * - Worst case single operation: O(n) during resize
     */
    void put(int key, int value) {
        std::cout << "PUT(" << key << ", " << value << ")\n";

        putInternal(key, value, true);

        double loadFactor = (double)size / capacity;
        std::cout << "  Load factor: " << size << "/" << capacity
                  << " = " << loadFactor << "\n";

        if (loadFactor > maxLoadFactor) {
            resize();
        }

        printState();
    }

    /**
     * GET OPERATION
     *
     * HOW:
     * 1. Hash key to find bucket index
     * 2. Linear scan chain for matching key
     * 3. Return value if found, -1 if not
     *
     * WHY linear scan:
     * Within a bucket, we have no ordering - must check each entry.
     * With good hash function and α ≤ 0.75, chain is typically 0-1 elements.
     *
     * COMPLEXITY:
     * - Average: O(1) - expected chain length is α
     * - Worst: O(n) - all keys in same bucket
     */
    int get(int key) {
        std::cout << "GET(" << key << ")\n";
        int idx = hash(key);
        std::cout << "  hash(" << key << ") = " << idx << "\n";

        int probes = 0;  // Count comparisons for educational output
        for (auto& kv : buckets[idx]) {
            probes++;
            if (kv.first == key) {
                std::cout << "  Found after " << probes << " probe(s): value = " << kv.second << "\n\n";
                return kv.second;
            }
        }

        std::cout << "  Not found after " << probes << " probe(s)\n\n";
        return -1;
    }

    /**
     * REMOVE OPERATION
     *
     * HOW:
     * 1. Hash key to find bucket index
     * 2. Linear scan chain for matching key
     * 3. If found, erase from list
     *
     * WHY std::list for chains:
     * list::erase() is O(1) given an iterator - just update prev/next pointers.
     * If we used std::vector for chains, erase would be O(k) for chain length k
     * because elements after the erased one must shift.
     *
     * COMPLEXITY: O(1) average
     */
    void remove(int key) {
        std::cout << "REMOVE(" << key << ")\n";
        int idx = hash(key);
        std::cout << "  hash(" << key << ") = " << idx << "\n";

        auto& bucket = buckets[idx];  // Reference to avoid copy

        // Iterate with explicit iterator to use erase()
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->first == key) {
                std::cout << "  Found and removing (" << it->first << ", " << it->second << ")\n";

                // list::erase(iterator) is O(1):
                // 1. Update prev->next to skip this node
                // 2. Update next->prev to skip this node
                // 3. Delete the node
                bucket.erase(it);
                size--;
                printState();
                return;
            }
        }

        std::cout << "  Key not found, nothing to remove\n\n";
    }

    /**
     * DEBUG: Print entire hash table state
     *
     * Shows each bucket and its chain contents.
     * Useful for understanding collision patterns and load distribution.
     */
    void printState() {
        std::cout << "  State (size=" << size << ", capacity=" << capacity << "):\n";
        for (int i = 0; i < capacity; i++) {
            std::cout << "    [" << i << "]: ";
            if (buckets[i].empty()) {
                std::cout << "(empty)";
            } else {
                bool first = true;
                for (auto& kv : buckets[i]) {
                    if (!first) std::cout << " -> ";  // Chain visualization
                    std::cout << "(" << kv.first << "," << kv.second << ")";
                    first = false;
                }
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }
};

/**
 * MAIN: Interactive hash table operations from file
 *
 * Input format:
 *   put <key> <value>   - insert or update
 *   get <key>           - lookup
 *   remove <key>        - delete
 */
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

    HashTable ht(7);  // Start with prime number capacity

    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;

        // std::istringstream wraps string for stream-style parsing
        std::istringstream iss(line);
        std::string op;
        iss >> op;

        if (op == "put") {
            int key, value;
            iss >> key >> value;
            ht.put(key, value);
        } else if (op == "get") {
            int key;
            iss >> key;
            int result = ht.get(key);
            std::cout << "  Returned: " << result << "\n\n";
        } else if (op == "remove") {
            int key;
            iss >> key;
            ht.remove(key);
        }
    }

    return 0;
}
