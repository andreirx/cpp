/**
 * LRU Cache - Using STL list
 *
 * This is a cleaner implementation using std::list.
 * std::list provides splice() for O(1) move operations.
 *
 * Time: O(1) for get and put
 * Space: O(capacity)
 */

#include <unordered_map>
#include <list>

class LRUCache {
private:
    int capacity_;
    // List of (key, value) pairs. Front = MRU, Back = LRU
    std::list<std::pair<int, int>> cache_;
    // Map from key to iterator in the list
    std::unordered_map<int, std::list<std::pair<int, int>>::iterator> map_;

public:
    LRUCache(int capacity) : capacity_(capacity) {}

    int get(int key) {
        auto it = map_.find(key);
        if (it == map_.end()) {
            return -1;
        }

        // Move to front (MRU)
        // splice transfers element to front without invalidating iterator
        cache_.splice(cache_.begin(), cache_, it->second);
        return it->second->second;  // Return value
    }

    void put(int key, int value) {
        auto it = map_.find(key);

        if (it != map_.end()) {
            // Update existing
            it->second->second = value;
            cache_.splice(cache_.begin(), cache_, it->second);
        } else {
            // Add new
            if (static_cast<int>(cache_.size()) >= capacity_) {
                // Evict LRU (back of list)
                int lruKey = cache_.back().first;
                cache_.pop_back();
                map_.erase(lruKey);
            }

            cache_.emplace_front(key, value);
            map_[key] = cache_.begin();
        }
    }
};

/*
 * std::list::splice():
 *
 * splice(pos, list, it) moves element at 'it' to position 'pos'
 * This is O(1) and doesn't invalidate iterators to other elements.
 *
 * Perfect for LRU: just splice to front on every access!
 *
 * Trade-off vs manual implementation:
 * - Cleaner code
 * - Slightly more overhead (pair wrapper, iterator)
 * - Same O(1) complexity
 */

/*
 * Iterator stability in std::list:
 *
 * list::splice does NOT invalidate iterators.
 * This is why we can store iterators in the map.
 *
 * vector would invalidate iterators on modification,
 * so we couldn't use this approach with vector.
 */
