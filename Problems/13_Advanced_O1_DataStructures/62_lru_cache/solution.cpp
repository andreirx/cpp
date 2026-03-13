/*******************************************************************************
 * PROBLEM 62: LRU Cache
 *
 * KEY/VALUE SEMANTICS:
 * - key: Resource identifier (e.g., page ID, texture ID, query hash)
 * - value: Cached data for that resource (e.g., content, pixel data, result)
 *
 * Example: GPU texture cache where key=textureID, value=VRAM address.
 * When user pans viewport, recently-viewed textures stay; oldest get evicted.
 *
 * CORE INSIGHT:
 * Compose HashMap + Doubly Linked List to achieve O(1) for both operations:
 * - HashMap: O(1) key lookup
 * - Doubly Linked List: O(1) move-to-front (with iterator/pointer)
 *
 * THE DATA STRUCTURE:
 * ┌─────────────────────────────────────────────────────────────────┐
 * │  HashMap<key, list::iterator>                                  │
 * │  ┌─────┬─────┬─────┐                                          │
 * │  │ k1  │ k2  │ k3  │ → store iterators pointing into list     │
 * │  └──┬──┴──┬──┴──┬──┘                                          │
 * │     │     │     │                                              │
 * │     ▼     ▼     ▼                                              │
 * │  ┌───────────────────────────────────────────────────────────┐│
 * │  │ HEAD ↔ [k1,v1] ↔ [k2,v2] ↔ [k3,v3] ↔ TAIL                ││
 * │  │ (MRU)                                (LRU - evict here)   ││
 * │  └───────────────────────────────────────────────────────────┘│
 * └─────────────────────────────────────────────────────────────────┘
 *
 * UNDER THE HOOD - Why std::list::splice is critical:
 *
 * BAD approach (erase + push_front):
 *   1. erase(it) → triggers ~Node() destructor, frees memory
 *   2. push_front(val) → triggers new allocation, constructs Node
 *   Result: 2 system calls (free + malloc), cache pollution
 *
 * GOOD approach (splice):
 *   1. Unlink node from current position (4 pointer assignments)
 *   2. Link node at new position (4 pointer assignments)
 *   Result: 8 pointer assignments, ZERO memory operations
 *
 * COMPLEXITY:
 * - get(): O(1) - hash lookup + splice
 * - put(): O(1) amortized - hash insert + list operations
 * - Space: O(capacity)
 *
 * THREAD SAFETY ESCALATION (for interview discussion):
 * Level 1: Single mutex - serializes all access, poor concurrency
 * Level 2: Reader-writer lock - DOESN'T HELP (get modifies list order)
 * Level 3: Lock striping - shard cache by hash(key) % N, each shard has mutex
 * Level 4: Lock-free - hazard pointers / epoch-based reclamation (advanced)
 *
 * MEMORY OPTIMIZATION (for interview discussion):
 * Problem: std::list allocates each node separately → heap fragmentation
 * Solution: Pre-allocate node pool, use indices instead of pointers
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <list>
#include <unordered_map>

/**
 * LRU Cache using std::list with splice optimization.
 *
 * Key implementation details:
 * 1. list<pair<int,int>> stores (key, value) pairs
 *    - Front of list = Most Recently Used (MRU)
 *    - Back of list = Least Recently Used (LRU)
 *
 * 2. unordered_map<int, list::iterator> stores key → iterator
 *    - Iterator remains valid through splice operations
 *    - Iterator invalidated only when element is erased
 *
 * 3. splice() moves element to front WITHOUT allocation
 *    - This is the KEY OPTIMIZATION that separates good from great
 */
class LRUCache {
    int capacity;
    std::list<std::pair<int, int>> cache;  // (key, value), front=MRU, back=LRU
    std::unordered_map<int, std::list<std::pair<int, int>>::iterator> lookup;

public:
    LRUCache(int cap) : capacity(cap) {
        std::cout << "Created LRUCache with capacity " << cap << "\n\n";
    }

