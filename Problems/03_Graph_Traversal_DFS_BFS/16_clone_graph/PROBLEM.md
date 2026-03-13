# Clone Graph

**Difficulty:** Medium
**Frequency:** High
**Category:** Graph, DFS, BFS, HashMap

## Problem Statement

Given a reference of a node in a **connected** undirected graph, return a **deep copy** (clone) of the graph.

Each node contains a value and a list of neighbors.

## Key Insight

Use HashMap to map original nodes to cloned nodes. DFS/BFS to traverse and clone.

```cpp
Node* cloneGraph(Node* node) {
    if (!node) return nullptr;
    unordered_map<Node*, Node*> visited;
    return dfs(node, visited);
}

Node* dfs(Node* node, unordered_map<Node*, Node*>& visited) {
    if (visited.count(node)) return visited[node];
    Node* clone = new Node(node->val);
    visited[node] = clone;
    for (Node* neighbor : node->neighbors) {
        clone->neighbors.push_back(dfs(neighbor, visited));
    }
    return clone;
}
```
