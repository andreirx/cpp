# Critical Connections in a Network

**Difficulty:** Hard
**Frequency:** Medium
**Category:** Graph, DFS, Tarjan's Algorithm, Bridge Finding

## Problem Statement

There are `n` servers numbered from `0` to `n - 1` connected by undirected server-to-server `connections` forming a network where `connections[i] = [ai, bi]` represents a connection between servers `ai` and `bi`. Any server can reach other servers directly or indirectly through the network.

A **critical connection** is a connection that, if removed, will make some servers unable to reach some other servers.

Return all critical connections in the network in any order.

## Constraints

- `2 <= n <= 10^5`
- `n - 1 <= connections.length <= 10^5`
- `0 <= ai, bi <= n - 1`
- `ai != bi`
- There are no repeated connections.

## Examples

### Example 1
```
Input: n = 4, connections = [[0,1],[1,2],[2,0],[1,3]]
Output: [[1,3]]
Explanation:
  0 -- 1 -- 3
  |    |
  +----2

  Removing [1,3] disconnects server 3.
  Other edges are in a cycle 0-1-2-0, so none are critical.
```

### Example 2
```
Input: n = 2, connections = [[0,1]]
Output: [[0,1]]
Explanation: Only one edge, removing it disconnects the network.
```

## Key Insight

This is the **bridge-finding** problem in graph theory. A bridge is an edge whose removal disconnects the graph.

**Tarjan's Algorithm** finds all bridges in O(V + E):
- Perform DFS, tracking discovery time for each node
- Track the "low-link" value: earliest reachable node via back edges
- Edge (u, v) is a bridge if low[v] > disc[u]
  - This means v cannot reach u or any ancestor of u without using edge (u,v)

Why this works:
- If v can reach an ancestor of u through back edges, removing (u,v) doesn't disconnect v
- If v's lowest reachable point is still below u, then (u,v) is the only path
