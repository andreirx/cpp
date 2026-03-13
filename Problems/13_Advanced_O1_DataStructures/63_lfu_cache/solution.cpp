/*******************************************************************************
 * PROBLEM 63: LFU Cache (Least Frequently Used)
 *
 * KEY/VALUE SEMANTICS:
 * - key: Resource identifier (e.g., video chunk ID, API endpoint hash)
 * - value: Cached data for that resource (e.g., media data, JSON response)
 * - frequency: Access count - how many times get() was called for this key
 *
 * Example: CDN cache where key=videoChunkID, value=chunkData.
 * A viral video (freq=10000) stays cached even during brief lulls.
 * A rarely-viewed video (freq=2) gets evicted first when capacity is reached.
 *
 * CORE INSIGHT:
 * LFU evicts the element with the smallest access frequency. When multiple
 * elements share the minimum frequency, evict the Least Recently Used among
 * them. This requires tracking BOTH frequency AND recency within each
 *frequency.
 *
 * THE 3-HASHMAP APPROACH:
 * 1. keyValFreq: key -> {value, frequency}
 *    - O(1) lookup of value and current frequency
 *
 * 2. freqList: frequency -> doubly-linked list of keys
 *    - All keys at the same frequency grouped together
 *    - Within each list: front = MRU, back = LRU for that frequency
 *    - Eviction target: back of list at minFreq
 *
 * 3. keyIter: key -> iterator into freqList
 *    - O(1) removal from middle of linked list
 *    - std::list iterators remain valid after insert/erase of OTHER elements
 *
 * UNDER THE HOOD - The Bucket Linked List:
 * Picture frequency buckets as vertical columns:
 *
 *   freq=1      freq=2      freq=3
 *   ------      ------      ------
 *   key_A       key_C       key_E
 *   key_B       key_D
 *   (back=LRU)
 *
 * When key_A is accessed:
 * - Remove from freq=1 list (O(1) via saved iterator)
 * - Insert at FRONT of freq=2 list (O(1))
 * - Update keyIter[key_A] to new iterator
 * - If freq=1 list becomes empty AND minFreq was 1, increment minFreq
 *
 * WHY O(1) FOR ALL OPERATIONS:
 * - get(key): HashMap lookup + move within/between lists = O(1)
 * - put(key, val):
 *   - If exists: Update value + same as get = O(1)
 *   - If new and full: Evict back of freqList[minFreq] = O(1)
 *   - Insert into freqList[1] front = O(1)
 *
 * CRITICAL INVARIANT - minFreq:
 * - Always points to the frequency bucket containing eviction candidates
 * - On put() of new key: minFreq = 1 (new key has freq 1)
 * - On get()/access: If we empty the minFreq bucket, minFreq++
 *   (The accessed key moved to minFreq+1, so that's the new minimum)
 *
 * WHY std::list (DOUBLY-LINKED LIST):
 * - Erase from middle: O(1) with iterator (no shifting like vector)
 * - Push to front/back: O(1)
 * - Iterators stable after modifications to other elements
 * - std::vector would require O(n) shifts on middle deletion
 *
 * COMPLEXITY:
 * - Time: O(1) for get, put
 * - Space: O(capacity) for storing up to 'capacity' key-value pairs
 *          Plus O(capacity) for iterators and frequency metadata
 *
 * COMPARISON WITH LRU:
 * - LRU: Single doubly-linked list, evict tail
 * - LFU: Multiple lists (one per frequency), evict tail of min-freq list
 * - LFU penalizes rarely-used items more than recently-used items
 *
 ******************************************************************************/

#include <fstream>
#include <iostream>
#include <list>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

class LFUCache {
  int capacity;
  int minFreq;

  // Key -> {Value, Frequency}
  std::unordered_map<int, std::pair<int, int>> keyValFreq;

  // Frequency -> List of Keys (front = MRU, back = LRU for that freq)
  std::unordered_map<int, std::list<int>> freqList;

