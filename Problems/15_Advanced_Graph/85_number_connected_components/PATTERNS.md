# Patterns to Recognize - Number of Connected Components

## Pattern Category
**Union-Find (Disjoint Set Union)** / Graph Traversal

## Recognition Triggers

1. **"Connected components"** - Classic Union-Find application
2. **"Groups of connected elements"** - Union-Find
3. **"Are X and Y connected?"** - Union-Find for connectivity queries
4. **"Merge groups"** - Union operation

## Union-Find Data Structure

```
Core idea: Each element points to a "parent"
Elements with same root are in same component

Initial state (n=5):
parent: [0, 1, 2, 3, 4]  // each is own parent

After union(0,1):
parent: [1, 1, 2, 3, 4]  // 0 points to 1

After union(1,2):
parent: [1, 2, 2, 3, 4]  // 1 points to 2

Find(0): 0 -> 1 -> 2, root is 2
Find(1): 1 -> 2, root is 2
Same root = same component
```

## Two Key Optimizations

### 1. Path Compression
```cpp
int find(int x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]);  // Point directly to root
    }
    return parent[x];
}
```
Flattens tree during find operations.

### 2. Union by Rank/Size
```cpp
void unite(int x, int y) {
    int rx = find(x), ry = find(y);
    if (rx == ry) return;  // Already connected

    // Attach smaller tree under larger
    if (rank[rx] < rank[ry]) swap(rx, ry);
    parent[ry] = rx;
    if (rank[rx] == rank[ry]) rank[rx]++;
}
```
Keeps trees balanced.

## Time Complexity with Both Optimizations

- Single find/union: O(alpha(n)) - inverse Ackermann, practically O(1)
- m operations: O(m * alpha(n)) - nearly linear

Without optimizations: O(n) per operation, O(m*n) total.

## Algorithm for This Problem

```
1. Initialize: parent[i] = i, components = n
2. For each edge (a, b):
   - If find(a) != find(b):
     - union(a, b)
     - components--
3. Return components
```

## Alternative: DFS Approach

```cpp
int count = 0;
vector<bool> visited(n, false);

for (int i = 0; i < n; i++) {
    if (!visited[i]) {
        dfs(i);  // Mark all reachable nodes
        count++;
    }
}
```

## Comparison

| Approach | Build Time | Query Time | Space |
|----------|------------|------------|-------|
| Union-Find | O(E * alpha(n)) | O(alpha(n)) | O(n) |
| DFS | O(V + E) | O(V + E) | O(V + E) |

Union-Find is better when:
- Edges arrive dynamically
- Need repeated connectivity queries

DFS is simpler when:
- One-time component counting
- Already have adjacency list

## Common Mistakes

1. **Forgetting isolated nodes**: Nodes with no edges are their own components
2. **Not using path compression**: Leads to O(n) per find
3. **Wrong union direction**: Can cause unbalanced trees
4. **Counting wrong**: Decrement only when actually merging different components

## Related Problems

- Redundant Connection (find the cycle-causing edge)
- Accounts Merge (Union-Find with string mapping)
- Number of Islands (grid-based components)
- Graph Valid Tree (n-1 edges + 1 component)

## Interview Context

Union-Find is a must-know data structure:
- Explain path compression intuitively
- Explain union by rank/size
- Know the nearly-constant time complexity
- Recognize when to use vs. simple DFS
