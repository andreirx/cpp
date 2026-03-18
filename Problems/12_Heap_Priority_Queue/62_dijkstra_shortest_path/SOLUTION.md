# Dijkstra's Shortest Path - Solution

## The Core Insight

Greedily process the unvisited vertex with smallest known distance. Update neighbors' distances. Priority queue enables efficient extraction of minimum.

## Algorithm Steps

```
1. Initialize distances: dist[source] = 0, dist[others] = infinity
2. Priority queue with (distance, vertex), start with (0, source)
3. While queue not empty:
   a. Extract (d, u) with minimum distance
   b. If d > dist[u]: skip (outdated entry)
   c. For each neighbor v of u:
      - RELAX edge (u, v):
        If dist[u] + weight(u,v) < dist[v]:
          Update dist[v] = dist[u] + weight(u,v)
          Push (dist[v], v) to queue
4. Return dist array
```

### What is Edge Relaxation?

The term "relaxation" comes from treating each distance estimate `dist[v]` as a
constraint: `dist[v] ≤ dist[u] + w(u,v)` for every edge (u,v). Initially these
constraints are violated (all distances are infinity). Each relaxation step tightens
one constraint:

```
relax(u, v, w):
    if dist[u] + w < dist[v]:
        dist[v] = dist[u] + w    // Tighten the estimate
```

After the algorithm completes, ALL constraints are satisfied simultaneously, meaning
every `dist[v]` is the true shortest path distance. The name "relaxation" is
borrowed from numerical methods where iterative refinement "relaxes" constraints
toward a fixed point.

## Walkthrough Example

```
Graph:
    1 --4-- 2
    |      /|
    2    1  3
    |  /    |
    3 --5-- 4

Source: 1

Initial: dist = [0, ∞, ∞, ∞], pq = [(0,1)]

Pop (0,1): process neighbors
  → 2: dist[2] = 0+4 = 4, push (4,2)
  → 3: dist[3] = 0+2 = 2, push (2,3)
  pq = [(2,3), (4,2)]

Pop (2,3): process neighbors
  → 2: 2+1=3 < 4, update dist[2]=3, push (3,2)
  → 4: dist[4] = 2+5 = 7, push (7,4)
  pq = [(3,2), (4,2), (7,4)]

Pop (3,2): process neighbors
  → 4: 3+3=6 < 7, update dist[4]=6, push (6,4)
  pq = [(4,2), (6,4), (7,4)]

Pop (4,2): d=4 > dist[2]=3, skip (outdated)

Pop (6,4): already processed effectively

Pop (7,4): d=7 > dist[4]=6, skip

Final: dist = [0, 4, 3, 2, 6]
       But wait, dist[2]=3 not 4
```

Let me redo:
```
Final: dist = {1:0, 2:3, 3:2, 4:6}
Path 1→2: 1→3→2 (cost 3)
Path 1→3: 1→3 (cost 2)
Path 1→4: 1→3→2→4 (cost 6)
```

## Why Dijkstra Is Correct

**Claim:** When vertex u is extracted from the priority queue with distance d,
d equals the true shortest path distance from source to u.

**Proof by contradiction (informal):**

Suppose vertex u is extracted with distance d, but there exists a shorter path P
from source to u with total weight d' < d. Trace path P from source toward u.
At some point, P crosses from a "processed" vertex x to an "unprocessed" vertex y:

```
source ──...──> x ──w──> y ──...──> u
         (processed)  (not yet processed)
```

Since x was already processed (extracted earlier), its distance is correct by
induction. When x was processed, edge (x, y) was relaxed, so:

```
dist[y] ≤ dist[x] + w(x, y)
```

The remaining path from y to u has non-negative total weight (ALL edges are
non-negative), so:

```
d' = cost(source → x → y → ... → u) ≥ dist[y]
```

But u was extracted with the minimum distance d from the queue, and y is still
in the queue, so:

```
d ≤ dist[y] ≤ d'
```

This contradicts d' < d. Therefore no shorter path exists.

**The critical assumption:** All edge weights ≥ 0. Without this, the path from
y to u could have negative weight, making d' < dist[y] possible, and the proof
breaks. This is exactly why Dijkstra fails with negative edges.

## Complexity Analysis

**Time: O((V + E) log V)**
- Each vertex extracted once: O(V log V)
- Each edge examined once, possibly pushing to heap: O(E log V)

