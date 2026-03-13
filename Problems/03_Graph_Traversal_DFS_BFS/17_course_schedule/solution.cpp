/**
 * Course Schedule - Topological Sort via Kahn's Algorithm (BFS)
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 * "Can we finish all courses?" = "Does the prerequisite graph have a cycle?"
 * If there's a cycle A->B->C->A, we can never start any of these courses
 * because each requires another that requires another that requires the first.
 *
 * Topological sort gives an ordering where all edges go "forward."
 * If we can produce such an ordering for ALL nodes, there's no cycle.
 * If some nodes are "stuck" with non-zero in-degree, there's a cycle.
 *
 * Kahn's Algorithm:
 *   1. Compute in-degree for each node
 *   2. Queue all nodes with in-degree 0 (no prerequisites)
 *   3. Process queue: remove node, decrement neighbors' in-degrees
 *   4. If neighbor's in-degree becomes 0, add to queue
 *   5. If we process all nodes, no cycle; otherwise, cycle exists
 *
 * WHY BFS (Kahn's) over DFS for cycle detection?
 * - BFS naturally gives topological order as a byproduct
 * - DFS can detect cycles but needs explicit "in-progress" state
 * - Kahn's is more intuitive: "start with courses that have no prereqs"
 * - Both are O(V+E); BFS often preferred in interviews for clarity
 *
 * ============================================================================
 * UNDER THE HOOD: In-Degree Array
 * ============================================================================
 * In-degree = number of incoming edges = number of prerequisites
 *
 * Example: 4 courses, prereqs: [[1,0], [2,0], [3,1], [3,2]]
 *   Course 0: in-degree 0 (no prereqs)
 *   Course 1: in-degree 1 (needs 0)
 *   Course 2: in-degree 1 (needs 0)
 *   Course 3: in-degree 2 (needs 1 AND 2)
 *
 *   Graph:    0 --> 1 --> 3
 *             |           ^
 *             v           |
 *             2 ----------+
 *
 * When we "process" course 0:
 *   - Decrement in-degree[1] to 0 -> add to queue
 *   - Decrement in-degree[2] to 0 -> add to queue
 *
 * ============================================================================
 * UNDER THE HOOD: std::queue Internals
 * ============================================================================
 * std::queue is a container adapter, typically wrapping std::deque:
 *
 *   queue<int> q:
 *   +----------+
 *   | deque*   |  points to underlying deque
 *   +----------+
 *
 *   deque internal structure (array of fixed-size blocks):
 *   +-------+-------+-------+
 *   | block | block | block |
 *   | ptr   | ptr   | ptr   |
 *   +-------+-------+-------+
 *       |       |       |
 *       v       v       v
 *   [a,b,c,d] [e,f,g,h] [i,j,k,l]
 *              ^           ^
 *              front       back
 *
 * Operations:
 * - push(): O(1) amortized - add to back block, allocate new block if needed
 * - pop(): O(1) - move front pointer, deallocate empty blocks
 * - front(): O(1) - dereference front pointer
 *
 * Memory: More complex than vector but allows O(1) operations at both ends.
 *
 * ============================================================================
 * UNDER THE HOOD: Adjacency List Representation
 * ============================================================================
 * vector<vector<int>> graph:
 *   - graph[i] contains all courses that DEPEND ON course i
 *   - Edge direction: i -> j means "i must come before j"
 *   - This is the REVERSE of "j requires i"
 *
 * Why this direction?
 *   - When we finish course i, we want to know what we can unlock
 *   - graph[i] tells us which courses have one less prereq now
 *
 * ============================================================================
 * COMPLEXITY
 * ============================================================================
 * Time: O(V + E)
 *   - Build graph: O(E) - iterate all prerequisites
 *   - Initialize queue: O(V) - check each course once
 *   - BFS: O(V + E) - each node popped once, each edge decrements once
 *
 * Space: O(V + E)
 *   - Adjacency list: O(E) edges stored
 *   - In-degree array: O(V)
 *   - Queue: O(V) worst case
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>

/**
 * printInDegrees - Visualize current in-degree state
 *
 * Shows how many prerequisites each course still needs.
 * When in-degree reaches 0, course can be taken.
 */
void printInDegrees(const std::vector<int>& inDegree) {
    std::cout << "  In-degrees: [";
    for (size_t i = 0; i < inDegree.size(); ++i) {
        std::cout << i << ":" << inDegree[i];
        if (i < inDegree.size() - 1) std::cout << ", ";
    }
    std::cout << "]\n";
}

/**
 * printQueue - Show courses ready to be taken
 *
 * Pass by VALUE intentionally - we want to iterate through a copy
 * without modifying the original queue (queue has no iterators).
 */
void printQueue(std::queue<int> q) {
    std::cout << "  Queue (in-degree 0): [";
    bool first = true;
    while (!q.empty()) {
        if (!first) std::cout << ", ";
        std::cout << q.front();
        q.pop();
        first = false;
    }
    std::cout << "]\n";
}

