/**
 * Design Leaderboard
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Trade-off between update speed and query speed:
 * - HashMap: O(1) updates, O(n log n) queries
 * - Sorted structure: O(log n) updates, O(K) queries
 *
 * For this problem's constraints, HashMap + sort is sufficient.
 *
 * ============================================================================
 * APPROACHES COMPARED
 * ============================================================================
 *
 * 1. HashMap + Sort each query: Simple, O(n log n) per top(K)
 * 2. HashMap + MinHeap: O(n log K) per top(K)
 * 3. multiset: O(log n) updates, O(K) queries
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <set>
#include <vector>
#include <algorithm>

class Leaderboard {
private:
    std::unordered_map<int, int> scores;
    std::multiset<int, std::greater<int>> sorted;

public:
    Leaderboard() {
        std::cout << "[Leaderboard] Initialized\n";
    }

    /**
     * Add score to player. Create player if doesn't exist.
     *
     * Using multiset approach:
     * 1. If player exists with non-zero score, remove old score from sorted set
     * 2. Add new score to player
     * 3. Insert new score into sorted set
     */
    void addScore(int playerId, int score) {
        // Remove old score from sorted set if exists
        if (scores.count(playerId) && scores[playerId] > 0) {
            sorted.erase(sorted.find(scores[playerId]));
        }

        // Update score
        scores[playerId] += score;

        // Add new score to sorted set
        sorted.insert(scores[playerId]);

        std::cout << "[addScore] Player " << playerId << " += " << score
                  << " (total: " << scores[playerId] << ")\n";
    }

    /**
     * Return sum of top K scores.
     *
     * With multiset, just iterate first K elements.
     */
    int top(int K) {
        std::cout << "[top] Getting top " << K << " scores\n";

        int sum = 0;
        int count = 0;
        for (auto it = sorted.begin(); it != sorted.end() && count < K; ++it, ++count) {
            sum += *it;
            std::cout << "  #" << (count + 1) << ": " << *it << "\n";
        }

        std::cout << "  Sum: " << sum << "\n";
        return sum;
    }

    /**
     * Reset player's score to 0.
     *
     * Must also remove from sorted set.
     */
    void reset(int playerId) {
        if (scores.count(playerId) && scores[playerId] > 0) {
            sorted.erase(sorted.find(scores[playerId]));
        }
        scores[playerId] = 0;

        std::cout << "[reset] Player " << playerId << " reset to 0\n";
    }

    /**
     * Debug: print current standings
     */
    void printStandings() {
        std::cout << "\n[Standings]\n";
        int rank = 1;
        for (int score : sorted) {
            // Find player with this score
            for (auto& p : scores) {
                if (p.second == score) {
                    std::cout << "  #" << rank << ": Player " << p.first
                              << " - " << score << " points\n";
                    break;
                }
            }
            ++rank;
        }
        std::cout << "\n";
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  n\n";
        std::cerr << "  operation [args...]\n";
        std::cerr << "Operations: addScore playerId score, top K, reset playerId\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open " << argv[1] << "\n";
        return 1;
    }

    std::cout << "=== DESIGN LEADERBOARD ===\n";
    std::cout << "Input file: " << argv[1] << "\n\n";

    Leaderboard leaderboard;

    int n;
    fin >> n;

    std::vector<int> results;

    for (int i = 0; i < n; ++i) {
        std::string op;
        fin >> op;

        if (op == "addScore") {
            int playerId, score;
            fin >> playerId >> score;
            leaderboard.addScore(playerId, score);
        } else if (op == "top") {
            int K;
            fin >> K;
            int result = leaderboard.top(K);
            results.push_back(result);
        } else if (op == "reset") {
            int playerId;
            fin >> playerId;
            leaderboard.reset(playerId);
        }
    }

    std::cout << "\n=== QUERY RESULTS ===\n";
    for (size_t i = 0; i < results.size(); ++i) {
        std::cout << "top() result " << (i + 1) << ": " << results[i] << "\n";
    }

    return 0;
}
