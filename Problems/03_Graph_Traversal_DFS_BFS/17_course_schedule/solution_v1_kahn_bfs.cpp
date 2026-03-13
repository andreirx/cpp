/**
 * Course Schedule - Kahn's Algorithm (BFS Topological Sort)
 *
 * Approach: Process nodes with in-degree 0, detect cycle by count
 * Time Complexity: O(V + E)
 * Space Complexity: O(V + E)
 */

#include <vector>
#include <queue>

class Solution {
public:
    bool canFinish(int numCourses, std::vector<std::vector<int>>& prerequisites) {
        // Build adjacency list and in-degree array
        std::vector<std::vector<int>> graph(numCourses);
        std::vector<int> inDegree(numCourses, 0);

        for (const auto& prereq : prerequisites) {
            int course = prereq[0];       // Course to take
            int prereqCourse = prereq[1]; // Must take this first
            graph[prereqCourse].push_back(course);  // prereqCourse → course
            inDegree[course]++;
        }

        // Initialize queue with nodes having in-degree 0
        std::queue<int> q;
        for (int i = 0; i < numCourses; ++i) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }

        // Process nodes
        int processedCount = 0;
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            processedCount++;

            // Reduce in-degree of neighbors
            for (int neighbor : graph[node]) {
                inDegree[neighbor]--;
                if (inDegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }

        // If we processed all nodes, no cycle exists
        return processedCount == numCourses;
    }
};

/*
 * Walkthrough:
 * numCourses = 4, prerequisites = [[1,0],[2,0],[3,1],[3,2]]
 *
 * Graph:
 *   0 → 1, 2
 *   1 → 3
 *   2 → 3
 *
 * inDegree = [0, 1, 1, 2]
 *
 * Initial queue: [0]
 *
 * Process 0: count=1
 *   Reduce inDegree[1]=0, inDegree[2]=0
 *   Queue: [1, 2]
 *
 * Process 1: count=2
 *   Reduce inDegree[3]=1
 *   Queue: [2]
 *
 * Process 2: count=3
 *   Reduce inDegree[3]=0
 *   Queue: [3]
 *
 * Process 3: count=4
 *   Queue: []
 *
 * count(4) == numCourses(4) → return true
 */