/**
 * canFinish - Determine if all courses can be completed
 *
 * HOW IT WORKS (Kahn's Algorithm):
 * 1. Build adjacency list and compute in-degrees
 * 2. Enqueue all courses with in-degree 0 (no prerequisites)
 * 3. While queue not empty:
 *    a. Dequeue a course (we can take it!)
 *    b. For each course that depends on it:
 *       - Decrement that course's in-degree
 *       - If in-degree becomes 0, enqueue it
 * 4. If we processed all courses, return true (no cycle)
 *    If some courses remain, return false (cycle detected)
 *
 * WHY this detects cycles:
 * In a cycle A->B->C->A, each node has in-degree >= 1.
 * No node in the cycle ever reaches in-degree 0.
 * They all get "stuck" and never enter the queue.
 */
bool canFinish(int numCourses, std::vector<std::vector<int>>& prerequisites) {
    // ADJACENCY LIST: graph[i] = courses unlocked after taking course i
    std::vector<std::vector<int>> graph(numCourses);

    // IN-DEGREE ARRAY: inDegree[i] = number of prereqs for course i
    std::vector<int> inDegree(numCourses, 0);

    // BUILD GRAPH from prerequisite pairs
    std::cout << "=== BUILDING GRAPH ===\n";
    for (const auto& prereq : prerequisites) {
        int course = prereq[0];        // Course to take
        int prereqCourse = prereq[1];  // Must take this first

        // Edge: prereqCourse -> course (prereq points to dependent)
        graph[prereqCourse].push_back(course);

        // Course has one more prerequisite
        inDegree[course]++;

        std::cout << "  Edge: " << prereqCourse << " -> " << course
                  << " (must take " << prereqCourse << " before " << course << ")\n";
    }

    // Debug: print adjacency list
    std::cout << "\nAdjacency list:\n";
    for (int i = 0; i < numCourses; ++i) {
        std::cout << "  " << i << " -> [";
        for (size_t j = 0; j < graph[i].size(); ++j) {
            std::cout << graph[i][j];
            if (j < graph[i].size() - 1) std::cout << ", ";
        }
        std::cout << "]\n";
    }

    std::cout << "\nInitial state:\n";
    printInDegrees(inDegree);

    // INITIALIZE QUEUE: Courses with no prerequisites can start immediately
    std::queue<int> q;
    for (int i = 0; i < numCourses; ++i) {
        if (inDegree[i] == 0) {
            q.push(i);
        }
    }

    std::cout << "\n=== KAHN'S ALGORITHM (BFS) ===\n";
    printQueue(q);

    int processed = 0;        // Count of courses we can complete
    std::vector<int> order;   // Valid topological order (for output)

    // BFS: Process courses in topological order
    while (!q.empty()) {
        // DEQUEUE: Take the next available course
        // FIFO order - we take courses as they become available
        int node = q.front();
        q.pop();
        processed++;
        order.push_back(node);

        std::cout << "\nStep " << processed << ": Process course " << node << "\n";
        std::cout << "  Topological order so far: [";
        for (size_t i = 0; i < order.size(); ++i) {
            std::cout << order[i];
            if (i < order.size() - 1) std::cout << ", ";
        }
        std::cout << "]\n";

        // UPDATE NEIGHBORS: Decrement in-degree for dependent courses
        for (int neighbor : graph[node]) {
            inDegree[neighbor]--;
            std::cout << "  Decrement in-degree[" << neighbor << "] to " << inDegree[neighbor];

            // If all prerequisites met, course is now available
            if (inDegree[neighbor] == 0) {
                q.push(neighbor);
                std::cout << " -> add to queue";
            }
            std::cout << "\n";
        }

        printInDegrees(inDegree);
        printQueue(q);
    }

    // RESULT ANALYSIS
    std::cout << "\n=== ANALYSIS ===\n";
    std::cout << "Processed " << processed << " out of " << numCourses << " courses\n";

    if (processed == numCourses) {
        // All courses processed -> no cycle -> can finish
        std::cout << "All courses can be finished!\n";
        std::cout << "Valid order: [";
        for (size_t i = 0; i < order.size(); ++i) {
            std::cout << order[i];
            if (i < order.size() - 1) std::cout << " -> ";
        }
        std::cout << "]\n";
        return true;
    } else {
        // Some courses stuck with in-degree > 0 -> cycle exists
        std::cout << "CYCLE DETECTED! Cannot finish all courses.\n";
        std::cout << "Courses stuck in cycle: ";
        for (int i = 0; i < numCourses; ++i) {
            if (inDegree[i] > 0) std::cout << i << " ";
        }
        std::cout << "\n";
        return false;
    }
}

/**
 * main - Parse input and run algorithm
 *
 * Input format:
 *   Line 1: numCourses numPrerequisites
 *   Following lines: course prerequisite (pairs)
 */
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Format: numCourses numPrereqs\\n prereq pairs\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    int numCourses, numPrereqs;
    fin >> numCourses >> numPrereqs;

    // Read prerequisite pairs into vector of pairs
    // Each pair: [course, prerequisite] meaning prereq must come before course
    std::vector<std::vector<int>> prerequisites(numPrereqs, std::vector<int>(2));
    for (int i = 0; i < numPrereqs; ++i) {
        fin >> prerequisites[i][0] >> prerequisites[i][1];
    }

    std::cout << "=== COURSE SCHEDULE (Topological Sort) ===\n";
    std::cout << "Courses: " << numCourses << ", Prerequisites: " << numPrereqs << "\n\n";

    bool result = canFinish(numCourses, prerequisites);

    std::cout << "\n=== FINAL RESULT ===\n";
    std::cout << "Can finish all courses: " << (result ? "YES" : "NO") << "\n";

    return 0;
}
