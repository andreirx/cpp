## Advanced O(1) Data Structures (System Design Primitives)

These problems are not merely algorithmic; they are micro-architecture design challenges. They require composing STL containers to bypass their individual limitations (e.g., combining a Hash Map's lookup with a Linked List's ordering).

---

### 1. LFU Cache (Least Frequently Used)
**Requirement:** O(1) `get` and `put`. Evict least frequent; tie-break with least recent.
**Architecture:**
*   **Frequencies:** A Hash Map mapping `Frequency -> DoublyLinkedList<Key>`.
*   **Positions:** A Hash Map mapping `Key -> Iterator` (pointing inside the lists above).
*   **Values:** A Hash Map mapping `Key -> {Value, Frequency}`.
*   **MinFreq:** An integer tracking the minimum frequency in the system to allow O(1) eviction.

**C++11 Implementation Strategy:**
We use `std::list` for the doubly linked list. The critical trick is maintaining `minFreq`. When a key is accessed, we move it from `freq` list to `freq + 1` list. If `freq` list becomes empty and `freq == minFreq`, we increment `minFreq`.

```cpp
#include <unordered_map>
#include <list>
#include <iterator>

class LFUCache {
    int capacity;
    int minFreq;
    
    // Key -> {Value, Freq}
    std::unordered_map<int, std::pair<int, int>> keyValFreq; 
    
    // Freq -> List of Keys (Front is MRU, Back is LRU for that freq)
    std::unordered_map<int, std::list<int>> freqList; 
    
    // Key -> Iterator to the node in freqList
    std::unordered_map<int, std::list<int>::iterator> keyIter;

public:
    LFUCache(int capacity) : capacity(capacity), minFreq(0) {}

    int get(int key) {
        if (keyValFreq.find(key) == keyValFreq.end()) return -1;
        
        // Update frequency
        updateFreq(key);
        return keyValFreq[key].first;
    }

    void put(int key, int value) {
        if (capacity == 0) return;

        if (keyValFreq.find(key) != keyValFreq.end()) {
            keyValFreq[key].first = value;
            updateFreq(key);
            return;
        }

        if (keyValFreq.size() >= capacity) {
            // Evict LFU (and LRU if tie)
            // The back of the list is the LRU for that frequency
            int evictKey = freqList[minFreq].back();
            freqList[minFreq].pop_back();
            keyValFreq.erase(evictKey);
            keyIter.erase(evictKey);
        }

        // Insert new key
        minFreq = 1;
        keyValFreq[key] = {value, 1};
        freqList[1].push_front(key);
        keyIter[key] = freqList[1].begin();
    }

private:
    void updateFreq(int key) {
        int currFreq = keyValFreq[key].second;
        
        // Remove from current freq list
        freqList[currFreq].erase(keyIter[key]);
        
        // Update minFreq if necessary
        if (freqList[currFreq].empty()) {
            freqList.erase(currFreq); // Cleanup empty list
            if (minFreq == currFreq) minFreq++;
        }
        
        // Move to next freq list
        int nextFreq = currFreq + 1;
        keyValFreq[key].second = nextFreq;
        freqList[nextFreq].push_front(key);
        keyIter[key] = freqList[nextFreq].begin();
    }
};
```

---

### 2. Insert Delete GetRandom O(1)
**Requirement:** Strict O(1) average time.
**Challenge:** Arrays allow O(1) random access but O(N) deletion (shifting). Hash Maps allow O(1) deletion but no random access.
**Solution:** The "Swap-and-Pop" Idiom.
1.  Store values in `std::vector` (for random index access).
2.  Store `Value -> Index` in `std::unordered_map`.
3.  **Delete:** Swap the target element with the *last* element of the vector. Update the map index for the moved element. Pop the back.

```cpp
#include <vector>
#include <unordered_map>
#include <cstdlib> // for rand()

class RandomizedSet {
    std::vector<int> nums;
    std::unordered_map<int, int> valToIndex;

public:
    RandomizedSet() {}

    bool insert(int val) {
        if (valToIndex.count(val)) return false;
        
        nums.push_back(val);
        valToIndex[val] = nums.size() - 1;
        return true;
    }

    bool remove(int val) {
        if (!valToIndex.count(val)) return false;

        int indexToRemove = valToIndex[val];
        int lastVal = nums.back();

        // Swap Logic:
        // 1. Move lastVal to the hole
        nums[indexToRemove] = lastVal;
        valToIndex[lastVal] = indexToRemove;

        // 2. Remove the last element
        nums.pop_back();
        valToIndex.erase(val);
        
        return true;
    }

    int getRandom() {
        return nums[rand() % nums.size()];
    }
};
```

---

### 3. All O`one` Data Structure
**Requirement:** Increment/Decrement Key count, GetMax, GetMin in O(1).
**Architecture:**
*   **Buckets:** A Doubly Linked List where each node represents a `Count` and contains a `Set` of keys with that count. Sorted by count.
*   **Mapping:** `unordered_map<Key, Iterator_to_Bucket>`.

**Implementation Nuance:**
When incrementing, move key from `CurrentBucket` to `NextBucket`. If `NextBucket` (count+1) doesn't exist, create it. `std::list::insert` inserts *before*, so to insert *after*, use `std::next(it)`.

