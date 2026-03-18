# Alien Dictionary - Solution

## The Core Insight

Build a directed graph where edge A->B means letter A comes before B. Extract edges by comparing adjacent words. Topological sort gives the alien alphabet order. Cycle means invalid input.

## How Topological Sort Works

### What It Is

A topological sort is a linear ordering of all vertices in a directed acyclic graph (DAG)
such that for every directed edge u -> v, vertex u appears before v in the ordering.

If there's an edge A -> B (meaning "A comes before B"), then A must appear earlier in the
output. Topological sort is the algorithm that finds such an ordering — or proves none
exists (because the graph has a cycle).

The ordering is **not unique**. If A -> C and B -> C but A and B have no edge between
them, then both "A B C" and "B A C" are valid topological orderings.

### Why Cycles Make It Impossible

If there's a cycle A -> B -> ... -> A, then:
- Edge A -> B requires A before B
- Path B -> ... -> A requires B before A

Contradiction. No linear ordering satisfies both. Topological sort exists **if and only
if** the graph is a DAG.

### Kahn's Algorithm (BFS Approach)

Physical intuition: imagine nodes as tasks with dependencies. A task can start only when
all its prerequisites are done. Tasks with no prerequisites can start immediately.

```
1. Compute in-degree for every node
   (in-degree = number of incoming edges = number of prerequisites)

2. Add all nodes with in-degree 0 to a queue
   (these have no prerequisites — they can go first)

3. While queue not empty:
   a. Pop a node, append it to the result
   b. For each outgoing edge from this node to a neighbor:
      - Decrement the neighbor's in-degree by 1
        (we "satisfied" one of its prerequisites)
      - If neighbor's in-degree reaches 0:
        add it to the queue (all its prerequisites are now met)

4. If result contains all nodes: valid topological order
   If not: the remaining nodes form a cycle (deadlock — each still
   has unsatisfied prerequisites pointing at each other)
```

**Why it's correct**: A node with in-degree 0 has no unsatisfied constraints. It can
safely be placed next without violating any edge. Removing it can only create new
in-degree-0 nodes, never invalidate an already-placed node.

**Why cycle detection is free**: If a cycle exists, every node in the cycle always has
in-degree >= 1 (each has at least one predecessor in the cycle). None of them ever enters
the queue. So after the algorithm finishes, `result.size() < total nodes`. The deficit
tells you a cycle exists without any explicit cycle-detection logic.

### DFS Approach (Reverse Postorder)

```
1. For each unvisited node, run DFS
2. After visiting ALL descendants of a node (postorder position),
   prepend it to the result (or push to stack and reverse at end)
3. The reverse of the DFS completion order IS the topological order
```

**Why reverse postorder works**: In DFS, a node finishes (reaches postorder) only after
all reachable descendants have finished. If there's an edge u -> v, then v finishes
before u — either because v was discovered during u's DFS (v is a descendant), or because
v was already fully processed before u's DFS reached it. Either way, in reverse
postorder, u appears before v. That's the topological sort requirement.

**Cycle detection with DFS** requires three states:
- **WHITE** (0 = unvisited): haven't seen this node yet
- **GRAY** (1 = visiting): currently in the recursion stack — DFS started but hasn't
  finished
- **BLACK** (2 = visited): fully processed — all descendants done

If during DFS you reach a GRAY node, you've found a **back edge** — a path from a node
back to its own ancestor. That's a cycle.

```cpp
// State: 0=unvisited, 1=visiting (in current path), 2=visited (done)
bool dfs(char c, map<char, set<char>>& adj,
         map<char, int>& state, string& result) {

    if (state[c] == 1) return false;  // GRAY: back edge = cycle
    if (state[c] == 2) return true;   // BLACK: already processed

    state[c] = 1;  // Mark GRAY (entering)

    for (char next : adj[c]) {
        if (!dfs(next, adj, state, result)) return false;
    }

    state[c] = 2;       // Mark BLACK (all descendants done)
    result = c + result; // Prepend = reverse postorder
    return true;
}
```

### Kahn's vs DFS: When to Use Which

| Aspect | Kahn's (BFS) | DFS |
|--------|-------------|-----|
| Cycle detection | Free (count processed nodes) | Explicit (3-color state) |
| Output order | Built forwards (append) | Built backwards (prepend/reverse) |
| Parallelism insight | Nodes at same "level" can run in parallel | Inherently sequential |
| Natural fit | When building order layer by layer | When already doing DFS traversal |

For this problem, Kahn's is more natural: cycle detection is free, and the "peeling"
metaphor (remove characters with no predecessors, repeat) maps directly to building an
alphabet from partial ordering constraints.

## Algorithm Steps

```
1. Initialize graph:
   - Add all unique characters as nodes
   - Initialize in-degrees to 0

2. Extract edges from adjacent word pairs:
   For each pair (words[i], words[i+1]):
   a. Check prefix invalidity: if words[i] is longer and starts with words[i+1], return ""
   b. Find first differing position j
   c. Add edge: words[i][j] -> words[i+1][j]

3. Topological sort (Kahn's algorithm):
   a. Add all nodes with in-degree 0 to queue
   b. While queue not empty:
      - Pop node, add to result
      - Decrement in-degree of all neighbors
      - Add neighbors with in-degree 0 to queue

4. If result length < total nodes, cycle exists, return ""
5. Return result string
```

