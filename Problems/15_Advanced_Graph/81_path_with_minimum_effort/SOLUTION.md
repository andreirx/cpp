# Path with Minimum Effort - Solution

## Physical Intuition

You're hiking. You hate steep steps. You don't care how many steps you take or how far
you walk — you only care about the single worst step on your entire route. Your legs can
handle a 2-meter climb. They cannot handle a 6-meter climb. You want to find the route
where that single worst step is as small as possible.

This is fundamentally different from shortest path. In shortest path, every edge
contributes additively — you're minimizing total cost. Here, only the worst edge matters.
The 99 easy steps are irrelevant. The one hard step defines the route.

## Why "Minimax"

The name comes from two nested optimizations:

- **Inner (max)**: Given a specific path, its cost is the **maximum** edge weight along
  that path. This is not a choice — it's a fact about the path.
- **Outer (min)**: Across all possible paths from source to destination, you want the one
  with the **minimum** such maximum.

So: **min** over all paths of (**max** edge weight on that path). Min of max. Minimax.

## Modeling the Grid as a Graph

The grid is an implicit graph. Before any algorithm applies, you must define three things:

**Nodes**: Each cell (r, c) is a node. An MxN grid has M*N nodes.

**Edges**: Each cell connects to its 4-directional neighbors (up/down/left/right). An
interior cell has 4 edges; corners have 2; border cells have 3. Total unique edges in the
grid: roughly 2*M*N (each pair of adjacent cells produces one undirected edge).

**Edge weights**: The cost lives on **edges**, not nodes. The weight between adjacent
cells (r1,c1) and (r2,c2) is:
```
weight = |heights[r1][c1] - heights[r2][c2]|
```
This is a **transition cost** — how hard is it to step from one cell to the next. The
absolute height values are irrelevant. A cell at elevation 1000 next to a cell at
elevation 1001 has edge weight 1. The transition is cheap despite both values being large.

**Path cost**: max(edge weights along path). Not sum. The minimax definition.

**Initial cost at source**: 0. You start at (0,0) with no transitions taken, so no edge
weight has been encountered yet.

**Contrast with Problem 82 (Swim in Rising Water)**: There, cost lives on **nodes** —
you need the water level high enough to physically exist in each cell. The absolute cell
value matters. Here, only the differences between adjacent cells matter. Same grid
structure, fundamentally different cost model.

This modeling step determines everything downstream:
- **Dijkstra** operates on the implicit graph directly — edges are generated on the fly
  during relaxation by checking 4-directional neighbors
- **Kruskal's** requires explicitly generating all edges upfront into a list, then sorting
  by weight
- **Binary search + BFS** treats each edge as passable/impassable at a given threshold

## The Core Insight

This is Dijkstra with a modified cost function. Instead of minimizing the SUM of edge
weights, we minimize the MAXIMUM edge weight on the path. The relaxation becomes:
- `dist[v] = min(dist[v], max(dist[u], edgeWeight(u,v)))`

## Why Dijkstra's Greedy Property Survives

Dijkstra works because of a specific mathematical property: when you pop a node from the
heap, you know its cost is final. No future path can improve it.

For standard Dijkstra (sum of weights), the argument is: all remaining edges have
non-negative weight, so any alternative path through unvisited nodes can only add more cost.

For minimax, the argument is structurally identical but with a different operator:

**Standard**: `cost(path + edge) = cost(path) + weight(edge) >= cost(path)`
Adding an edge can only increase or maintain the sum.

**Minimax**: `cost(path + edge) = max(cost(path), weight(edge)) >= cost(path)`
Adding an edge can only increase or maintain the maximum.

Both satisfy the same **monotonicity property**: extending a path never reduces its cost.
That's the only thing Dijkstra needs. The heap guarantees you process nodes in order of
their optimal cost, and monotonicity guarantees no future discovery can beat the cost you
already found.

The relaxation changes from:
```
// Standard: sum accumulation
if (dist[u] + weight(u,v) < dist[v])
    dist[v] = dist[u] + weight(u,v)

// Minimax: max accumulation
if (max(dist[u], weight(u,v)) < dist[v])
    dist[v] = max(dist[u], weight(u,v))
```

That single line is the entire difference. Everything else — the heap, the visited check,
the early termination — stays identical.

## Pattern Recognition: Operator Comparison Table

When you see a problem, ask: **what is the cost function combining edges along a path?**

| Combination | Algorithm | Example |
|---|---|---|
| Sum of edges | Standard Dijkstra | Shortest driving distance |
| Max of edges | Minimax Dijkstra | This problem, Swim in Rising Water |
| Product of edges | Dijkstra with log trick | Path with Maximum Probability |
| Min of edges | "Maximin" (flip the heap) | Maximum bottleneck path |

