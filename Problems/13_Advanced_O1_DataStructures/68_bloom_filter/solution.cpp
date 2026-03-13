/*******************************************************************************
 * PROBLEM 68: Bloom Filter
 *
 * CORE INSIGHT:
 * A probabilistic data structure for set membership. Uses a bit array and k
 * hash functions. Guarantees NO FALSE NEGATIVES (if it says "not present",
 * the element is definitely not present). Allows FALSE POSITIVES (if it says
 * "might be present", the element may or may not be present).
 *
 * THE PROBABILISTIC BIT ARRAY:
 * - m bits, all initially 0
 * - k independent hash functions: h1, h2, ..., hk
 * - Each hash function maps any input to range [0, m-1]
 *
 * ADD OPERATION:
 * For each hash function hi:
 *   Set bits[hi(item) % m] = 1
 *
 * CONTAINS OPERATION:
 * For each hash function hi:
 *   If bits[hi(item) % m] == 0: Return FALSE (definitely not present)
 * Return TRUE (possibly present)
 *
 * UNDER THE HOOD - Why False Positives Occur:
 * Different elements can set the same bits. If element X's k hash positions
 * happen to all be set by other elements, contains(X) returns true even though
 * X was never added.
 *
 * Example: m=10 bits, k=2 hashes
 *   add("cat"): Sets bits 2, 7
 *   add("dog"): Sets bits 3, 7
 *   State: [0,0,1,1,0,0,0,1,0,0]
 *
 *   contains("fish") where h1("fish")=2, h2("fish")=3:
 *   Both bits 2 and 3 are set! Returns TRUE (false positive).
 *   "fish" was never added, but its hash positions were set by cat and dog.
 *
 * WHY K HASH FUNCTIONS:
 * - k=1: High collision rate, many false positives
 * - k=large: Too many bits set per element, also many false positives
 * - Optimal k: Minimizes false positive rate for given m and n
 * - Formula: k_optimal = (m/n) * ln(2) where n = expected elements
 *
 * FALSE POSITIVE RATE FORMULA:
 * P(false positive) approximately equals (1 - e^(-kn/m))^k
 *
 * Where:
 * - k = number of hash functions
 * - n = number of elements added
 * - m = number of bits
 *
 * As more elements are added (n increases), more bits are set, and FPR rises.
 *
 * DOUBLE HASHING TECHNIQUE:
 * Instead of k independent hash functions, use:
 *   h_i(x) = h1(x) + i * h2(x)
 *
 * This generates k hash values from just 2 base hashes.
 * Simpler to implement, similar statistical properties.
 *
 * WHY BLOOM FILTERS ARE USEFUL:
 * 1. Space efficient: Store millions of elements in kilobytes
 * 2. Fast: O(k) time, where k is small constant
 * 3. Use cases:
 *    - Spell checkers: Quick "definitely not a word" check
 *    - Cache filtering: Avoid expensive lookups for non-existent keys
 *    - Network routing: Check if URL is in blocklist
 *    - Databases: Avoid disk reads for non-existent rows
 *
 * CANNOT DELETE:
 * Setting a bit to 0 would affect other elements that share that bit.
 * Variants like Counting Bloom Filters use counters instead of bits.
 *
 * COMPLEXITY:
 * - add(item): O(k) hash computations
 * - contains(item): O(k) hash computations
 * - Space: O(m) bits, independent of n elements stored
 *
 * COMPARISON WITH HASHSET:
 * - HashSet: O(n) space, O(1) time, no false positives
 * - Bloom: O(m) space (fixed), O(k) time, allows false positives
 * - Bloom wins when n is huge and some false positives are acceptable
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <functional>
#include <iomanip>
#include <cmath>

class BloomFilter {
    std::vector<bool> bits;
    int numHashes;
    size_t size;
    int itemCount;

public:
    BloomFilter(size_t size, int numHashes)
        : bits(size, false), numHashes(numHashes), size(size), itemCount(0) {

        std::cout << "Created BloomFilter:\n";
        std::cout << "  Size: " << size << " bits\n";
        std::cout << "  Hash functions: " << numHashes << "\n\n";
    }

    void add(const std::string& item) {
        std::cout << "ADD(\"" << item << "\")\n";
        std::cout << "  Hash positions: ";

        for (int i = 0; i < numHashes; i++) {
            size_t pos = computeHash(item, i) % size;
            if (i > 0) std::cout << ", ";
            std::cout << pos;
            bits[pos] = true;
        }
        std::cout << "\n";

        itemCount++;
        printState();
    }

    bool contains(const std::string& item) const {
        std::cout << "CONTAINS(\"" << item << "\")\n";
        std::cout << "  Checking positions: ";

        for (int i = 0; i < numHashes; i++) {
            size_t pos = computeHash(item, i) % size;
            if (i > 0) std::cout << ", ";
            std::cout << pos << "(" << (bits[pos] ? "1" : "0") << ")";

            if (!bits[pos]) {
                // Definite negative: This bit was never set, so item was never added
                std::cout << "\n  Bit " << pos << " is 0 -> DEFINITELY NOT present\n\n";
                return false;
            }
        }

        // All bits are set, but this could be due to other elements
        std::cout << "\n  All bits set -> POSSIBLY present (might be false positive)\n\n";
        return true;
    }

    double estimateFalsePositiveRate() const {
        // P approximately equals (1 - e^(-kn/m))^k
        // k = numHashes, n = itemCount, m = size
        double exponent = -(double)numHashes * itemCount / size;
        double base = 1.0 - std::exp(exponent);
        double fpr = std::pow(base, numHashes);
        return fpr;
    }

private:
    size_t computeHash(const std::string& item, int i) const {
        // Double hashing technique: h(i) = h1 + i * h2
        // Generates k hash values from 2 base hashes
        std::hash<std::string> hasher;
        size_t h1 = hasher(item);
        size_t h2 = hasher(item + "salt" + std::to_string(i * 31));
        return h1 + i * h2;
    }

    void printState() const {
        std::cout << "  Bits: [";
        for (size_t i = 0; i < std::min(size, (size_t)50); i++) {
            std::cout << (bits[i] ? "1" : "0");
        }
        if (size > 50) std::cout << "...";
        std::cout << "]\n";

        int setBits = 0;
        for (bool b : bits) if (b) setBits++;
        std::cout << "  Set bits: " << setBits << "/" << size;
        std::cout << " (" << std::fixed << std::setprecision(1)
                  << (100.0 * setBits / size) << "%)\n";
        std::cout << "  Estimated FPR: " << std::fixed << std::setprecision(4)
                  << (estimateFalsePositiveRate() * 100) << "%\n\n";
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

    size_t size;
    int numHashes;
    fin >> size >> numHashes;

    BloomFilter bf(size, numHashes);

    std::string op;
    while (fin >> op) {
        if (op == "add") {
            std::string item;
            fin >> item;
            bf.add(item);
        } else if (op == "contains") {
            std::string item;
            fin >> item;
            bf.contains(item);
        }
    }

    return 0;
}
