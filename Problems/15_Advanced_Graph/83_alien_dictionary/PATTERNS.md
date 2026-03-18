# Patterns to Recognize - Alien Dictionary

## Pattern Category
**Topological Sort from Partial Order**

## Recognition Triggers

1. **"Order of elements"** - Need to find a valid ordering
2. **"Sorted by rules"** - Given partial ordering information
3. **"Derive the order"** - Build total order from comparisons
4. **"Invalid if cycle"** - Cycle detection required

## Key Insight

Each pair of adjacent words gives us one edge in a directed graph:
- Compare word[i] and word[i+1] character by character
- First position where they differ tells us: char1 < char2
- This is an edge char1 -> char2 in our graph

Topological sort of this graph gives the alien alphabet order.

## The Template

```cpp
string alienOrder(vector<string>& words) {
    // Step 1: Build graph and count in-degrees
    unordered_map<char, unordered_set<char>> adj;
    unordered_map<char, int> indegree;

    // Initialize all characters that appear
    for (const string& w : words) {
        for (char c : w) {
            if (adj.find(c) == adj.end()) {
                adj[c] = unordered_set<char>();
                indegree[c] = 0;
            }
        }
    }

    // Step 2: Extract edges from adjacent word pairs
    for (int i = 0; i < words.size() - 1; ++i) {
        string& w1 = words[i];
        string& w2 = words[i + 1];

        // Invalid case: ["abc", "ab"]
        if (w1.size() > w2.size() && w1.substr(0, w2.size()) == w2) {
            return "";
        }

        // Find first differing character
        for (int j = 0; j < min(w1.size(), w2.size()); ++j) {
            if (w1[j] != w2[j]) {
                // Edge: w1[j] -> w2[j] (w1[j] comes before w2[j])
                if (adj[w1[j]].find(w2[j]) == adj[w1[j]].end()) {
                    adj[w1[j]].insert(w2[j]);
                    indegree[w2[j]]++;
                }
                break;  // Only first difference matters
            }
        }
    }

    // Step 3: Kahn's algorithm (BFS topological sort)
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

    // If not all characters included, there's a cycle
    return result.size() == indegree.size() ? result : "";
}
```

## Why Topological Sort?

- Partial ordering (some pairs) -> Total ordering (all elements)
- Directed graph where edge A->B means A comes before B
- Topological sort produces linear order respecting all edges
- Cycle = no valid ordering exists

## Time & Space Complexity

| Aspect | Complexity | Reason |
|--------|------------|--------|
| Time | O(C) | C = total characters in all words |
| Space | O(1) or O(26) | Fixed alphabet size |

Actually O(C) because we process each character once when building edges.

## Edge Cases to Handle

1. **Prefix invalidity**: ["abc", "ab"] is invalid
   - Longer word cannot come before its prefix
2. **Single word**: Return all characters in any order
3. **Cycle**: Return empty string
4. **Multiple valid orders**: Return any one

## Common Mistakes

1. **Missing prefix check**: ["abc", "ab"] must return ""
2. **Duplicate edges**: Don't add same edge twice
3. **Missing characters**: Include all characters that appear
4. **Not breaking after first diff**: Only first difference matters

## Interview Discussion Points

1. **Why Kahn's over DFS?**
   - Both work for topological sort
   - Kahn's naturally detects cycles (not all nodes processed)
   - DFS needs explicit cycle detection with colors

2. **What if multiple valid orderings?**
   - Return any one (problem allows this)
   - For all orderings: backtracking approach needed

3. **Time complexity analysis**
   - Building graph: O(total characters) = O(C)
   - Topological sort: O(V + E) where V = unique chars, E = edges
   - E <= pairs of adjacent words <= words.length
   - Total: O(C + V + E) = O(C) since V <= 26 and E < words.length

## Topological Sort Variants

### Kahn's Algorithm (BFS)
```cpp
// Add all nodes with indegree 0 to queue
// Process queue, decrementing indegrees
// Cycle if not all nodes processed
```

### DFS with Stack
```cpp
// DFS from each unvisited node
// Push to stack after all descendants visited
// Stack order (reversed) is topological order
// Cycle if back edge found (node in current path)
```

## C++11 Specific Notes

```cpp
// Use unordered_map and unordered_set for O(1) operations
std::unordered_map<char, std::unordered_set<char>> adj;
std::unordered_map<char, int> indegree;

// Check if key exists
if (adj.find(c) == adj.end()) { ... }

// Iterate over map
for (const auto& p : indegree) {
    char c = p.first;
    int deg = p.second;
}

// String operations
std::string result;
result += c;  // Append character
```

## Related Problems

- Course Schedule (basic topological sort)
- Course Schedule II (return topological order)
- Sequence Reconstruction (verify unique topological order)
- Longest Increasing Path in Matrix (topological sort on grid)
