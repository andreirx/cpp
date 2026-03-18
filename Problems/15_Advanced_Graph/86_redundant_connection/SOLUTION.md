# Redundant Connection - Solution

## The Core Insight

A tree with n nodes has exactly n-1 edges. This graph has n edges (one extra). The extra edge must create a cycle. Find and remove that edge.

## Problem Restatement

Find the last edge in the input that, when added, completes a cycle.

## Approach: Union-Find

### Why It Works

Union-Find answers: "Are these two nodes already connected?"

Process edges in order:
- If nodes NOT connected: union them (edge is needed)
- If nodes ALREADY connected: this edge creates a cycle (redundant!)

Since we want the "last" such edge, and edges are processed in input order, the first edge we find that creates a cycle IS the answer (it's the last edge that could be removed).

### Algorithm

```
1. Initialize Union-Find with n nodes
2. For each edge [a, b] in order:
   a. If find(a) == find(b):
      - Nodes already connected
      - This edge creates cycle
      - Return this edge
   b. Else:
      - unite(a, b)
3. (Should not reach here if input is valid)
```

### Walkthrough Example 1

```
edges = [[1,2], [1,3], [2,3]]

Initial: parent = [_, 1, 2, 3] (1-indexed)

Edge [1,2]:
  find(1) = 1, find(2) = 2
  Different -> unite
  parent = [_, 2, 2, 3]

Edge [1,3]:
  find(1) = 2, find(3) = 3
  Different -> unite
  parent = [_, 2, 3, 3]

Edge [2,3]:
  find(2) = 3, find(3) = 3
  SAME! -> Cycle detected
  Return [2,3]
```

### Walkthrough Example 2

```
edges = [[1,2], [2,3], [3,4], [1,4], [1,5]]

Initial: parent = [_, 1, 2, 3, 4, 5]

Edge [1,2]: unite(1,2) -> parent[1] = 2
Edge [2,3]: unite(2,3) -> parent[2] = 3
Edge [3,4]: unite(3,4) -> parent[3] = 4

Now: 1->2->3->4 (all connected)

Edge [1,4]:
  find(1) = 4, find(4) = 4
  SAME! -> Cycle detected
  Return [1,4]

Note: [1,5] is never processed because we already found answer
```

## Why "Last Edge" is Natural

The problem says "return edge that occurs last in input" if multiple work.

Consider cycle 1-2-3-1 with edges [[1,2], [2,3], [3,1]]:
- Any of these edges could be removed to break the cycle
- But we process in order: [1,2] OK, [2,3] OK, [3,1] CYCLE!
- [3,1] is indeed the last edge - our algorithm naturally gives this

The key insight: we're building the tree incrementally. The edge that "completes" the cycle is by definition a later edge than those already in the partial tree.

## Complexity Analysis

**Time: O(n * alpha(n))**
- n edges to process
- Each find/union is O(alpha(n)) with path compression + union by rank
- alpha(n) is inverse Ackermann, practically constant

**Space: O(n)**
- Parent array: n entries
- Rank array: n entries

## Edge Cases

1. **Minimum size (n=3)**: Triangle, one edge is redundant
2. **Last edge is redundant**: Common case, algorithm handles naturally
3. **Early edge is redundant**: Won't happen - earlier edges build the tree
4. **1-indexed nodes**: Adjust array sizes (+1)

## Alternative: DFS Cycle Detection

```cpp
// For each edge, check if path exists without that edge
for (auto& edge : edges) {
    // Try removing this edge
    // DFS from edge[0] to edge[1]
    // If path exists, this edge is redundant
}
```

This is O(n^2) - much slower than Union-Find.

## Code Structure

```cpp
class UnionFind {
    vector<int> parent, rank_;
public:
    UnionFind(int n) : parent(n+1), rank_(n+1, 0) {
        for (int i = 0; i <= n; i++) parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    bool unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return false;  // Already connected!

        if (rank_[rx] < rank_[ry]) swap(rx, ry);
        parent[ry] = rx;
        if (rank_[rx] == rank_[ry]) rank_[rx]++;
        return true;
    }
};

vector<int> findRedundantConnection(vector<vector<int>>& edges) {
    UnionFind uf(edges.size());

    for (auto& edge : edges) {
        if (!uf.unite(edge[0], edge[1])) {
            return edge;  // This edge creates cycle
        }
    }
    return {};  // Should not reach here
}
```
