# Network Delay Time (LeetCode 743)

## Problem Statement

You are given a network of `n` nodes, labeled from `1` to `n`. You are also given `times`, a list of travel times as directed edges `times[i] = (ui, vi, wi)`, where `ui` is the source node, `vi` is the target node, and `wi` is the time it takes for a signal to travel from source to target.

We will send a signal from a given node `k`. Return the **minimum time** it takes for all the `n` nodes to receive the signal. If it is impossible for all the `n` nodes to receive the signal, return `-1`.

## Examples

### Example 1:
```
Input:
times = [[2,1,1],[2,3,1],[3,4,1]], n = 4, k = 2

Output: 2

Explanation:
Signal starts at node 2.
- Node 2 receives at time 0
- Node 1 receives at time 1 (2 -> 1)
- Node 3 receives at time 1 (2 -> 3)
- Node 4 receives at time 2 (2 -> 3 -> 4)
Maximum time to reach all nodes = 2
```

### Example 2:
```
Input:
times = [[1,2,1]], n = 2, k = 1

Output: 1

Explanation:
- Node 1 receives at time 0
- Node 2 receives at time 1
```

### Example 3:
```
Input:
times = [[1,2,1]], n = 2, k = 2

Output: -1

Explanation:
Node 1 is not reachable from node 2.
```

## Constraints

- 1 <= k <= n <= 100
- 1 <= times.length <= 6000
- times[i].length == 3
- 1 <= ui, vi <= n
- ui != vi
- 0 <= wi <= 100
- All the pairs (ui, vi) are unique

## Key Observations

1. This is a single-source shortest path problem
2. We need the shortest path to ALL nodes, then take the maximum
3. If any node is unreachable, return -1
4. All edge weights are non-negative, so Dijkstra works

## Follow-up

1. What if some edges have negative weights?
2. How would you optimize for sparse vs dense graphs?
3. Can you return the actual path to the farthest node?
