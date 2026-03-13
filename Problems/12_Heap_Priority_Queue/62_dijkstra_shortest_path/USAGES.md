# Real-World Applications - Dijkstra's Shortest Path

## Real-World Applications

### Asset Dependency Resolution
Find shortest build path for assets with weighted dependencies.

### Render Pipeline Optimization
Find fastest render path through effect chains.

### Font Substitution
Find best fallback path with quality weights.

### Network Transfer
Find optimal CDN path for asset delivery.

---

## Gaming

### Pathfinding
Core algorithm for NPC and unit movement.

### Travel Cost
Find cheapest path in travel systems.

### Quest Routes
Optimize quest completion order by distance.

### Network Latency
Find lowest-latency server path.

---

## Browser Technology

### Resource Loading
Find optimal loading order by priority.

### Network Routing
Find best CDN path for content.

### Service Worker
Optimize offline content fetching.

### WebRTC
Find optimal peer connection path.

---

## System Libraries

### Network Routing
OSPF, IS-IS routing protocols use Dijkstra.

### GPS Navigation
Core of turn-by-turn navigation.

### File System
Find optimal data path in SAN.

### Memory Access
Optimize memory access patterns.

---

## Networking

### Internet Routing
BGP path selection.

### SDN Controllers
Software-defined network routing.

### Traffic Engineering
MPLS path computation.

### Quality of Service
Find best path for bandwidth/latency constraints.

---

## Transportation

### GPS Navigation
Core of all navigation systems.

### Flight Planning
Find optimal flight routes.

### Railway Scheduling
Find shortest train paths.

### Logistics
Optimize delivery routes.

---

## Telecommunications

### Call Routing
Least-cost call routing.

### Network Planning
Capacity-aware path selection.

### Fiber Optic
Find optimal light paths.

---

## Why This Matters

This is the **canonical weighted shortest path algorithm**:
- **Greedy + priority queue**: Always process minimum distance first
- **Relaxation**: Update distances when shorter path found
- **O((V + E) log V)**: With binary heap
- **Non-negative weights required**: Use Bellman-Ford for negative
- **Foundation for**: A*, network routing, graph algorithms