**Space: O(V + E)** for graph + O(V) for heap

## C++ Implementation

```cpp
vector<int> dijkstra(int n, vector<vector<pair<int,int>>>& adj, int src) {
    vector<int> dist(n, INT_MAX);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();

        if (d > dist[u]) continue;  // Outdated entry

        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}
```

## Why Skip Outdated Entries? (Lazy Deletion vs Decrease-Key)

The textbook version of Dijkstra uses a **decrease-key** operation: when `dist[v]`
improves, update v's priority directly inside the heap. This requires a heap that
supports efficient key modification.

**The problem:** `std::priority_queue` does NOT support decrease-key. You cannot
find and modify an element inside it. A Fibonacci heap supports O(1) amortized
decrease-key, giving Dijkstra an overall O(V log V + E) complexity — but Fibonacci
heaps are complex and have poor cache behavior in practice.

**The practical solution: Lazy deletion.** Instead of modifying existing entries,
push a NEW entry `(new_dist, v)` and leave the old entry in the heap. When an old
entry `(old_dist, v)` is eventually extracted, check `old_dist > dist[v]` — if true,
this entry is stale (we already found a better path), so skip it.

```
Example: vertex 3 is pushed twice
  Push (7, 3)     ← initial estimate
  Later: dist[3] improved to 4
  Push (4, 3)     ← better estimate

Heap now contains both (7, 3) and (4, 3)

Extract (4, 3): 4 == dist[3] → process normally
Extract (7, 3): 7 > dist[3]=4 → skip (outdated)
```

**Correctness:** The first extraction of vertex v always has `d == dist[v]` because
the min-heap extracts the smallest distance first. All subsequent extractions of v
are outdated.

**Complexity impact:** The heap may contain up to O(E) entries instead of O(V)
(one per edge relaxation). This changes the complexity to O((V + E) log E). Since
E ≤ V² for simple graphs, log E ≤ 2 log V, so O((V + E) log E) = O((V + E) log V).
Same asymptotic class, simpler implementation.

## Why Dijkstra Doesn't Work with Negative Edges

```
A --1--> B --(-2)--> C
|                    ↑
+--------3-----------+

From A: dist[B]=1, dist[C]=3
Process B: dist[C] = 1+(-2) = -1 < 3, update

But if C was processed before B with dist[C]=3,
we'd miss the better path through B.
```

Use Bellman-Ford for negative edges.

## Edge Cases

1. **Disconnected graph**: Some dist remain infinity
2. **Single vertex**: dist[0] = 0
3. **Self-loop**: Ignored (doesn't improve distance)
4. **Parallel edges**: Take minimum weight

## Variants

### Single Source to Single Target
```cpp
if (u == target) return dist[target];
```

Early termination when target is popped.

### Reconstruct Path
```cpp
vector<int> parent(n, -1);
// When updating: parent[v] = u;
// Backtrack from target to source using parent
```

## Related Algorithms

| Algorithm | Use Case | Time |
|-----------|----------|------|
| Dijkstra | Non-negative weights | O((V+E) log V) |
| Bellman-Ford | Negative weights (no negative cycles) | O(V × E) |
| Floyd-Warshall | All-pairs shortest paths | O(V³) |
| A* | Heuristic-guided (games, maps) | O((V+E) log V) |

### Bellman-Ford

Relaxes ALL edges V-1 times. After iteration i, all shortest paths using ≤ i edges
are correct. Since a shortest path in a graph with V vertices has at most V-1 edges,
V-1 iterations suffice. An additional iteration detects negative cycles: if any
distance improves, a negative cycle exists (a path that gets shorter with each loop).

**Why it handles negative edges:** Unlike Dijkstra, Bellman-Ford does not commit to
a vertex's distance being final after extraction. It re-examines all edges repeatedly,
allowing distances to decrease as negative-weight paths are discovered.

### A*

Dijkstra with a heuristic. Instead of extracting the vertex with smallest `dist[v]`,
extract the one with smallest `dist[v] + h(v)`, where `h(v)` estimates the remaining
distance from v to the target. If h is **admissible** (never overestimates true
remaining distance), A* finds the optimal path. If h is also **consistent**
(h(u) ≤ w(u,v) + h(v) for all edges), no vertex needs re-processing.

**Effect:** A* explores vertices "toward" the target rather than in all directions,
often visiting far fewer vertices than Dijkstra on spatial graphs (maps, grids).
