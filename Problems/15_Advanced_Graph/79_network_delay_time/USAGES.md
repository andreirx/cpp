# Real-World Applications - Network Delay Time

## Networking

### Network Latency Analysis
Calculate worst-case latency for broadcast messages across a network topology.

### CDN Propagation
Determine cache invalidation time across all edge servers.

### DNS Propagation
Estimate time for DNS record updates to reach all nameservers.

### Multicast Routing
Find time for multicast packets to reach all subscribers.

---

## Distributed Systems

### Database Replication
Calculate time for write propagation to all replicas.

### Consensus Protocols
Estimate message delivery time in Raft/Paxos clusters.

### Event Sourcing
Determine time for events to reach all subscribers.

### Configuration Updates
Calculate propagation time for config changes across services.

---

## Telecommunications

### Signal Propagation
Model RF signal delays in cellular networks.

### Emergency Broadcast
Calculate time for emergency alerts to reach all towers.

### VoIP Quality
Measure worst-case delay for voice packets.

---

## Transportation

### Traffic Signal Synchronization
Time for signal timing changes to propagate.

### Railway Signaling
Estimate command propagation across track segments.

### Flight Control
Model command latency to all aircraft in zone.

---

## Gaming

### State Synchronization
Calculate maximum desync time across all players.

### Server Mesh
Estimate player action propagation across server cluster.

### Lobby Updates
Time for lobby state to reach all connected players.

---

## IoT / Embedded

### Sensor Networks
Calculate data collection latency from all sensors.

### Smart Grid
Time for grid commands to reach all nodes.

### Building Automation
Estimate command propagation to all actuators.

---

## Why This Matters

This problem teaches a critical insight:
- **Dijkstra finds shortest paths to all nodes**
- **Max of those paths = system-wide latency**
- **Unreachable nodes = system failure**

Real systems must handle:
1. Variable link latencies
2. Redundant paths
3. Failure detection (unreachable nodes)
4. Worst-case guarantees (the max matters)
