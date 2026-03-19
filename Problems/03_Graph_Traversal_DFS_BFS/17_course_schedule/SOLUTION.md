# Course Schedule - Solution

## The Core Insight

Prerequisites form a **directed graph**. Courses can be completed if and only if the graph has **no cycles**. A cycle means circular dependency (A requires B requires A).

## Problem Restatement

Can we find a valid **topological ordering** of the courses? Topological sort exists ⟺ graph is a DAG (Directed Acyclic Graph).

## Approach 1: DFS Cycle Detection

### Why It Works

During DFS, if we encounter a node that's currently being processed (on the recursion stack), we've found a back edge → cycle.

### Three-State Marking

```
0 = unvisited
1 = in progress (on current DFS path)
2 = completed (fully processed)
```

If we reach a node in state 1 from DFS, it's a cycle.

### Algorithm Steps

```
1. Build adjacency list from prerequisites
2. state[n] = array of 0s
3. For each node 0 to n-1:
   a. If hasCycle(node) returns true: return false
4. Return true

hasCycle(node):
  If state[node] == 1: return true   // Cycle!
  If state[node] == 2: return false  // Already safe

  state[node] = 1  // Mark in progress
  For each neighbor:
    If hasCycle(neighbor): return true
  state[node] = 2  // Mark complete
  Return false
```

### Walkthrough Example

```
numCourses = 4
prerequisites = [[1,0], [2,0], [3,1], [3,2]]

Graph: 0 → 1 → 3
       ↓     ↗
       2 ───┘

DFS from 0:
  state[0] = 1
  Visit 1: state[1] = 1, visit 3: state[3] = 1, state[3] = 2
           state[1] = 2
  Visit 2: state[2] = 1, visit 3: state[3] = 2 (done)
           state[2] = 2
  state[0] = 2

No cycle found → return true
```

### Cycle Example

```
prerequisites = [[1,0], [0,1]]

Graph: 0 ⟷ 1 (cycle)

DFS from 0:
  state[0] = 1
  Visit 1: state[1] = 1
           Visit 0: state[0] == 1 → CYCLE!
```

## Approach 2: Kahn's Algorithm (BFS Topological Sort)

### Why It Works

Repeatedly remove nodes with no incoming edges (in-degree 0). If all nodes
are removed, no cycle exists.

**Why cycles survive:** If nodes A → B → C → A form a cycle, each has at
least one predecessor inside the cycle. Removing nodes OUTSIDE the cycle
can decrement their in-degrees, but never below 1, because the in-cycle
predecessor is never removed (it also has in-degree >= 1 for the same
reason). No cycle node ever reaches in-degree 0, so none are ever enqueued.

**Why acyclic graphs are fully consumed:** A finite DAG must contain at
least one node with in-degree 0 (proof: follow predecessors backward;
since there are no cycles, the chain must terminate at a node with no
predecessors). Removing that node may create new in-degree 0 nodes. By
induction on the number of nodes, eventually all are removed. Formally:
after removing k nodes, the remaining subgraph is still a DAG (removing
nodes cannot create cycles), so it still has an in-degree 0 node if it is
non-empty.

### Algorithm Steps

```
1. Build adjacency list and compute in-degree for each node
2. Queue = all nodes with in-degree 0
3. processed = 0
4. While queue not empty:
   a. node = queue.pop()
   b. processed++
   c. For each neighbor:
      - in_degree[neighbor]--
      - If in_degree[neighbor] == 0: queue.push(neighbor)
5. Return processed == numCourses
```

### Walkthrough Example

```
prerequisites = [[1,0], [2,0], [3,1], [3,2]]

in_degree: [0, 1, 1, 2]  (courses 1,2 need 0; course 3 needs 1,2)
queue: [0]

Process 0: processed=1, decrement neighbors 1,2
  in_degree: [0, 0, 0, 2], queue: [1, 2]

Process 1: processed=2, decrement neighbor 3
  in_degree: [0, 0, 0, 1], queue: [2]

Process 2: processed=3, decrement neighbor 3
  in_degree: [0, 0, 0, 0], queue: [3]

Process 3: processed=4

processed == 4 == numCourses → return true
```

## Complexity Analysis

**Both approaches:**
- Time: O(V + E) where V = courses, E = prerequisites
- Space: O(V + E) for adjacency list

## Which Approach to Use?

| Factor | DFS | BFS (Kahn's) |
|--------|-----|--------------|
| Code simplicity | Slightly simpler | More explicit |
| Finding one valid order | Reverse post-order | Natural order |
| Finding cycle path | Can track path | Harder |
| Parallelism | Less suitable | Batch processing friendly |

Both work well for this problem.

## Edge Cases

1. **No prerequisites**: All courses independent → true
2. **Self-loop**: [1,1] means course 1 requires itself → cycle
3. **Disconnected components**: Multiple independent chains → each must be acyclic
4. **Linear chain**: [1,0], [2,1], [3,2] → true (no cycle)

## Follow-up: Course Schedule II

If asked to **return a valid order** (not just true/false):

**DFS**: Record nodes in post-order, reverse at end.

```cpp
void dfs(int node) {
    state[node] = 1;
    for (int next : adj[node]) dfs(next);
    state[node] = 2;
    result.push_back(node);  // Add after all dependencies
}
// Reverse result at end
```

**Why reverse post-order is a valid topological ordering:** A node receives
its post-order timestamp (state = 2, appended to `result`) only after ALL
its descendants in the DFS tree have been fully processed. If edge u → v
exists, there are two cases:

1. v is discovered during DFS from u (v is a descendant). Then v finishes
   before u. In post-order, v appears before u. After reversal, u appears
   before v. Correct.

2. v is already fully processed (state = 2) when u examines it. Then v is
   already in `result` before u is appended. After reversal, u appears
   before v. Correct.

3. v is in progress (state = 1) when u examines it. This means u is a
   descendant of v, so edge u → v is a back edge — a cycle. This case is
   caught by the cycle detection and never reaches the ordering step.

In all valid (acyclic) cases, the reversal places u before v for every edge
u → v. This is exactly the topological ordering definition.

**BFS (Kahn's)**: Order is naturally produced — no reversal needed.

```cpp
while (!queue.empty()) {
    int node = queue.front(); queue.pop();
    result.push_back(node);  // Add when in-degree becomes 0
    // ... decrement neighbors
}
```

A node is appended only after all its predecessors have been appended
(that is when its in-degree drops to 0). So for every edge u → v, u
appears before v in the output. This is the topological order directly.
