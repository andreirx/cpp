# Graph Traversal: DFS / BFS

## Relevance

Graph problems test your ability to **explore connected structures systematically**. They appear constantly in real systems: dependency resolution, network analysis, social connections, and state-space search.

**In practice**: Layer dependencies, asset relationships, project dependencies, user collaboration networks, and any hierarchical or networked data structure.

---

## C++ STL Tools

```cpp
#include <vector>          // Adjacency list
#include <queue>           // BFS
#include <stack>           // Iterative DFS
#include <unordered_set>   // Visited tracking
#include <unordered_map>   // Node mapping

// Adjacency list representation
std::vector<std::vector<int>> adj(n);  // adj[u] = {v1, v2, ...}
adj[u].push_back(v);                   // Add edge u → v

// For weighted graphs
std::vector<std::vector<std::pair<int,int>>> adj(n);  // {neighbor, weight}

// BFS queue
std::queue<int> q;
q.push(start);
while (!q.empty()) {
    int node = q.front(); q.pop();
    // process node
}

// DFS stack (or recursion)
std::stack<int> st;
// or use call stack with recursive function
```

---

## Detection Patterns

### Use DFS When:
| Signal | Example |
|--------|---------|
| "Find any path" | Maze solving |
| "Detect cycle" | Course Schedule |
| "Topological sort" | Build order |
| "Connected components" | Number of Islands |
| "Backtracking required" | Word Search |
| "Exhaust all possibilities" | All paths from source |

### Use BFS When:
| Signal | Example |
|--------|---------|
| "**Shortest path** (unweighted)" | Word Ladder |
| "Level by level" | Level order traversal |
| "Minimum steps/moves" | Knight moves on chessboard |
| "Nearest/closest" | Nearest gate |
| "Spread/flood" | Rotting oranges |

### Graph Problem Keywords
- "connected"
- "reachable"
- "path"
- "cycle"
- "dependency"
- "prerequisite"
- "neighbors"
- "adjacent"
- "island"
- "transform into"

---

## How to Think About These Problems

### The Exploration Mental Model

```
Graph exploration = Visiting all reachable nodes exactly once

DFS: Go DEEP first, backtrack when stuck
     Like exploring a maze by always turning left

BFS: Go WIDE first, level by level
     Like ripples spreading from a stone dropped in water
```

### DFS Mental Model
```
Stack: [A]
Visit A → Push neighbors → Stack: [B, C]
Visit C → Push neighbors → Stack: [B, D, E]
Visit E → No unvisited neighbors → Stack: [B, D]
Visit D → ...

OR recursively:
visit(node):
    mark as visited
    for each neighbor:
        if not visited: visit(neighbor)
```

### BFS Mental Model (Levels)
```
Level 0: [A]           ← start
Level 1: [B, C]        ← A's neighbors
Level 2: [D, E, F]     ← B and C's neighbors
Level 3: [G]           ← D, E, F's neighbors

Distance from A to any node = its level number
```

### Grid as Graph
```
Grid cell (r, c) is a node
Neighbors: (r-1,c), (r+1,c), (r,c-1), (r,c+1)

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};
for (int i = 0; i < 4; i++) {
    int nr = r + dr[i], nc = c + dc[i];
    // check bounds and visit (nr, nc)
}
```

---

## Solution Templates

### DFS: Recursive (Connected Components)
```cpp
void dfs(int node, std::vector<std::vector<int>>& adj,
         std::vector<bool>& visited) {
    visited[node] = true;

    for (int neighbor : adj[node]) {
        if (!visited[neighbor]) {
            dfs(neighbor, adj, visited);
        }
    }
}

int countComponents(int n, std::vector<std::vector<int>>& adj) {
    std::vector<bool> visited(n, false);
    int count = 0;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfs(i, adj, visited);
            count++;
        }
    }
    return count;
}
```

### DFS: Grid (Number of Islands)
```cpp
void dfs(std::vector<std::vector<char>>& grid, int r, int c) {
    if (r < 0 || r >= grid.size() || c < 0 || c >= grid[0].size()) return;
    if (grid[r][c] != '1') return;

    grid[r][c] = '0';  // Mark visited by modifying grid

    dfs(grid, r - 1, c);
    dfs(grid, r + 1, c);
    dfs(grid, r, c - 1);
    dfs(grid, r, c + 1);
}

int numIslands(std::vector<std::vector<char>>& grid) {
    int count = 0;
    for (int r = 0; r < grid.size(); r++) {
        for (int c = 0; c < grid[0].size(); c++) {
            if (grid[r][c] == '1') {
                dfs(grid, r, c);
                count++;
            }
        }
    }
    return count;
}
```