  // Key -> Iterator to node in freqList
  // This enables O(1) removal from middle of list
  std::unordered_map<int, std::list<int>::iterator> keyIter;

public:
  LFUCache(int capacity) : capacity(capacity), minFreq(0) {
    std::cout << "Created LFU Cache with capacity " << capacity << "\n";
  }

  int get(int key) {
    if (keyValFreq.find(key) == keyValFreq.end()) {
      std::cout << "GET(" << key << ") = -1 (not found)\n";
      return -1;
    }

    updateFreq(key);
    int value = keyValFreq[key].first;
    std::cout << "GET(" << key << ") = " << value << "\n";
    printState();
    return value;
  }

  void put(int key, int value) {
    if (capacity == 0)
      return;

    if (keyValFreq.find(key) != keyValFreq.end()) {
      // Update existing
      std::cout << "PUT(" << key << ", " << value << ") - updating existing\n";
      keyValFreq[key].first = value;
      updateFreq(key);
      printState();
      return;
    }

    if ((int)keyValFreq.size() >= capacity) {
      // Evict LFU (and LRU if tie)
      // Back of minFreq list = least recently used among least frequently used
      int evictKey = freqList[minFreq].back();
      std::cout << "PUT(" << key << ", " << value << ") - evicting key "
                << evictKey << " (freq=" << minFreq << ")\n";

      freqList[minFreq].pop_back();
      if (freqList[minFreq].empty()) {
        freqList.erase(minFreq);
      }
      keyValFreq.erase(evictKey);
      keyIter.erase(evictKey);
    } else {
      std::cout << "PUT(" << key << ", " << value << ") - inserting new\n";
    }

    // Insert new key with frequency 1
    // New key always has freq=1, so minFreq becomes 1
    minFreq = 1;
    keyValFreq[key] = {value, 1};
    freqList[1].push_front(key);
    keyIter[key] = freqList[1].begin();

    printState();
  }

private:
  void updateFreq(int key) {
    int currFreq = keyValFreq[key].second;

    // Remove from current frequency list using saved iterator (O(1))
    freqList[currFreq].erase(keyIter[key]);

    // Clean up empty frequency list and update minFreq
    if (freqList[currFreq].empty()) {
      freqList.erase(currFreq);
      if (minFreq == currFreq) {
        // The key we just accessed was the only one at minFreq
        // It's now at minFreq+1, so increment
        minFreq++;
      }
    }

    // Add to next frequency list at front (MRU position)
    int nextFreq = currFreq + 1;
    keyValFreq[key].second = nextFreq;
    freqList[nextFreq].push_front(key);
    keyIter[key] = freqList[nextFreq].begin();
  }

  void printState() {
    std::cout << "  State: minFreq=" << minFreq
              << ", size=" << keyValFreq.size() << "\n";
    std::cout << "  Frequency buckets:\n";

    for (auto &kv : freqList) {
      int freq = kv.first;
      const std::list<int> &keys = kv.second;
      std::cout << "    freq " << freq << ": [";
      bool first = true;
      for (int k : keys) {
        if (!first)
          std::cout << ", ";
        std::cout << k << "(v=" << keyValFreq[k].first << ")";
        first = false;
      }
      std::cout << "] (front=MRU)\n";
    }
    std::cout << "\n";
  }
};

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <input_file>\n";
    return 1;
  }

  std::ifstream fin(argv[1]);
  if (!fin) {
    std::cerr << "Cannot open file: " << argv[1] << "\n";
    return 1;
  }

  int capacity;
  fin >> capacity;

  LFUCache cache(capacity);

  std::string op;
  while (fin >> op) {
    if (op == "get") {
      int key;
      fin >> key;
      cache.get(key);
    } else if (op == "put") {
      int key, value;
      fin >> key >> value;
      cache.put(key, value);
    }
  }

  std::cout << "=== Final State ===\n";

  return 0;
}
