# Patterns to Recognize - Critical Connections (Bridges)

## Pattern Category
**Tarjan's Bridge-Finding Algorithm** / DFS with Timestamps

## Recognition Triggers

1. **"Critical edge"** or **"bridge"** - Edge whose removal disconnects graph
2. **"Single point of failure"** - Bridge in network topology
3. **"Cut edge"** - Same as bridge
4. **"Connectivity after removal"** - Bridge detection

## Key Concepts

### The DFS Tree and Edge Classification

When DFS explores a graph, the edges used to discover new nodes form a **DFS tree** — a
spanning tree of the graph. Every remaining edge connects a node to an ancestor in this
tree (a **back edge**).

Back edges provide redundant paths. A bridge exists exactly when a subtree has NO back
edge reaching above its connection point to the rest of the tree.

In undirected graphs, there are only tree edges and back edges. (Forward edges and cross
edges only appear in directed graphs.)

### Discovery Time (disc)
```
Order in which nodes are first visited during DFS.
disc[u] = timestamp when u was discovered.
Earlier disc = higher in the DFS tree (closer to root).
```

### Low-Link Value (low)
```
Earliest discovery time reachable from u's subtree.
low[u] answers: "How high can u or any descendant reach via back edges?"

low[u] = min of:
  1. disc[u] (itself)
  2. disc[v] for all back edges (u,v)   <- use disc[v], NOT low[v]
  3. low[v] for all tree edges (u,v)    <- propagate children's reach
```

### Bridge Condition
```
Edge (u,v) is a bridge if: low[v] > disc[u]

low[v] > disc[u] means: v's subtree cannot reach u or any ancestor of u.
The ONLY connection from v's subtree to the rest of the graph is (u,v).
Removing it disconnects v's subtree. BRIDGE.

low[v] <= disc[u] means: v's subtree has a back edge reaching u or higher.
Alternate path exists. NOT a bridge.
```

## Visual Example

```
Graph:  0 -- 1 -- 3
        |    |
        +----2

DFS from 0:
  Visit 0: disc[0]=0, low[0]=0
  Visit 1: disc[1]=1, low[1]=1
  Visit 2: disc[2]=2, low[2]=2
    Back edge 2->0: low[2] = min(2, disc[0]) = 0
  Return to 1: low[1] = min(1, low[2]) = 0
  Visit 3: disc[3]=3, low[3]=3
    No back edges
  Return to 1: low[3]=3 > disc[1]=1 -> BRIDGE: (1,3)
  Return to 0: low[1]=0 <= disc[0]=0 -> NOT bridge

Only bridge: [1,3]
```

## Algorithm

```cpp
void dfs(int u, int parent, int& time) {
    disc[u] = low[u] = time++;
    visited[u] = true;

    for (int v : adj[u]) {
        if (!visited[v]) {
            // Tree edge
            dfs(v, u, time);
            low[u] = min(low[u], low[v]);

            // Bridge check
            if (low[v] > disc[u]) {
                bridges.push_back({u, v});
            }
        } else if (v != parent) {
            // Back edge (not to parent)
            low[u] = min(low[u], disc[v]);
        }
    }
}
```

## Why Parent Check Matters

```
Edge (u, v) is bidirectional in undirected graph.
When we go from u to v, we don't want to consider
the edge back to u as a "back edge" - it's the same edge!

If v == parent: Skip (same edge we came from)
If v != parent and visited: True back edge, update low[u]
```

## Time & Space

| Metric | Complexity |
|--------|------------|
| Time | O(V + E) - single DFS |
| Space | O(V + E) - adjacency list + arrays |

## Common Mistakes

1. **Forgetting parent check**: Leads to false back edges
2. **Using wrong comparison**: `low[v] > disc[u]` not `>=`
3. **Not initializing arrays**: disc/low must start at 0 or unset value
4. **Directed vs undirected**: Algorithm differs for directed graphs

## Related Concepts

### Articulation Points (Cut Vertices)
Similar algorithm but for vertices whose removal disconnects graph.
Condition: For non-root u, if any child v has `low[v] >= disc[u]`

### Strongly Connected Components
Tarjan's SCC algorithm is related but for directed graphs.

## Related Problems

- Articulation Points in a Graph
- Strongly Connected Components
- Minimum Number of Days to Disconnect Island
- Network Delay Time

## Interview Context

Tarjan's algorithm is advanced but important:
- Understand discovery time vs low-link value
- Know the bridge condition and why it works
- Be able to trace through an example
- Recognize when problem reduces to bridge finding
