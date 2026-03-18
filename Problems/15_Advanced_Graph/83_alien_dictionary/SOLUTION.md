# Alien Dictionary - Solution

## The Core Insight

Build a directed graph where edge A->B means letter A comes before B. Extract edges by comparing adjacent words. Topological sort gives the alien alphabet order. Cycle means invalid input.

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
// State: 0 = unvisited, 1 = visiting, 2 = visited
bool dfs(char c, unordered_map<char, unordered_set<char>>& adj,
         unordered_map<char, int>& state, string& result) {
    if (state[c] == 1) return false;  // Cycle (back edge)
    if (state[c] == 2) return true;   // Already processed

    state[c] = 1;  // Mark visiting

    for (char next : adj[c]) {
        if (!dfs(next, adj, state, result)) return false;
    }

    state[c] = 2;  // Mark visited
    result = c + result;  // Prepend (reverse postorder)
    return true;
}
```

DFS gives the same result but requires explicit cycle detection with visit states.
