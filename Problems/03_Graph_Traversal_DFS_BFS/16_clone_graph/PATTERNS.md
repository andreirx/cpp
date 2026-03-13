# Patterns to Recognize - Clone Graph

## Pattern Category
**Graph Traversal + HashMap for Cloning**

## Recognition Triggers

1. **"Clone" or "deep copy"** - Need to create new nodes
2. **"Graph"** - Traversal with cycle handling
3. **"Connected"** - DFS or BFS

## Key Insight

Use HashMap to map original nodes to cloned nodes.
This serves two purposes:
1. Track visited nodes (avoid infinite loops)
2. Reuse already-cloned nodes for neighbors

## DFS Approach

```cpp
unordered_map<Node*, Node*> visited;

Node* cloneGraph(Node* node) {
    if (!node) return nullptr;

    if (visited.count(node)) {
        return visited[node];  // Already cloned
    }

    // Clone this node
    Node* clone = new Node(node->val);
    visited[node] = clone;

    // Clone neighbors
    for (Node* neighbor : node->neighbors) {
        clone->neighbors.push_back(cloneGraph(neighbor));
    }

    return clone;
}
```

## BFS Approach

```cpp
Node* cloneGraph(Node* node) {
    if (!node) return nullptr;

    unordered_map<Node*, Node*> visited;
    queue<Node*> q;

    visited[node] = new Node(node->val);
    q.push(node);

    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();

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

## Time & Space Complexity

- Time: O(V + E) - visit each node and edge once
- Space: O(V) for HashMap + recursion stack/queue

## Why HashMap, Not Just Set?

Set only tracks visited status.
HashMap maps old → new, so we can:
1. Check if visited
2. Get the clone to add as neighbor

## Common Mistakes

1. **Creating duplicate clones**: Check map BEFORE creating new node
2. **Forgetting to clone neighbors**: Must recursively clone
3. **Shallow vs deep copy**: Must create NEW Node objects

## Edge Cases

- Null graph
- Single node with self-loop
- Disconnected components (if starting from one node, only clones connected component)

## Related Problems

- Copy List with Random Pointer
- Clone Binary Tree with Random Pointer
- Number of Islands