### BFS: Shortest Path
```cpp
int shortestPath(int start, int end, std::vector<std::vector<int>>& adj) {
    std::queue<int> q;
    std::vector<int> dist(n, -1);

    q.push(start);
    dist[start] = 0;

    while (!q.empty()) {
        int node = q.front(); q.pop();

        if (node == end) return dist[end];

        for (int neighbor : adj[node]) {
            if (dist[neighbor] == -1) {  // Not visited
                dist[neighbor] = dist[node] + 1;
                q.push(neighbor);
            }
        }
    }
    return -1;  // Not reachable
}
```

### BFS: Level-by-Level
```cpp
void bfsLevels(int start, std::vector<std::vector<int>>& adj) {
    std::queue<int> q;
    std::vector<bool> visited(n, false);

    q.push(start);
    visited[start] = true;
    int level = 0;

    while (!q.empty()) {
        int levelSize = q.size();  // Nodes at current level

        for (int i = 0; i < levelSize; i++) {
            int node = q.front(); q.pop();
            // Process node at this level

            for (int neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        level++;
    }
}
```

### DFS: Cycle Detection (Directed Graph)
```cpp
bool hasCycle(int node, std::vector<std::vector<int>>& adj,
              std::vector<int>& state) {
    // state: 0 = unvisited, 1 = in current path, 2 = done
    state[node] = 1;  // Currently visiting

    for (int neighbor : adj[node]) {
        if (state[neighbor] == 1) return true;  // Back edge = cycle
        if (state[neighbor] == 0 && hasCycle(neighbor, adj, state)) {
            return true;
        }
    }

    state[node] = 2;  // Done with this node
    return false;
}
```

### Topological Sort (Kahn's Algorithm - BFS)
```cpp
std::vector<int> topologicalSort(int n, std::vector<std::vector<int>>& adj) {
    std::vector<int> inDegree(n, 0);
    for (int u = 0; u < n; u++) {
        for (int v : adj[u]) {
            inDegree[v]++;
        }
    }

    std::queue<int> q;
    for (int i = 0; i < n; i++) {
        if (inDegree[i] == 0) q.push(i);
    }

    std::vector<int> order;
    while (!q.empty()) {
        int node = q.front(); q.pop();
        order.push_back(node);

        for (int neighbor : adj[node]) {
            inDegree[neighbor]--;
            if (inDegree[neighbor] == 0) {
                q.push(neighbor);
            }
        }
    }

    // If order.size() != n, there's a cycle
    return order;
}
```

---

## Common Mistakes

1. **Forgetting to mark visited BEFORE enqueueing (BFS)**
   ```cpp
   // Wrong: mark when dequeuing
   q.push(neighbor);
   // later: visited[neighbor] = true;  // Too late! May enqueue duplicates

   // Right: mark when enqueueing
   visited[neighbor] = true;
   q.push(neighbor);
   ```

2. **Stack overflow with deep recursion**
   ```cpp
   // Convert to iterative DFS for very deep graphs
   std::stack<int> st;
   st.push(start);
   while (!st.empty()) { /* ... */ }
   ```

3. **Modifying grid but forgetting original state is needed**
   ```cpp
   // Either: use separate visited array
   // Or: restore grid after DFS if needed
   ```

4. **Wrong cycle detection for undirected graphs**
   ```cpp
   // For undirected: track parent to avoid false positive
   // edge A-B doesn't mean A→B→A is a cycle
   ```

---

## Complexity Analysis

| Algorithm | Time | Space |
|-----------|------|-------|
| DFS | O(V + E) | O(V) stack |
| BFS | O(V + E) | O(V) queue |
| Grid DFS/BFS | O(m × n) | O(m × n) |

---

## BFS vs DFS Decision Guide

| Need | Use |
|------|-----|
| Shortest path (unweighted) | BFS |
| Any path | DFS (simpler) |
| All paths | DFS with backtracking |
| Level information | BFS |
| Topological sort | Either (DFS is common) |
| Cycle detection | DFS (easier with colors) |
| Connected components | Either |
| Memory constrained, deep graph | BFS |
| Memory constrained, wide graph | DFS |

---

## Interview Tips

1. **Clarify the graph type**: Directed? Weighted? Cyclic?
2. **Choose representation**: Adjacency list for sparse, matrix for dense
3. **State BFS/DFS choice**: "Using BFS because I need shortest path"
4. **Handle disconnected graphs**: Loop through all nodes
5. **Grid problems ARE graph problems**: Each cell is a node

---

## Problems in This Category

| # | Problem | Algorithm | Key Insight |
|---|---------|-----------|-------------|
| 14 | Number of Islands | DFS/BFS | Count components, mark visited |
| 15 | Max Area of Island | DFS/BFS | Track size during exploration |
| 16 | Clone Graph | DFS/BFS | HashMap old→new for cycles |
| 17 | Course Schedule | DFS/Kahn's | Cycle detection = impossible |
| 18 | Word Ladder | BFS | Shortest transformation path |
| 19 | Pacific Atlantic | Multi-source BFS/DFS | Start from edges, find intersection |
