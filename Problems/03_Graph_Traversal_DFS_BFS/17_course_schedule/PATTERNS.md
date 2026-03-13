# Patterns to Recognize - Course Schedule

## Pattern Category
**Topological Sort / Cycle Detection** in directed graph

## Recognition Triggers

1. **"Prerequisites" / "Dependencies"** - Directed graph
2. **"Order of tasks"** - Topological sort
3. **"Can finish all"** - Cycle detection (cycles = impossible)

## Two Main Approaches

### Approach 1: Kahn's Algorithm (BFS)

```
1. Calculate in-degree for each node
2. Add all nodes with in-degree 0 to queue
3. While queue not empty:
   - Remove node, add to result
   - Decrease in-degree of neighbors
   - If neighbor's in-degree becomes 0, add to queue
4. If result size == numCourses, no cycle
```

### Approach 2: DFS with Coloring

```
Three states: WHITE (unvisited), GRAY (in progress), BLACK (done)

For each WHITE node:
    If DFS finds a GRAY node → cycle!
    Mark BLACK when done

WHITE → GRAY → BLACK
```

## Why Kahn's Works for Cycle Detection

- In a DAG, at least one node has in-degree 0
- If there's a cycle, nodes in the cycle never reach in-degree 0
- So we can't process all nodes if there's a cycle

## Time & Space

| Method | Time | Space |
|--------|------|-------|
| Kahn's BFS | O(V + E) | O(V + E) |
| DFS Coloring | O(V + E) | O(V + E) |

## Building the Adjacency List

```cpp
// Edge [a, b] means: b → a (must take b before a)
// So b is prerequisite of a

vector<vector<int>> graph(numCourses);
vector<int> inDegree(numCourses, 0);

for (auto& prereq : prerequisites) {
    int course = prereq[0];      // a
    int prereqCourse = prereq[1]; // b
    graph[prereqCourse].push_back(course);  // b → a
    inDegree[course]++;
}
```

## Common Mistakes

1. **Edge direction**: [a, b] means b→a, not a→b
2. **Forgetting isolated nodes**: Nodes with no edges still count
3. **Using wrong termination**: Compare count with numCourses, not prerequisites.size()

## Related Problems

- Course Schedule II (return the order)
- Alien Dictionary
- Minimum Height Trees
- Parallel Courses

## Interview Context

Common interview question."
- Be ready to explain Kahn's algorithm step by step
- Know the DFS coloring approach as alternative
- Discuss trade-offs between BFS and DFS approaches
