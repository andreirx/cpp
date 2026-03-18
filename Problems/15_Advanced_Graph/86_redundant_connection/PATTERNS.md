# Patterns to Recognize - Redundant Connection

## Pattern Category
**Union-Find Cycle Detection** in undirected graph

## Recognition Triggers

1. **"Tree with extra edge"** - Find the cycle-creating edge
2. **"Redundant edge"** - Edge that doesn't add connectivity
3. **"Remove to make tree"** - Tree has exactly n-1 edges
4. **"Last edge in input"** - Process sequentially, track last violation

## Core Insight

A tree with n nodes has exactly n-1 edges. Adding one more edge creates exactly one cycle. The redundant edge is any edge in that cycle.

```
Tree (n-1 edges):          Graph (n edges):
    1                          1
   / \                        /|\
  2   3                      2 | 3
                              \|/
                               4  <- cycle: 1-2-4-3-1
```

## Why Union-Find

Process edges in order. For each edge (a, b):
- If find(a) == find(b): Already connected! This edge creates a cycle
- Otherwise: Union them, edge is necessary

```cpp
for (auto& edge : edges) {
    int a = edge[0], b = edge[1];
    if (find(a) == find(b)) {
        return edge;  // This edge is redundant!
    }
    unite(a, b);
}
```

## Algorithm Walkthrough

```
edges = [[1,2], [1,3], [2,3]]

Process [1,2]:
  find(1)=1, find(2)=2 -> different
  union(1,2): parent[1]=2
  parent = [_, 2, 2, 3]

Process [1,3]:
  find(1)=2, find(3)=3 -> different
  union(1,3): parent[2]=3
  parent = [_, 2, 3, 3]

Process [2,3]:
  find(2)=3, find(3)=3 -> SAME!
  Edge [2,3] creates cycle -> return it
```

## Why "Last in Input"?

The problem says if multiple edges could be removed, return the last one. Since we process in order and return on first cycle detection, we naturally get the answer.

Example where multiple edges work:
```
Cycle: 1 - 2 - 3 - 1
Edges: [[1,2], [2,3], [3,1]]

Any of these edges could be removed.
We process in order, find [3,1] creates cycle.
[3,1] is indeed last in input - correct!
```

## Time & Space

| Operation | Complexity |
|-----------|------------|
| Time | O(n * alpha(n)) - nearly O(n) |
| Space | O(n) - parent and rank arrays |

## Common Mistakes

1. **0-indexed vs 1-indexed**: Problem uses 1 to n, adjust arrays accordingly
2. **Not using path compression**: Can lead to O(n^2) in worst case
3. **Returning wrong edge**: Return the edge itself, not just the nodes

## Edge Cases

1. **Triangle**: [[1,2],[2,3],[1,3]] - Any edge works, return last
2. **Long cycle**: Many edges before cycle - check all
3. **Early redundant edge**: Still need to process all to find "last" one - wait, we find FIRST redundant which IS the cycle-causing one

## Variant: Redundant Connection II (Directed Graph)

Harder problem where the graph is directed. Requires handling:
- Node with two parents
- Cycle without dual-parent node

That problem needs different approach (try removing each candidate edge).

## Cross-References: Union-Find Across the Problem Set

Union-Find is the core data structure here. It also serves as the engine inside Kruskal's
algorithm, which appears in two other problems:

| Problem | Union-Find role | What's extracted |
|---|---|---|
| **This (86)** | Detect cycle (find returns same root) | The cycle-creating edge itself |
| **81 (Min Effort)** | Kruskal's: add edges until source-dest connected | Last edge weight (minimax answer) |
| **121 (Min Cost Connect)** | Kruskal's: add edges until all nodes connected | Sum of edge weights (MST cost) |

All three use the same Union-Find operations: `find()` for component membership,
`unite()` for merging. The difference is what triggers termination and what value you
return.

## Related Problems

- Number of Connected Components (Problem 85)
- Graph Valid Tree (check: n-1 edges + 1 component)
- Accounts Merge (Problem 88)
- Minimize Malware Spread
- Problem 81: Path with Minimum Effort (Kruskal's for minimax path)
- Problem 121: Min Cost to Connect All Points (Kruskal's for full MST)

## Interview Tips

- Start by explaining: "Tree has n-1 edges, n edges means exactly one cycle"
- Union-Find is the natural choice for incremental connectivity
- Mention path compression and union by rank for optimal complexity
