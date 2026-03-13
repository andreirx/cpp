/*******************************************************************************
 * PROBLEM 64: Insert Delete GetRandom O(1)
 *
 * CORE INSIGHT:
 * Combine a dynamic array (vector) with a hashmap to achieve O(1) for all three
 * operations. The key trick is the SWAP-AND-POP technique for O(1) deletion.
 *
 * THE DATA STRUCTURE:
 * 1. std::vector<int> nums: Stores all values contiguously
 *    - Enables O(1) random access for getRandom()
 *    - O(1) push_back for insert
 *
 * 2. std::unordered_map<int, int> valToIndex: value -> index in nums
 *    - O(1) lookup to check existence
 *    - O(1) lookup to find position for deletion
 *
 * UNDER THE HOOD - Swap-and-Pop Technique:
 * Problem: Deleting from middle of vector is O(n) due to shifting.
 * Solution: We don't care about ORDER in the vector (just need random access).
 *
 * To remove element at index i:
 * 1. Swap nums[i] with nums[last]
 * 2. Update valToIndex for the element that moved: valToIndex[nums[i]] = i
 * 3. pop_back() the last element (now the one we wanted to remove)
 * 4. Erase from valToIndex
 *
 * Example: Remove 'B' from [A, B, C, D]
 *   Before: [A, B, C, D], map: {A:0, B:1, C:2, D:3}
 *   Step 1: Swap B with D -> [A, D, C, B]
 *   Step 2: Update map: D now at index 1 -> {A:0, D:1, C:2, B:3}
 *   Step 3: pop_back() -> [A, D, C]
 *   Step 4: Erase B from map -> {A:0, D:1, C:2}
 *
 * WHY O(1) FOR EACH OPERATION:
 * - insert(val):
 *   - Check map: O(1) average (hash lookup)
 *   - push_back: O(1) amortized (occasional resize is amortized away)
 *   - Update map: O(1) average
 *
 * - remove(val):
 *   - Check map: O(1) average
 *   - Swap: O(1)
 *   - pop_back: O(1)
 *   - Map updates: O(1) average
 *
 * - getRandom():
 *   - Generate random index: O(1)
 *   - Access nums[idx]: O(1)
 *
 * WHY HASHMAP + VECTOR (NOT JUST ONE):
 * - Vector alone: O(n) to check if element exists, O(n) to find for deletion
 * - Set alone: O(1) insert/delete/contains, but NO random access (iterators
 *   would require O(n) to reach random position)
 * - Combination: Best of both worlds
 *
 * COMPLEXITY:
 * - Time: O(1) average for all operations
 * - Space: O(n) where n is number of elements stored
 *
 * EDGE CASES:
 * - Remove last element: Swap with itself (no-op), then pop
 * - Insert duplicate: Return false, no state change
 * - Remove non-existent: Return false, no state change
 * - getRandom on empty: Undefined behavior (should check first)
 *
 * AMORTIZED O(1) FOR VECTOR:
 * push_back is O(1) amortized because:
 * - When capacity is reached, vector doubles in size
 * - Copy n elements every time we reach capacity
 * - Total copies for n inserts: n + n/2 + n/4 + ... = 2n = O(n)
 * - Average per insert: O(n)/n = O(1)
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <cstdlib>
#include <ctime>

class RandomizedSet {
    std::vector<int> nums;
    std::unordered_map<int, int> valToIndex;

public:
    RandomizedSet() {
        std::srand(std::time(nullptr));
        std::cout << "Created RandomizedSet\n";
    }

    bool insert(int val) {
        if (valToIndex.count(val)) {
            std::cout << "INSERT(" << val << ") = false (already exists)\n";
            return false;
        }

        nums.push_back(val);
        valToIndex[val] = nums.size() - 1;

        std::cout << "INSERT(" << val << ") = true\n";
        printState();
        return true;
    }

    bool remove(int val) {
        if (!valToIndex.count(val)) {
            std::cout << "REMOVE(" << val << ") = false (not found)\n";
            return false;
        }

        int idxToRemove = valToIndex[val];
        int lastVal = nums.back();

        std::cout << "REMOVE(" << val << ") at index " << idxToRemove;
        std::cout << ", swapping with " << lastVal << " (last element)\n";

        // Swap with last element
        // This overwrites the element to remove with the last element
        nums[idxToRemove] = lastVal;
        valToIndex[lastVal] = idxToRemove;

        // Remove last element (which is now the element we wanted to remove)
        nums.pop_back();
        valToIndex.erase(val);

        printState();
        return true;
    }

    int getRandom() {
        int idx = std::rand() % nums.size();
        int val = nums[idx];
        std::cout << "GET_RANDOM() = " << val << " (index " << idx << ")\n";
        return val;
    }

    void printState() {
        std::cout << "  State: [";
        for (size_t i = 0; i < nums.size(); i++) {
            if (i > 0) std::cout << ", ";
            std::cout << nums[i];
        }
        std::cout << "]\n";

        std::cout << "  Map: {";
        bool first = true;
        for (auto& kv : valToIndex) {
            if (!first) std::cout << ", ";
            std::cout << kv.first << "->" << kv.second;
            first = false;
        }
        std::cout << "}\n\n";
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

    RandomizedSet rs;

    std::string op;
    while (fin >> op) {
        if (op == "insert") {
            int val;
            fin >> val;
            rs.insert(val);
        } else if (op == "remove") {
            int val;
            fin >> val;
            rs.remove(val);
        } else if (op == "random") {
            rs.getRandom();
        }
    }

    std::cout << "=== Final State ===\n";
    rs.printState();

    return 0;
}