The recognition trigger is: the problem defines path cost as something other than a sum,
and that something is **monotone** (extending the path can't improve cost). If monotone,
Dijkstra works with the operator swapped.

If you see "minimum of maximum" or "maximum of minimum" in the problem statement, you're
looking at minimax/maximin. The grid + 4-directional movement is a secondary signal — the
primary signal is the cost function definition.

## Algorithm Steps

```
1. Initialize dist[0][0] = 0, all others = infinity
2. Min-heap with (effort, row, col), start with (0, 0, 0)
3. While heap not empty:
   a. Pop (effort, r, c)
   b. If (r, c) is destination, return effort
   c. Skip if effort > dist[r][c]
   d. For each 4-directional neighbor (nr, nc):
      - edgeWeight = |heights[nr][nc] - heights[r][c]|
      - newEffort = max(effort, edgeWeight)
      - If newEffort < dist[nr][nc]:
        * Update dist[nr][nc] = newEffort
        * Push (newEffort, nr, nc)
```

## Walkthrough Example

```
heights = [[1,2,2],
           [3,8,2],
           [5,3,5]]

Start: (0,0) with height 1
Target: (2,2) with height 5

Initial: dist[0][0] = 0, pq = [(0, 0, 0)]

Pop (0, 0, 0):
  Neighbors:
    (0,1): edgeWeight = |2-1| = 1, newEffort = max(0,1) = 1
    (1,0): edgeWeight = |3-1| = 2, newEffort = max(0,2) = 2
  pq = [(1, 0, 1), (2, 1, 0)]

Pop (1, 0, 1):
  Neighbors:
    (0,0): dist=0, skip
    (0,2): edgeWeight = |2-2| = 0, newEffort = max(1,0) = 1
    (1,1): edgeWeight = |8-2| = 6, newEffort = max(1,6) = 6
  pq = [(1, 0, 2), (2, 1, 0), (6, 1, 1)]

Pop (1, 0, 2):
  Neighbors:
    (0,1): dist=1, skip
    (1,2): edgeWeight = |2-2| = 0, newEffort = max(1,0) = 1
  pq = [(1, 1, 2), (2, 1, 0), (6, 1, 1)]

Pop (1, 1, 2):
  Neighbors:
    (0,2): dist=1, skip
    (1,1): newEffort = max(1,6) = 6, dist[1][1]=6, no improvement
    (2,2): edgeWeight = |5-2| = 3, newEffort = max(1,3) = 3
  dist[2][2] = 3
  pq = [(2, 1, 0), (3, 2, 2), (6, 1, 1)]

Pop (2, 1, 0):  <-- Key step: exploring bottom path
  Neighbors:
    (0,0): dist=0, skip
    (1,1): newEffort = max(2,5) = 5, no improvement over 6
    (2,0): edgeWeight = |5-3| = 2, newEffort = max(2,2) = 2
  dist[2][0] = 2
  pq = [(2, 2, 0), (3, 2, 2), (6, 1, 1)]

Pop (2, 2, 0):
  Neighbors:
    (1,0): dist=2, skip
    (2,1): edgeWeight = |3-5| = 2, newEffort = max(2,2) = 2
  dist[2][1] = 2
  pq = [(2, 2, 1), (3, 2, 2), (6, 1, 1)]

Pop (2, 2, 1):
  Neighbors:
    (2,0): dist=2, skip
    (1,1): newEffort = max(2,5) = 5, no improvement
    (2,2): edgeWeight = |5-3| = 2, newEffort = max(2,2) = 2
  dist[2][2] updated: 3 -> 2!
  pq = [(2, 2, 2), (3, 2, 2), (6, 1, 1)]

Pop (2, 2, 2):
  (2,2) is destination! Return effort = 2.
```

The optimal path is the bottom route: (0,0)->(1,0)->(2,0)->(2,1)->(2,2)
- (0,0)=1 -> (1,0)=3: diff=2
- (1,0)=3 -> (2,0)=5: diff=2
- (2,0)=5 -> (2,1)=3: diff=2
- (2,1)=3 -> (2,2)=5: diff=2
Maximum edge = 2

Dijkstra correctly finds this because (2, 2, 2) is popped before (3, 2, 2).

## Complexity Analysis

**Time: O(M * N * log(M * N))**
- Each cell pushed to heap at most once (after first optimal visit)
- Heap operations: O(log(M*N))
- Total cells: M * N

**Space: O(M * N)**
- Distance grid: O(M * N)
- Heap: O(M * N) worst case

## C++ Implementation: Dijkstra (Primary)

```cpp
int minimumEffortPath(vector<vector<int>>& heights) {
    int rows = heights.size();
    int cols = heights[0].size();

    vector<vector<int>> dist(rows, vector<int>(cols, INT_MAX));
    priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>,
                   greater<tuple<int,int,int>>> pq;

    dist[0][0] = 0;
    pq.push({0, 0, 0});

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (!pq.empty()) {
        int effort = get<0>(pq.top());
        int r = get<1>(pq.top());
        int c = get<2>(pq.top());
        pq.pop();

        if (r == rows - 1 && c == cols - 1) return effort;
        if (effort > dist[r][c]) continue;

        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                int edgeWeight = abs(heights[nr][nc] - heights[r][c]);
                int newEffort = max(effort, edgeWeight);

                if (newEffort < dist[nr][nc]) {
                    dist[nr][nc] = newEffort;
                    pq.push({newEffort, nr, nc});
                }
            }
        }
    }

    return 0;  // 1x1 grid case
}
```

## C++ Implementation: Binary Search + BFS (Alternative)

O(MN log(MAX_HEIGHT)). Conceptually simpler — "can I reach the end if I'm only allowed
to take steps of height difference <= X?" Binary search on X.

```cpp
bool canReach(vector<vector<int>>& heights, int maxEffort) {
    int rows = heights.size(), cols = heights[0].size();
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    queue<pair<int,int>> q;

    q.push({0, 0});
    visited[0][0] = true;

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        if (r == rows - 1 && c == cols - 1) return true;

        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i], nc = c + dc[i];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc]) {
                if (abs(heights[nr][nc] - heights[r][c]) <= maxEffort) {
                    visited[nr][nc] = true;
                    q.push({nr, nc});
                }
            }
        }
    }
    return false;
}

int minimumEffortPath(vector<vector<int>>& heights) {
    int lo = 0, hi = 1e6;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (canReach(heights, mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
```

## C++ Implementation: Union-Find / Kruskal's (Deep Insight)

Sort all edges by weight. Add them one by one. Stop when source and destination are
connected. The last edge added is the answer. O(MN log MN) for the sort.

This exploits a known graph theory result: **the minimax path between any two nodes lies
on the minimum spanning tree**. By building the MST in weight order and stopping at
connectivity, we find exactly the heaviest edge on that MST path — which is the minimax
answer.

```cpp
class UnionFind {
    vector<int> parent, rank_;
public:
    UnionFind(int n) : parent(n), rank_(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];  // path compression
            x = parent[x];
        }
        return x;
    }

    bool unite(int x, int y) {
        int px = find(x), py = find(y);
        if (px == py) return false;
        if (rank_[px] < rank_[py]) swap(px, py);
        parent[py] = px;
        if (rank_[px] == rank_[py]) rank_[px]++;
        return true;
    }

    bool connected(int x, int y) {
        return find(x) == find(y);
    }
};

int minimumEffortPath(vector<vector<int>>& heights) {
    int rows = heights.size(), cols = heights[0].size();
    // Collect all edges: (weight, cell1, cell2)
    vector<tuple<int,int,int>> edges;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int id = r * cols + c;
            if (r + 1 < rows) {
                int weight = abs(heights[r+1][c] - heights[r][c]);
                edges.push_back({weight, id, (r+1)*cols + c});
            }
            if (c + 1 < cols) {
                int weight = abs(heights[r][c+1] - heights[r][c]);
                edges.push_back({weight, id, r*cols + c + 1});
            }
        }
    }

    sort(edges.begin(), edges.end());

    UnionFind uf(rows * cols);
    int src = 0, dst = rows * cols - 1;

    for (auto& [w, u, v] : edges) {
        uf.unite(u, v);
        if (uf.connected(src, dst)) return w;
    }

    return 0;  // 1x1 grid case
}
```

## When to Mention Each Approach in an Interview

**Dijkstra (primary)**: O(MN log MN). Best general approach. Mention first.

**Binary search + BFS**: O(MN log(MAX_HEIGHT)). Mention as alternative if the interviewer
asks "is there another way?" Shows you can reframe graph problems as decision problems.

**Union-Find (Kruskal's)**: Mention if the interviewer asks about MST connection. This is
finding the minimax path via the minimum spanning tree, which is a known graph theory
result. This is the deepest insight and demonstrates Staff-level graph theory knowledge.

## Edge Cases

1. **1x1 grid**: Return 0 (no edges traversed)
2. **All same height**: Return 0 (all edges have weight 0)
3. **Very tall spike**: Must route around or accept high effort