```cpp
#include <unordered_map>
#include <unordered_set>
#include <list>
#include <string>

class AllOne {
    struct Bucket {
        int count;
        std::unordered_set<std::string> keys;
    };

    std::list<Bucket> buckets;
    std::unordered_map<std::string, std::list<Bucket>::iterator> bucketOfKey;

public:
    void inc(std::string key) {
        // If key doesn't exist, insert into count=1 bucket
        if (!bucketOfKey.count(key)) {
            if (buckets.empty() || buckets.front().count != 1) {
                buckets.push_front({1, {}});
            }
            buckets.front().keys.insert(key);
            bucketOfKey[key] = buckets.begin();
            return;
        }

        // Key exists, move to next bucket
        auto curr = bucketOfKey[key];
        auto next = std::next(curr);
        
        if (next == buckets.end() || next->count != curr->count + 1) {
            next = buckets.insert(next, {curr->count + 1, {}});
        }
        
        next->keys.insert(key);
        bucketOfKey[key] = next;
        
        curr->keys.erase(key);
        if (curr->keys.empty()) buckets.erase(curr);
    }

    void dec(std::string key) {
        if (!bucketOfKey.count(key)) return;

        auto curr = bucketOfKey[key];
        auto prev = buckets.end(); 
        if (curr != buckets.begin()) prev = std::prev(curr);

        bucketOfKey.erase(key); // Assuming removal unless moved

        if (curr->count > 1) {
            if (curr == buckets.begin() || prev->count != curr->count - 1) {
                prev = buckets.insert(curr, {curr->count - 1, {}});
            }
            prev->keys.insert(key);
            bucketOfKey[key] = prev;
        }

        curr->keys.erase(key);
        if (curr->keys.empty()) buckets.erase(curr);
    }

    std::string getMaxKey() {
        return buckets.empty() ? "" : *buckets.back().keys.begin();
    }

    std::string getMinKey() {
        return buckets.empty() ? "" : *buckets.front().keys.begin();
    }
};
```

---

### 4. Time Based Key-Value Store
**Requirement:** `set(key, val, time)`, `get(key, time)`. Get returns value at `time_prev <= time`.
**Logic:** Since `set` calls are strictly chronological (usually), the storage for each key is sorted. Use `upper_bound`.

```cpp
#include <unordered_map>
#include <vector>
#include <string>
#include <algorithm>

class TimeMap {
    // Key -> Vector of {Timestamp, Value}
    std::unordered_map<std::string, std::vector<std::pair<int, std::string>>> store;

public:
    void set(std::string key, std::string value, int timestamp) {
        store[key].push_back({timestamp, value});
    }

    std::string get(std::string key, int timestamp) {
        if (!store.count(key)) return "";

        const auto& vec = store[key];

        // Binary Search: Find first element > timestamp
        // Compare pair with int? Need custom comparator or dummy pair.
        // Easiest: Use a dummy pair with MAX string so strictly >
        auto it = std::upper_bound(vec.begin(), vec.end(), 
            std::make_pair(timestamp, std::string(1, (char)127)));

        if (it == vec.begin()) return "";
        
        // Move back one step to get <= timestamp
        return std::prev(it)->second;
    }
};
```

---

### 5. Snapshot Array
**Requirement:** `set(index, val)`, `snap()`, `get(index, snap_id)`.
**Optimization:** Storing a full copy on `snap()` is O(N) memory/time. Too slow. We store **Deltas**.
**Structure:** `vector<vector<pair<snap_id, value>>>`.
**Logic:** `get` performs binary search on the history of *that specific index*.

```cpp
#include <vector>
#include <algorithm>
#include <map>

class SnapshotArray {
    int snapId = 0;
    // Index -> List of {SnapID, Value}
    std::vector<std::vector<std::pair<int, int>>> history;

public:
    SnapshotArray(int length) {
        history.resize(length);
        // Initialize all indices with 0 at snap -1 or handle in get
        for(auto& h : history) {
            h.push_back({-1, 0});
        }
    }

    void set(int index, int val) {
        // Optimization: If value at current snapId already exists, overwrite it.
        // Otherwise, push new entry.
        if (history[index].back().first == snapId) {
            history[index].back().second = val;
        } else {
            history[index].push_back({snapId, val});
        }
    }

    int snap() {
        return snapId++;
    }

    int get(int index, int snap_id) {
        const auto& vec = history[index];
        // Find iterator to first element with ID > snap_id
        auto it = std::upper_bound(vec.begin(), vec.end(), std::make_pair(snap_id, 2000000000));
        
        // Return the element just before it (closest snap_id <= requested)
        return std::prev(it)->second;
    }
};
```

### Summary of Advanced Structures

| Problem | STL Primitives | Key Technique | Complexity |
| :--- | :--- | :--- | :--- |
| **LFU Cache** | `unordered_map` + `list` | Iterator Map. Direct access to list nodes. | O(1) |
| **Random Set** | `unordered_map` + `vector` | Swap-and-Pop. | O(1) |
| **All O`one`** | `list<Bucket>` + `unordered_map` | Bucket List. Move keys between buckets. | O(1) |
| **Time Map** | `unordered_map` + `vector` | Binary Search (`upper_bound`). | O(\log N_{key}) |
| **Snapshot** | `vector<vector<pair>>` | Delta Storage + Binary Search. | O(\log N_{snaps}) |
