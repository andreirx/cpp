/**
 * Word Ladder - BFS Shortest Path in Implicit Graph
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * This is a GRAPH problem disguised as a string problem.
 *
 * Implicit graph structure:
 * - Nodes: Each word in the dictionary (plus beginWord)
 * - Edges: Connect words that differ by exactly one character
 * - Goal: Find shortest path from beginWord to endWord
 *
 * WHY BFS is the only correct choice:
 * - BFS guarantees shortest path in UNWEIGHTED graphs
 * - First time we reach endWord, that's the minimum transformation length
 * - DFS would find A path, but not necessarily the shortest
 *
 * Edge generation strategy:
 * - Option A: Compare each word pair O(N^2 * L) preprocessing
 * - Option B: Generate all neighbors on-the-fly O(26 * L) per word
 * - We use Option B: For each position, try all 26 letters
 *
 * ============================================================================
 * UNDER THE HOOD: BFS Level-by-Level Traversal
 * ============================================================================
 * BFS explores nodes by "distance" from start:
 *
 *   Level 0: [hit]
 *   Level 1: [hot]          <- 1 transformation
 *   Level 2: [dot, lot]     <- 2 transformations
 *   Level 3: [dog, log]     <- 3 transformations
 *   Level 4: [cog]          <- 4 transformations (FOUND!)
 *
 * The queue processes all level-1 nodes before any level-2 nodes.
 * This property guarantees shortest path.
 *
 * Queue state over time:
 *   Initial:  [(hit,1)]
 *   After 1:  [(hot,2)]
 *   After 2:  [(dot,3), (lot,3)]
 *   After 3:  [(lot,3), (dog,4)]
 *   ...
 *
 * ============================================================================
 * UNDER THE HOOD: HashSet (unordered_set) for Dictionary
 * ============================================================================
 * unordered_set<string> wordSet provides O(1) average lookup:
 *
 * Hash function for strings:
 * - Computes hash from character sequence
 * - Typically: hash = sum(c[i] * 31^i) mod table_size
 * - std::hash<string> is implementation-defined but fast
 *
 * Why HashSet over sorted vector + binary search?
 * - HashSet: O(1) average lookup, O(N) space
 * - Binary search: O(log N) lookup, O(N) space
 * - For many lookups, O(1) wins significantly
 *
 * Erase-as-visited pattern:
 * - wordSet.erase(word) marks visited AND removes from future consideration
 * - Saves memory vs separate visited set
 * - Can't revisit words (revisiting would give longer path anyway)
 *
 * ============================================================================
 * UNDER THE HOOD: Neighbor Generation
 * ============================================================================
 * For word "hit", generating neighbors:
 *   Position 0: ait, bit, cit, dit, ..., zit  (25 candidates, excluding 'h')
 *   Position 1: hat, hbt, hct, ..., hzt       (25 candidates, excluding 'i')
 *   Position 2: hia, hib, hic, ..., hiz       (25 candidates, excluding 't')
 *
 * Total candidates per word: 25 * L (where L = word length)
 * Most won't be in dictionary - HashSet lookup filters them.
 *
 * String modification:
 *   char original = word[i];   // Save original character
 *   word[i] = c;               // Modify in place (O(1))
 *   // ... check dictionary ...
 *   word[i] = original;        // Restore for next iteration
 *
 * In-place modification is O(1); creating new strings would be O(L) each.
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(N * L * 26) = O(N * L)
 *   - N = number of words in dictionary
 *   - L = length of each word
 *   - For each word (up to N), we try 26*L neighbors
 *   - Each neighbor lookup is O(L) for hashing
 *   - Total: O(N * 26 * L * L) = O(N * L^2) more precisely
 *
 * Space: O(N * L)
 *   - HashSet stores N words of length L each: O(N * L)
 *   - Queue stores at most O(N) entries: O(N * L) for word copies
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_set>

/**
 * ladderLength - Find shortest transformation sequence
 *
 * HOW IT WORKS:
 * 1. Put all dictionary words in a HashSet for O(1) lookup
 * 2. BFS from beginWord, tracking transformation count (level)
 * 3. For each word, generate all possible one-char transformations
 * 4. If transformation is in dictionary, add to queue and remove from set
 * 5. When we reach endWord, return current level
 * 6. If queue empties without finding endWord, return 0 (no path)
 *
 * WHY we store (word, level) pairs in queue:
 * - Alternative: process level-by-level with size-based loop
 * - Pair storage is simpler and equally efficient
 * - Level tells us the transformation count for each word
 */