## Walkthrough Example

```
words = ["wrt", "wrf", "er", "ett", "rftt"]

Step 1: Unique characters = {w, r, t, f, e}

Step 2: Compare adjacent pairs:
  "wrt" vs "wrf": first diff at index 2 -> t < f (edge: t -> f)
  "wrf" vs "er":  first diff at index 0 -> w < e (edge: w -> e)
  "er" vs "ett":  first diff at index 1 -> r < t (edge: r -> t)
  "ett" vs "rftt": first diff at index 0 -> e < r (edge: e -> r)

Graph:
  w -> e
  e -> r
  r -> t
  t -> f

In-degrees: w=0, e=1, r=1, t=1, f=1

Step 3: Kahn's algorithm
  Queue starts: [w] (in-degree 0)

  Pop w: result = "w"
    Decrement e: in-degree e = 0, add to queue
  Queue: [e]

  Pop e: result = "we"
    Decrement r: in-degree r = 0, add to queue
  Queue: [r]

  Pop r: result = "wer"
    Decrement t: in-degree t = 0, add to queue
  Queue: [t]

  Pop t: result = "wert"
    Decrement f: in-degree f = 0, add to queue
  Queue: [f]

  Pop f: result = "wertf"
  Queue: []

Result: "wertf" (length 5 = all nodes, no cycle)
```

## Complexity Analysis

**Time: O(C)** where C = total characters in all words
- Building graph: O(C) to process all characters
- Topological sort: O(V + E) where V = unique chars (<= 26), E = edges (<= words.length - 1)

**Space: O(1)** or O(26)
- Fixed alphabet size limits graph size

## C++ Implementation

```cpp
string alienOrder(vector<string>& words) {
    // Adjacency list and in-degree count
    unordered_map<char, unordered_set<char>> adj;
    unordered_map<char, int> indegree;

    // Initialize all characters
    for (const string& w : words) {
        for (char c : w) {
            if (adj.find(c) == adj.end()) {
                adj[c] = unordered_set<char>();
                indegree[c] = 0;
            }
        }
    }

    // Extract edges from adjacent pairs
    for (size_t i = 0; i < words.size() - 1; ++i) {
        const string& w1 = words[i];
        const string& w2 = words[i + 1];

        // Invalid: longer word cannot be prefix of shorter
        if (w1.size() > w2.size()) {
            bool isPrefix = true;
            for (size_t j = 0; j < w2.size(); ++j) {
                if (w1[j] != w2[j]) { isPrefix = false; break; }
            }
            if (isPrefix) return "";
        }

        // Find first difference
        size_t minLen = min(w1.size(), w2.size());
        for (size_t j = 0; j < minLen; ++j) {
            if (w1[j] != w2[j]) {
                // Add edge w1[j] -> w2[j] if not exists
                if (adj[w1[j]].find(w2[j]) == adj[w1[j]].end()) {
                    adj[w1[j]].insert(w2[j]);
                    indegree[w2[j]]++;
                }
                break;
            }
        }
    }

    // Kahn's algorithm
    queue<char> q;
    for (auto& p : indegree) {
        if (p.second == 0) q.push(p.first);
    }

    string result;
    while (!q.empty()) {
        char c = q.front();
        q.pop();
        result += c;

        for (char next : adj[c]) {
            if (--indegree[next] == 0) {
                q.push(next);
            }
        }
    }

    // Cycle check: not all nodes processed
    return result.size() == indegree.size() ? result : "";
}
```

## Edge Cases

1. **Single word**: Return characters in any order
2. **All identical words**: Return characters in any order
3. **Prefix violation**: ["abc", "ab"] -> ""
4. **Cycle**: ["a", "b", "a"] -> ""
5. **No constraints**: Multiple valid orderings, return any

## Alternative: DFS Topological Sort

```cpp
// State: 0 = unvisited (WHITE), 1 = visiting (GRAY), 2 = visited (BLACK)
bool dfs(char c, unordered_map<char, unordered_set<char>>& adj,
         unordered_map<char, int>& state, string& result) {
    if (state[c] == 1) return false;  // GRAY: back edge -> cycle
    if (state[c] == 2) return true;   // BLACK: already in result

    state[c] = 1;  // Enter: mark GRAY

    for (char next : adj[c]) {
        if (!dfs(next, adj, state, result)) return false;
    }

    state[c] = 2;         // Exit: mark BLACK (all descendants done)
    result = c + result;   // Prepend = reverse postorder
    return true;
}

string alienOrder(vector<string>& words) {
    // ... (same graph building as Kahn's version) ...

    unordered_map<char, int> state;  // 0 = WHITE for all initially
    string result;

    for (auto& p : adj) {
        if (state[p.first] == 0) {
            if (!dfs(p.first, adj, state, result)) return "";  // cycle
        }
    }
    return result;
}
```

DFS produces the same topological order via reverse postorder. The key difference from
Kahn's: cycle detection requires explicit 3-color state tracking. A node colored GRAY is
in the current recursion stack. Reaching it again means we found a path from it back to
itself — a cycle. Kahn's detects cycles for free (unprocessed nodes = cycle members).
