/**
 * Course Schedule - DFS with Node Coloring
 *
 * Approach: Use three colors to detect back edges (cycles)
 * Time Complexity: O(V + E)
 * Space Complexity: O(V + E)
 *
 * Colors:
 *   WHITE (0): Not visited
 *   GRAY (1): Currently being processed (in recursion stack)
 *   BLACK (2): Completely processed
 */

#include <vector>

class Solution {
public:
    bool canFinish(int numCourses, std::vector<std::vector<int>>& prerequisites) {
        // Build adjacency list
        std::vector<std::vector<int>> graph(numCourses);
        for (const auto& prereq : prerequisites) {
            graph[prereq[1]].push_back(prereq[0]);
        }

        // 0: WHITE, 1: GRAY, 2: BLACK
        std::vector<int> color(numCourses, 0);

        // Check each node
        for (int i = 0; i < numCourses; ++i) {
            if (color[i] == 0) {  // WHITE
                if (hasCycle(graph, i, color)) {
                    return false;
                }
            }
        }

        return true;
    }

private:
    bool hasCycle(const std::vector<std::vector<int>>& graph,
                  int node,
                  std::vector<int>& color) {
        color[node] = 1;  // Mark GRAY (processing)

        for (int neighbor : graph[node]) {
            if (color[neighbor] == 1) {
                // Back edge to GRAY node = cycle!
                return true;
            }
            if (color[neighbor] == 0) {
                // WHITE node, explore it
                if (hasCycle(graph, neighbor, color)) {
                    return true;
                }
            }
            // BLACK nodes are already processed, skip
        }

        color[node] = 2;  // Mark BLACK (done)
        return false;
    }
};

/*
 * Why three colors?
 *
 * Two colors (visited/not) don't distinguish:
 * - Node we're currently exploring (GRAY)
 * - Node we finished exploring (BLACK)
 *
 * In a DAG:
 * - We might reach a BLACK node from different paths (OK)
 * - But reaching a GRAY node means we found a back edge (cycle!)
 *
 * Example with cycle:
 * 0 → 1 → 2 → 0
 *
 * DFS from 0:
 *   Mark 0 GRAY
 *   Visit 1, mark GRAY
 *   Visit 2, mark GRAY
 *   Visit 0... it's GRAY! Cycle detected!
 */

// Alternative: Using enum for clarity
class SolutionEnum {
    enum Color { WHITE = 0, GRAY = 1, BLACK = 2 };

public:
    bool canFinish(int numCourses, std::vector<std::vector<int>>& prerequisites) {
        std::vector<std::vector<int>> graph(numCourses);
        for (const auto& p : prerequisites) {
            graph[p[1]].push_back(p[0]);
        }

        std::vector<Color> color(numCourses, WHITE);

        for (int i = 0; i < numCourses; ++i) {
            if (color[i] == WHITE && hasCycle(graph, i, color)) {
                return false;
            }
        }
        return true;
    }

private:
    bool hasCycle(const std::vector<std::vector<int>>& g, int u,
                  std::vector<Color>& color) {
        color[u] = GRAY;
        for (int v : g[u]) {
            if (color[v] == GRAY) return true;
            if (color[v] == WHITE && hasCycle(g, v, color)) return true;
        }
        color[u] = BLACK;
        return false;
    }
};
