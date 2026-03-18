# Real-World Applications - Swim in Rising Water

## Flood Modeling

### Flood Evacuation Routes
Find safest evacuation path as water level rises.

### Infrastructure Planning
Determine which roads remain passable at various flood levels.

### Dam Breach Analysis
Model connectivity changes as water spreads through terrain.

### Storm Surge Planning
Calculate when coastal areas become isolated.

---

## Network Reliability

### Threshold-Based Connectivity
Find minimum "strength" level for network to be connected.

### Cascading Failures
Model which paths remain as components fail.

### Capacity Planning
Minimum capacity upgrade for end-to-end connectivity.

---

## Gaming

### Tide/Water Level Mechanics
Pathfinding as water level changes over time.

### Survival Games
Calculate minimum time to escape rising hazard.

### Puzzle Games
"Wait for water to rise" mechanics.

---

## Terrain Analysis

### Off-Road Vehicle Routing
Find path minimizing required vehicle clearance.

### Hiking Trail Planning
Avoid paths that flood at certain water levels.

### Construction Access
Plan access routes during wet season.

---

## Supply Chain

### Warehouse Capacity
Minimum capacity for all nodes to handle flow.

### Transportation Networks
Minimum vehicle size to traverse all route segments.

---

## Why This Matters

This problem introduces **threshold connectivity**:

Standard connectivity: Can we reach B from A?
This problem: What is the minimum threshold t such that path exists using only nodes with value <= t?

Key properties:
1. **Monotonicity**: If reachable at threshold t, also reachable at t+1
2. **Binary searchable**: Monotonicity enables binary search on answer
3. **Minimax path**: Equivalent to minimizing maximum node value on path

Real applications often involve threshold-based decisions:
- What capacity infrastructure do we need?
- At what water level does isolation occur?
- What minimum signal strength provides connectivity?

## The Threshold Connectivity Property

```
Define: connected(t) = true if path exists using cells with value <= t

Property: If connected(t) = true, then connected(t') = true for all t' > t

This monotonicity enables binary search on t to find minimum threshold.
```

## Three Equivalent Views

1. **Water rising**: At time t, swim where elevation <= t
2. **Binary search**: Find minimum t where path exists
3. **Minimax path**: Find path minimizing maximum cell value

All lead to the same answer. Choose the view that helps intuition.