    int get(int key) {
        std::cout << "GET(" << key << "): ";

        auto it = lookup.find(key);
        if (it == lookup.end()) {
            std::cout << "NOT FOUND, returning -1\n";
            printState();
            return -1;
        }

        /**
         * CRITICAL: Use splice instead of erase+push_front
         *
         * splice(pos, list, it) moves element at 'it' to position 'pos'
         * in O(1) time with ZERO memory allocation.
         *
         * Under the hood, it just reassigns 6 pointers:
         * - Unlink: it->prev->next = it->next; it->next->prev = it->prev;
         * - Relink: (similar for new position)
         */
        cache.splice(cache.begin(), cache, it->second);

        int value = it->second->second;
        std::cout << "FOUND value=" << value << ", moved to front (MRU)\n";
        printState();
        return value;
    }

    void put(int key, int value) {
        std::cout << "PUT(" << key << ", " << value << "): ";

        auto it = lookup.find(key);

        if (it != lookup.end()) {
            // Key exists - update value and move to front
            it->second->second = value;
            cache.splice(cache.begin(), cache, it->second);
            std::cout << "UPDATED existing key, moved to front\n";
            printState();
            return;
        }

        // New key - check if eviction needed
        if (cache.size() >= static_cast<size_t>(capacity)) {
            /**
             * Evict LRU (back of list)
             *
             * IMPORTANT: We store key in the list pair so we can
             * remove from the map. Without key, we couldn't find
             * which map entry to erase.
             */
            int evictKey = cache.back().first;
            std::cout << "EVICTING key=" << evictKey << " (LRU), ";

            lookup.erase(evictKey);  // Remove from map first
            cache.pop_back();        // Then remove from list
        }

        // Insert new element at front (MRU position)
        cache.emplace_front(key, value);
        lookup[key] = cache.begin();

        std::cout << "INSERTED at front (MRU)\n";
        printState();
    }

    void printState() {
        std::cout << "  List (MRU→LRU): [";
        bool first = true;
        for (const auto& p : cache) {
            if (!first) std::cout << " ← ";
            std::cout << p.first << ":" << p.second;
            first = false;
        }
        std::cout << "]\n";

        std::cout << "  Map entries: " << lookup.size()
                  << ", List size: " << cache.size() << "\n\n";
    }
};

/**
 * Alternative implementation using manual node management.
 * Shown for comparison - demonstrates the underlying mechanics.
 *
 * Pros: No STL overhead, full control
 * Cons: Must manage memory manually, more code
 */
class LRUCacheManual {
    struct Node {
        int key, value;
        Node *prev, *next;
        Node(int k = 0, int v = 0) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };

    int capacity;
    std::unordered_map<int, Node*> cache;
    Node *head, *tail;  // Dummy sentinels

    void remove(Node* node) {
        // Unlink from doubly linked list
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void insertAfterHead(Node* node) {
        // Link after head (MRU position)
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

    void moveToHead(Node* node) {
        remove(node);
        insertAfterHead(node);
    }

public:
    LRUCacheManual(int cap) : capacity(cap) {
        // Dummy head and tail simplify edge cases
        head = new Node();
        tail = new Node();
        head->next = tail;
        tail->prev = head;
    }

    ~LRUCacheManual() {
        // Clean up all nodes
        Node* curr = head;
        while (curr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
    }

    int get(int key) {
        auto it = cache.find(key);
        if (it == cache.end()) return -1;
        moveToHead(it->second);
        return it->second->value;
    }

    void put(int key, int value) {
        auto it = cache.find(key);
        if (it != cache.end()) {
            it->second->value = value;
            moveToHead(it->second);
            return;
        }

        Node* node = new Node(key, value);
        cache[key] = node;
        insertAfterHead(node);

        if (cache.size() > static_cast<size_t>(capacity)) {
            Node* lru = tail->prev;
            remove(lru);
            cache.erase(lru->key);
            delete lru;
        }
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

    /**
     * Input format:
     * Line 1: capacity
     * Following lines: operation arg1 [arg2]
     *   - get key
     *   - put key value
     */
    int capacity;
    fin >> capacity;

    LRUCache cache(capacity);

    std::string op;
    while (fin >> op) {
        if (op == "get") {
            int key;
            fin >> key;
            int result = cache.get(key);
            std::cout << "  → Result: " << result << "\n\n";
        } else if (op == "put") {
            int key, value;
            fin >> key >> value;
            cache.put(key, value);
        }
    }

    std::cout << "=== Final State ===\n";
    cache.printState();

    return 0;
}