int ladderLength(const std::string& beginWord, const std::string& endWord,
                 std::vector<std::string>& wordList) {

    // BUILD DICTIONARY HASHSET for O(1) lookup
    // Using initializer from iterators - O(N*L) to hash all words
    std::unordered_set<std::string> wordSet(wordList.begin(), wordList.end());

    // EARLY EXIT: endWord not in dictionary means no solution
    if (!wordSet.count(endWord)) {
        std::cout << "End word not in dictionary!\n";
        return 0;
    }

    // BFS QUEUE: stores (word, transformation_count) pairs
    // std::pair groups related data; first=word, second=level
    std::queue<std::pair<std::string, int>> q;
    q.push({beginWord, 1});  // Level 1 = beginWord itself counts

    std::cout << "\n=== BFS TRAVERSAL ===\n";
    std::cout << "Each word is a node, edges connect words differing by 1 char\n\n";

    // BFS MAIN LOOP
    while (!q.empty()) {
        // EXTRACT front element (FIFO order)
        // In C++11, can't use structured bindings - use .first/.second
        std::string word = q.front().first;
        int level = q.front().second;
        q.pop();

        std::cout << "Level " << level << ": \"" << word << "\"\n";

        // CHECK: Did we reach the destination?
        // BFS guarantees this is the shortest path
        if (word == endWord) {
            std::cout << "  >> FOUND END WORD!\n";
            return level;
        }

        // GENERATE NEIGHBORS: Try changing each character position
        for (size_t i = 0; i < word.length(); ++i) {
            char original = word[i];  // Save for restoration

            // Try all 26 lowercase letters
            for (char c = 'a'; c <= 'z'; ++c) {
                if (c == original) continue;  // Skip if no change

                // MODIFY IN PLACE: O(1) operation
                word[i] = c;

                // CHECK DICTIONARY: Is this a valid transformation?
                if (wordSet.count(word)) {
                    std::cout << "  Found neighbor: \"" << word << "\"\n";

                    // MARK VISITED by erasing from set
                    // This prevents revisiting (which would give longer path)
                    wordSet.erase(word);

                    // ENQUEUE for future processing
                    // Level + 1 because we've made one more transformation
                    q.push({word, level + 1});
                }
            }

            // RESTORE original character for next position
            word[i] = original;
        }
    }

    // BFS exhausted without finding endWord
    std::cout << "No path found!\n";
    return 0;
}

/**
 * main - Parse input and run algorithm
 *
 * Input format:
 *   Line 1: beginWord endWord
 *   Line 2: n (dictionary size)
 *   Lines 3 to n+2: dictionary words
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    std::string beginWord, endWord;
    int n;
    fin >> beginWord >> endWord >> n;

    // Read dictionary words
    std::vector<std::string> wordList(n);
    for (int i = 0; i < n; ++i) fin >> wordList[i];

    std::cout << "=== WORD LADDER ===\n";
    std::cout << "Begin: \"" << beginWord << "\"\n";
    std::cout << "End: \"" << endWord << "\"\n";
    std::cout << "Dictionary: [";
    for (int i = 0; i < n; ++i) {
        std::cout << (i > 0 ? ", " : "") << "\"" << wordList[i] << "\"";
    }
    std::cout << "]\n";

    int result = ladderLength(beginWord, endWord, wordList);

    std::cout << "\n=== RESULT ===\n";
    if (result == 0) {
        std::cout << "No transformation sequence exists\n";
    } else {
        std::cout << "Shortest transformation length: " << result << "\n";
    }

    return 0;
}
