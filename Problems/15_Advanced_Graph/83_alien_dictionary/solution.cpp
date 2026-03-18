/*******************************************************************************
 * PROBLEM 83: Alien Dictionary (LeetCode 269)
 *
 * CORE INSIGHT:
 * Build a directed graph from ordering constraints, then topological sort.
 * Each adjacent word pair gives us one edge: the first differing character
 * in word[i] must come before the corresponding character in word[i+1].
 *
 * UNDER THE HOOD - Extracting Order Information:
 * Compare words[i] and words[i+1] character by character.
 * First position j where they differ: words[i][j] < words[i+1][j]
 * This gives us directed edge: words[i][j] -> words[i+1][j]
 *
 * EDGE CASES:
 * 1. Prefix invalidity: ["abc", "ab"] is invalid
 *    - A word cannot come before its prefix in lexicographic order
 * 2. Cycle: Contradictory constraints (e.g., a < b and b < a)
 * 3. Disconnected graph: Multiple valid orderings, return any
 *
 * ALGORITHM:
 * 1. Build graph: vertices = unique chars, edges = ordering constraints
 * 2. Kahn's algorithm (BFS topological sort)
 * 3. Cycle detection: if not all nodes processed, cycle exists
 *
 * COMPLEXITY:
 * - Time: O(C) where C = total characters in all words
 * - Space: O(1) effectively (bounded by alphabet size 26)
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <queue>

// Helper to print the graph
void printGraph(const std::unordered_map<char, std::unordered_set<char>>& adj,
                const std::unordered_map<char, int>& indegree) {
    std::cout << "\nGraph (adjacency list):\n";
    for (const auto& p : adj) {
        char from = p.first;
        std::cout << "  " << from << " -> ";
        if (p.second.empty()) {
            std::cout << "(none)";
        } else {
            bool first = true;
            for (char to : p.second) {
                if (!first) std::cout << ", ";
                std::cout << to;
                first = false;
            }
        }
        std::cout << "  [in-degree: " << indegree.at(from) << "]\n";
    }
}

/**
 * alienOrder - Derive alien alphabet order from sorted word list
 *
 * @param words: Lexicographically sorted list of words in alien language
 * @return: A valid ordering of letters, or "" if invalid
 */
std::string alienOrder(const std::vector<std::string>& words) {
    // Adjacency list: adj[c] = set of characters that come after c
    std::unordered_map<char, std::unordered_set<char>> adj;
    // In-degree count for topological sort
    std::unordered_map<char, int> indegree;

    // Step 1: Initialize all unique characters
    // Every character that appears needs to be in the final ordering
    std::cout << "=== STEP 1: Initialize Characters ===\n";
    std::cout << "Unique characters: ";
    for (const std::string& w : words) {
        for (char c : w) {
            if (adj.find(c) == adj.end()) {
                adj[c] = std::unordered_set<char>();
                indegree[c] = 0;
                std::cout << c << " ";
            }
        }
    }
    std::cout << "\n";

    // Step 2: Extract edges from adjacent word pairs
    std::cout << "\n=== STEP 2: Extract Ordering Constraints ===\n";
    for (size_t i = 0; i < words.size() - 1; ++i) {
        const std::string& w1 = words[i];
        const std::string& w2 = words[i + 1];

        std::cout << "Comparing \"" << w1 << "\" vs \"" << w2 << "\": ";

        // Check for prefix invalidity
        // If w1 is longer and w2 is a prefix of w1, this is invalid
        // e.g., ["abc", "ab"] cannot be in this order
        if (w1.size() > w2.size()) {
            bool isPrefix = true;
            for (size_t j = 0; j < w2.size(); ++j) {
                if (w1[j] != w2[j]) {
                    isPrefix = false;
                    break;
                }
            }
            if (isPrefix) {
                std::cout << "INVALID (prefix violation)\n";
                return "";
            }
        }

        // Find first differing character
        size_t minLen = std::min(w1.size(), w2.size());
        bool foundDiff = false;
        for (size_t j = 0; j < minLen; ++j) {
            if (w1[j] != w2[j]) {
                // w1[j] comes before w2[j]
                std::cout << "'" << w1[j] << "' < '" << w2[j] << "'";

                // Add edge if not already present
                if (adj[w1[j]].find(w2[j]) == adj[w1[j]].end()) {
                    adj[w1[j]].insert(w2[j]);
                    indegree[w2[j]]++;
                    std::cout << " (new edge)";
                } else {
                    std::cout << " (edge exists)";
                }
                std::cout << "\n";
                foundDiff = true;
                break;  // Only first difference matters
            }
        }

        if (!foundDiff) {
            std::cout << "no difference (one is prefix of other)\n";
        }
    }

    printGraph(adj, indegree);

    // Step 3: Kahn's algorithm (BFS topological sort)
    std::cout << "\n=== STEP 3: Topological Sort (Kahn's Algorithm) ===\n";

    std::queue<char> q;

    // Start with all nodes having in-degree 0
    std::cout << "Initial queue (in-degree 0): ";
    for (const auto& p : indegree) {
        if (p.second == 0) {
            q.push(p.first);
            std::cout << p.first << " ";
        }
    }
    std::cout << "\n\n";

    std::string result;
    int step = 0;

    while (!q.empty()) {
        char c = q.front();
        q.pop();
        result += c;

        std::cout << "Step " << ++step << ": Process '" << c << "'\n";
        std::cout << "  Result so far: \"" << result << "\"\n";

        // Decrease in-degree of all neighbors
        if (!adj[c].empty()) {
            std::cout << "  Decrementing neighbors: ";
            for (char next : adj[c]) {
                indegree[next]--;
                std::cout << next << "(now " << indegree[next] << ") ";
                if (indegree[next] == 0) {
                    q.push(next);
                    std::cout << "[added to queue] ";
                }
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }

    // Step 4: Check for cycle
    std::cout << "=== STEP 4: Cycle Check ===\n";
    std::cout << "Processed " << result.size() << " of " << indegree.size() << " characters\n";

    if (result.size() != indegree.size()) {
        std::cout << "CYCLE DETECTED - some characters not processed\n";
        return "";
    }

    std::cout << "No cycle - valid ordering found\n";
    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open file " << argv[1] << "\n";
        return 1;
    }

    // Input format:
    // Line 1: n (number of words)
    // Next n lines: one word per line

    int n;
    fin >> n;

    std::vector<std::string> words(n);
    for (int i = 0; i < n; ++i) {
        fin >> words[i];
    }

    std::cout << "=== INPUT ===\n";
    std::cout << "Words (" << n << "):\n";
    for (const std::string& w : words) {
        std::cout << "  \"" << w << "\"\n";
    }

    std::string result = alienOrder(words);

    std::cout << "\n=== RESULT ===\n";
    if (result.empty()) {
        std::cout << "Invalid input (no valid ordering exists)\n";
    } else {
        std::cout << "Alien alphabet order: \"" << result << "\"\n";
        std::cout << "Order: ";
        for (size_t i = 0; i < result.size(); ++i) {
            std::cout << result[i];
            if (i < result.size() - 1) std::cout << " < ";
        }
        std::cout << "\n";
    }

    return 0;
}
