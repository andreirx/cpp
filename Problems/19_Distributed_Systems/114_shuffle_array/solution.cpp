/**
 * Shuffle an Array - Fisher-Yates Algorithm
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Fisher-Yates shuffle produces uniformly random permutations:
 * - Each of n! permutations is equally likely
 * - O(n) time complexity
 * - In-place shuffling
 *
 * Algorithm:
 * For i from n-1 down to 1:
 *     j = random in [0, i]
 *     swap(arr[i], arr[j])
 *
 * ============================================================================
 * WHY IT'S UNIFORM
 * ============================================================================
 *
 * Number of execution paths = n × (n-1) × ... × 1 = n!
 * Number of permutations = n!
 * Each path maps to exactly one permutation.
 * Therefore: P(any permutation) = 1/n!
 *
 * ============================================================================
 * C++11 RANDOM NUMBER GENERATION
 * ============================================================================
 *
 * std::random_device: Hardware entropy source (seed)
 * std::mt19937: Mersenne Twister PRNG (fast, high quality)
 * std::uniform_int_distribution: Unbiased range selection
 *
 * This is superior to rand() % n which has modulo bias.
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <algorithm>

class Solution {
private:
    std::vector<int> original;
    std::vector<int> current;

    // C++11 random number generation
    std::random_device rd;
    std::mt19937 gen;

public:
    Solution(std::vector<int>& nums)
        : original(nums), current(nums), gen(rd()) {
        std::cout << "[Solution] Initialized with array: [";
        for (size_t i = 0; i < nums.size(); ++i) {
            std::cout << nums[i];
            if (i < nums.size() - 1) std::cout << ", ";
        }
        std::cout << "]\n";
    }

    /**
     * Reset to original configuration
     */
    std::vector<int> reset() {
        current = original;
        std::cout << "[reset] Restored to original\n";
        return current;
    }

    /**
     * Fisher-Yates shuffle
     *
     * For each position i from end to beginning:
     * - Pick random j from [0, i]
     * - Swap elements at i and j
     */
    std::vector<int> shuffle() {
        std::cout << "[shuffle] Starting Fisher-Yates\n";

        int n = current.size();

        for (int i = n - 1; i >= 1; --i) {
            // Generate random j in [0, i] using unbiased distribution
            std::uniform_int_distribution<> dist(0, i);
            int j = dist(gen);

            std::cout << "  i=" << i << ", j=" << j << ": swap("
                      << current[i] << ", " << current[j] << ")\n";

            std::swap(current[i], current[j]);
        }

        std::cout << "  Result: [";
        for (size_t i = 0; i < current.size(); ++i) {
            std::cout << current[i];
            if (i < current.size() - 1) std::cout << ", ";
        }
        std::cout << "]\n";

        return current;
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  n (array size)\n";
        std::cerr << "  arr[0] arr[1] ... arr[n-1]\n";
        std::cerr << "  num_operations\n";
        std::cerr << "  operation1 operation2 ... (shuffle or reset)\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open " << argv[1] << "\n";
        return 1;
    }

    int n;
    fin >> n;

    std::vector<int> nums(n);
    for (int i = 0; i < n; ++i) {
        fin >> nums[i];
    }

    std::cout << "=== SHUFFLE AN ARRAY ===\n";
    std::cout << "Input file: " << argv[1] << "\n\n";

    Solution solution(nums);

    int numOps;
    fin >> numOps;

    for (int i = 0; i < numOps; ++i) {
        std::string op;
        fin >> op;

        std::cout << "\nOperation " << (i + 1) << ": " << op << "\n";

        if (op == "shuffle") {
            solution.shuffle();
        } else if (op == "reset") {
            solution.reset();
        }
    }

    std::cout << "\n=== DONE ===\n";

    return 0;
}
