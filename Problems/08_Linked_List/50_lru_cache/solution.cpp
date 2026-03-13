/**
 * LRU Cache - With State Visualization
 *
 * Compile: clang++ -std=c++11 -o solution solution.cpp
 * Run:     ./solution input1.txt
 *
 * =============================================================================
 * UNDER THE HOOD: WHY HASHMAP + DOUBLY-LINKED LIST?
 * =============================================================================
 *
 * LRU Cache requirements:
 *   1. get(key): Return value if exists, else -1. Mark as recently used. O(1)
 *   2. put(key, value): Insert or update. Evict LRU if at capacity. O(1)
 *
 * Why not just a HashMap?
 *   - HashMap gives O(1) lookup by key
 *   - But how do we track "least recently used"?
 *   - We'd need to scan all entries to find the oldest one: O(N)
 *
 * Why not just a Linked List?
 *   - List can track order (front = most recent, back = least recent)
 *   - Moving an item to front is O(1) IF we have a pointer to it
 *   - But finding an item by key requires scanning: O(N)
 *
 * SOLUTION: Combine both!
 *   - HashMap: key -> pointer to list node (O(1) lookup)
 *   - Doubly-Linked List: maintains access order (O(1) move to front)
 *
 * Data structure layout:
 *
 *   HashMap                     Doubly-Linked List
 *   +-----+------+              (Front = MRU, Back = LRU)
 *   | key | iter |
 *   +-----+------+              +------+     +------+     +------+
 *   |  1  |  *---|------------>| 1:10 |<--->| 3:30 |<--->| 2:20 |
 *   +-----+------+              +------+     +------+     +------+
 *   |  2  |  *---|------------------------------------>
 *   +-----+------+
 *   |  3  |  *---|------------->
 *   +-----+------+
 *
 * Why DOUBLY-linked (not singly-linked)?
 *   - To remove a node from the middle, we need to update:
 *     * prev->next = curr->next
 *     * next->prev = curr->prev
 *   - With singly-linked, finding prev requires O(N) traversal
 *   - With doubly-linked, we have prev directly: O(1)
 *
 * =============================================================================
 * CORE INSIGHT: STD::LIST AND ITERATOR STABILITY
 * =============================================================================
 *
 * std::list is a doubly-linked list with an important property:
 * ITERATORS REMAIN VALID after insertions and other deletions.
 *
 * Why this matters:
 *   - HashMap stores iterators to list nodes
 *   - When we move a node to front, other iterators stay valid
 *   - When we delete the LRU node, other iterators stay valid
 *
 * Compare to std::vector:
 *   - Insertion can cause reallocation, invalidating ALL iterators
 *   - Would need to rebuild entire HashMap after any change
 *
 * std::list memory layout (each node):
 *
 *   +--------+--------+-------------------+
 *   |  prev  |  next  |    data           |
 *   | (8 B)  | (8 B)  | (pair<int,int>)   |
 *   +--------+--------+-------------------+
 *
 * The prev/next pointers point to other nodes, not indices.
 * This is why removing a node doesn't affect other nodes' addresses.
 *
 * =============================================================================
 * POINTER MECHANICS: THE SPLICE OPERATION
 * =============================================================================
 *
 * std::list::splice moves nodes WITHOUT copying or reallocating.
 *
 * cache_.splice(cache_.begin(), cache_, it)
 *
 * Before splice:
 *   List: [A] <-> [B] <-> [C] <-> [D]
 *   We want to move [C] to front.
 *
 * Splice does:
 *   1. Unlink [C]: B->next = D, D->prev = B
 *   2. Link [C] at front: C->next = A, A->prev = C, C->prev = (list head)
 *
 * After splice:
 *   List: [C] <-> [A] <-> [B] <-> [D]
 *
 * This is O(1): just 4-6 pointer updates, regardless of list size.
 * The node [C] doesn't move in memory; only the prev/next pointers change.
 *
 * CRITICAL: The iterator to [C] remains valid because the node is the same!
 * The HashMap doesn't need updating.
 *
 * =============================================================================
 * COMPLEXITY ANALYSIS
 * =============================================================================
 *
 * get(key):
 *   - HashMap lookup: O(1) average
 *   - Move to front (splice): O(1)
 *   - Total: O(1)
 *
 * put(key, value):
 *   - HashMap lookup: O(1) average
 *   - If exists: update value + splice: O(1)
 *   - If new:
 *     - Check capacity: O(1)
 *     - Evict LRU (pop_back + map.erase): O(1)
 *     - Insert at front (emplace_front): O(1)
 *     - Update HashMap: O(1)
 *   - Total: O(1)
 *
 * Space: O(capacity)
 *   - List holds at most 'capacity' nodes
 *   - HashMap holds at most 'capacity' entries
 *
 * =============================================================================
 * WHY NOT OTHER DATA STRUCTURES?
 * =============================================================================
 *
 * TreeMap (std::map)?
 *   - O(log N) operations, not O(1)
 *   - Could order by timestamp, but timestamp lookup is O(log N)
 *
 * Heap (std::priority_queue)?
 *   - O(log N) to update priority (move element)
 *   - Can't efficiently lookup by key
 *
 * Array + HashMap?
 *   - Array doesn't support O(1) removal from middle
 *   - Would need to shift elements: O(N)
 *
 * OrderedDict (Python) / LinkedHashMap (Java)?
 *   - These ARE HashMap + DLL internally!
 *   - Same approach, just built-in to those languages
 *   - C++ doesn't have this built-in, so we build it ourselves
 *
 * =============================================================================
 * INTERVIEW DEEP DIVE: CACHE EVICTION POLICIES
 * =============================================================================
 *
 * LRU (Least Recently Used):
 *   - Evict the item that hasn't been accessed longest
 *   - Good for temporal locality (recent access predicts future access)
 *
 * LFU (Least Frequently Used):
 *   - Evict the item accessed fewest times
 *   - Good when some items are "hot" long-term
 *   - More complex: needs frequency counts + min-frequency tracking
 *
 * FIFO (First In First Out):
 *   - Evict oldest inserted item
 *   - Simpler than LRU (don't need to track access)
 *   - But access doesn't refresh position
 *
 * Random:
 *   - Evict a random item
 *   - Surprisingly good in practice for some workloads
 *   - Simplest to implement: O(1) with no tracking
 *
 * =============================================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <list>

class LRUCache {
private:
    int capacity_;

    // DOUBLY-LINKED LIST: Stores (key, value) pairs
    // Front = Most Recently Used (MRU)
    // Back = Least Recently Used (LRU)
    // std::list is DLL under the hood; each node has prev/next pointers
    std::list<std::pair<int, int>> cache_;

    // HASHMAP: key -> iterator pointing to the list node
    // Iterator is essentially a pointer to the list node
    // Allows O(1) lookup of where each key is in the list
    std::unordered_map<int, std::list<std::pair<int, int>>::iterator> map_;

    void printState() {
        std::cout << "  Cache state (MRU->LRU): [";
        bool first = true;
        for (const auto& p : cache_) {
            if (!first) std::cout << " -> ";
            std::cout << "(" << p.first << ":" << p.second << ")";
            first = false;
        }
        std::cout << "]\n";
        std::cout << "  Size: " << cache_.size() << "/" << capacity_ << "\n";
    }

public:
    LRUCache(int capacity) : capacity_(capacity) {
        std::cout << "Created LRU Cache with capacity " << capacity << "\n\n";
    }

    int get(int key) {
        std::cout << "GET(" << key << "):\n";

        // STEP 1: HashMap lookup - O(1) average
        // Returns iterator to the map entry if found, end() otherwise
        auto it = map_.find(key);

        if (it == map_.end()) {
            // Key not in cache - cache miss
            std::cout << "  X Key " << key << " not found\n";
            printState();
            return -1;
        }

        // STEP 2: Found! Now move to front to mark as recently used
        // it->second is the list iterator (pointer to the list node)
        int value = it->second->second;  // it->second is pair<int,int>*, ->second is value
        std::cout << "  V Found key " << key << " -> value " << value << "\n";
        std::cout << "  Moving to front (mark as recently used)\n";

        // SPLICE: Move the node to front without copying
        // splice(position, source_list, element_iterator)
        // This does O(1) pointer manipulation:
        //   1. Unlinks node from current position
        //   2. Links node at cache_.begin()
        // The iterator remains valid because the node itself doesn't move
        cache_.splice(cache_.begin(), cache_, it->second);

        // Note: map_ doesn't need updating because iterator still valid

        printState();
        return value;
    }

    void put(int key, int value) {
        std::cout << "PUT(" << key << ", " << value << "):\n";

        // STEP 1: Check if key already exists
        auto it = map_.find(key);

        if (it != map_.end()) {
            // KEY EXISTS: Update value and move to front
            std::cout << "  Key " << key << " exists, updating value to " << value << "\n";

            // Update the value in the list node
            it->second->second = value;

            // Move to front (most recently used)
            cache_.splice(cache_.begin(), cache_, it->second);
        } else {
            // KEY DOESN'T EXIST: Need to insert

            // STEP 2: Check if we need to evict
            if (static_cast<int>(cache_.size()) >= capacity_) {
                // EVICTION: Remove the LRU item (back of list)
                int lruKey = cache_.back().first;  // Get key of LRU item
                std::cout << "  ! Cache full! Evicting LRU key " << lruKey << "\n";

                // Remove from HashMap first (need the key before removing from list)
                map_.erase(lruKey);

                // Remove from list - O(1) for doubly-linked list
                cache_.pop_back();
            }

            // STEP 3: Insert new item at front (most recently used)
            std::cout << "  Adding new entry (" << key << ":" << value << ") at front\n";

            // emplace_front constructs the pair in-place at the front
            cache_.emplace_front(key, value);

            // Store iterator to the new front element in HashMap
            // cache_.begin() returns iterator to the element we just added
            map_[key] = cache_.begin();
        }

        printState();
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format:\n";
        std::cerr << "  capacity\n";
        std::cerr << "  put key value | get key\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int capacity;
    fin >> capacity;
    fin.ignore();

    std::cout << "=== LRU CACHE ===\n";
    std::cout << "Data structures: HashMap + Doubly Linked List\n";
    std::cout << "All operations O(1)\n\n";

    LRUCache cache(capacity);

    std::string line;
    int step = 1;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string op;
        iss >> op;

        std::cout << "--- Step " << step++ << " ---\n";

        if (op == "put") {
            int key, value;
            iss >> key >> value;
            cache.put(key, value);
        } else if (op == "get") {
            int key;
            iss >> key;
            int result = cache.get(key);
            std::cout << "  -> Returns: " << result << "\n";
        }
        std::cout << "\n";
    }

    return 0;
}
