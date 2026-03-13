# Clone Graph - Solution

## The Core Insight

Graph cloning requires creating new nodes while maintaining the same connectivity structure. The challenge: when cloning a node's neighbors, those neighbors might not exist yet (circular references).

## Solution: HashMap for Node Mapping

### Why HashMap?

1. **Avoid infinite loops**: When we see a node we've already cloned, return the clone instead of creating another
2. **Maintain structure**: Map original → clone to correctly wire up neighbors

### Approach 1: DFS (Recursive)

```
clone(node):
  If node is null: return null
  If node in visited: return visited[node]  // Already cloned

  Create new_node with node.val
  visited[node] = new_node  // Map before recursing (handles cycles)

  For each neighbor in node.neighbors:
    new_node.neighbors.push_back(clone(neighbor))

  Return new_node
```

### Walkthrough Example

```
Original graph:
  1 -- 2
  |    |
  4 -- 3

clone(1):
  Create node1', visited[1] = node1'
  For neighbor 2: clone(2)
    Create node2', visited[2] = node2'
    For neighbor 1: visited[1] exists → return node1'
    For neighbor 3: clone(3)
      Create node3', visited[3] = node3'
      For neighbor 2: visited[2] exists → return node2'
      For neighbor 4: clone(4)
        Create node4', visited[4] = node4'
        For neighbor 1: visited[1] exists → return node1'
        For neighbor 3: visited[3] exists → return node3'
        Return node4'
      Return node3'
    Return node2'
  For neighbor 4: visited[4] exists → return node4'
  Return node1'
```

### Approach 2: BFS (Iterative)

```cpp
Node* cloneGraph(Node* node) {
    if (!node) return nullptr;

    unordered_map<Node*, Node*> visited;
    queue<Node*> q;

    q.push(node);
    visited[node] = new Node(node->val);

    while (!q.empty()) {
        Node* curr = q.front(); q.pop();

        for (Node* neighbor : curr->neighbors) {
            if (!visited.count(neighbor)) {
                visited[neighbor] = new Node(neighbor->val);
                q.push(neighbor);
            }
            visited[curr]->neighbors.push_back(visited[neighbor]);
        }
    }

    return visited[node];
}
```

## Why Mark Before Recursing?

Critical for handling cycles:

```cpp
// CORRECT
visited[node] = new_node;  // Mark first
for (neighbor : neighbors) {
    clone(neighbor);  // If neighbor points back, we have the mapping
}

// WRONG - infinite loop on cycles
for (neighbor : neighbors) {
    clone(neighbor);  // Recurses back to node, no mapping exists
}
visited[node] = new_node;  // Too late
```

## Complexity Analysis

**Time: O(V + E)**
- Visit each node once: O(V)
- Process each edge (neighbor connection) once: O(E)

**Space: O(V)**
- HashMap stores V nodes
- Recursion stack or BFS queue: up to O(V)

## Edge Cases

1. **Null input**: Return null
2. **Single node, no edges**: Clone the one node with empty neighbors
3. **Self-loop**: Node is its own neighbor - HashMap handles this correctly
4. **Disconnected components**: If entry point is given, only clone reachable nodes

## C++ Implementation Notes

```cpp
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node(int v) : val(v) {}
};

unordered_map<Node*, Node*> visited;

Node* cloneGraph(Node* node) {
    if (!node) return nullptr;
    if (visited.count(node)) return visited[node];

    Node* clone = new Node(node->val);
    visited[node] = clone;

    for (Node* neighbor : node->neighbors) {
        clone->neighbors.push_back(cloneGraph(neighbor));
    }

    return clone;
}
```

## Why This Pattern is Important

Clone with reference preservation appears in:
- Deep copy of data structures with pointers
- Serialization/deserialization
- Copying object graphs in OOP
- Database record duplication with foreign keys

The HashMap-based approach is universal for any graph-like structure.
