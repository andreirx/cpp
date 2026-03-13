/**
 * LRU Cache - Full Implementation
 *
 * Data Structures:
 * - HashMap: key → Node*
 * - Doubly Linked List with dummy head and tail
 *
 * Time: O(1) for get and put
 * Space: O(capacity)
 */

#include <unordered_map>

class LRUCache {
private:
    // Doubly linked list node
    struct Node {
        int key;
        int value;
        Node* prev;
        Node* next;

        Node(int k = 0, int v = 0)
            : key(k), value(v), prev(nullptr), next(nullptr) {}
    };

    int capacity_;
    std::unordered_map<int, Node*> cache_;  // key → Node*

    // Dummy head and tail (sentinels)
    Node* head_;  // head_->next is MRU
    Node* tail_;  // tail_->prev is LRU

    // Remove node from its current position
    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    // Add node right after head (make it MRU)
    void addToHead(Node* node) {
        node->next = head_->next;
        node->prev = head_;
        head_->next->prev = node;
        head_->next = node;
    }

    // Move existing node to head
    void moveToHead(Node* node) {
        removeNode(node);
        addToHead(node);
    }

    // Remove LRU node (before tail)
    Node* popTail() {
        Node* lru = tail_->prev;
        removeNode(lru);
        return lru;
    }

public:
    LRUCache(int capacity) : capacity_(capacity) {
        // Initialize dummy head and tail
        head_ = new Node();
        tail_ = new Node();
        head_->next = tail_;
        tail_->prev = head_;
    }

    ~LRUCache() {
        // Clean up all nodes
        Node* curr = head_;
        while (curr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
    }

    int get(int key) {
        auto it = cache_.find(key);
        if (it == cache_.end()) {
            return -1;  // Key not found
        }

        // Move to head (mark as recently used)
        Node* node = it->second;
        moveToHead(node);
        return node->value;
    }

    void put(int key, int value) {
        auto it = cache_.find(key);

        if (it != cache_.end()) {
            // Key exists: update value and move to head
            Node* node = it->second;
            node->value = value;
            moveToHead(node);
        } else {
            // Key doesn't exist: create new node
            Node* newNode = new Node(key, value);
            cache_[key] = newNode;
            addToHead(newNode);

            // Check capacity
            if (static_cast<int>(cache_.size()) > capacity_) {
                // Evict LRU
                Node* lru = popTail();
                cache_.erase(lru->key);
                delete lru;
            }
        }
    }
};

/*
 * Walkthrough:
 * capacity = 2
 *
 * put(1, 1):
 *   [HEAD] ←→ [1:1] ←→ [TAIL]
 *   cache = {1: node1}
 *
 * put(2, 2):
 *   [HEAD] ←→ [2:2] ←→ [1:1] ←→ [TAIL]
 *   cache = {1: node1, 2: node2}
 *
 * get(1):
 *   Move [1:1] to head
 *   [HEAD] ←→ [1:1] ←→ [2:2] ←→ [TAIL]
 *   Return 1
 *
 * put(3, 3):
 *   Over capacity! Evict LRU (2)
 *   [HEAD] ←→ [3:3] ←→ [1:1] ←→ [TAIL]
 *   cache = {1: node1, 3: node3}
 *
 * get(2):
 *   Not in cache, return -1
 */
