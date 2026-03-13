# Real-World Applications - Meeting Rooms II

## Real-World Applications

### Render Farm Sizing
Minimum render nodes for parallel jobs.

### License Management
Minimum concurrent licenses needed.

### Export Queue
Minimum threads for export tasks.

### Preview Generation
Minimum workers for thumbnail generation.

---

## Gaming

### Server Capacity
Minimum game servers for player sessions.

### Instance Management
Minimum dungeon instances needed.

### Matchmaking
Minimum lobbies for concurrent matches.

### Resource Pools
Minimum resource instances.

---

## Browser Technology

### Connection Pool Sizing
Minimum HTTP connections needed.

### Worker Thread Pool
Minimum web workers for tasks.

### Tab Groups
Minimum memory partitions for tabs.

### Request Queuing
Minimum concurrent requests.

---

## System Libraries

### Process Pool Sizing
Minimum processes for workload.

### Thread Pool Optimization
Minimum threads for concurrent tasks.

### Connection Management
Minimum database connections.

### Resource Pool Sizing
Minimum pooled resources.

---

## Cloud Computing

### VM Sizing
Minimum VMs for workload.

### Container Orchestration
Minimum containers for services.

### Auto-Scaling
Set scaling thresholds.

### Load Balancer
Minimum backend instances.

---

## Facility Management

### Room Booking
Minimum conference rooms (direct application).

### Desk Hoteling
Minimum desks for workforce.

### Equipment Sharing
Minimum shared equipment.

---

## Transportation

### Vehicle Scheduling
Minimum vehicles for rides.

### Platform Assignment
Minimum train platforms.

### Gate Assignment
Minimum airport gates.

---

## Why This Matters

This is **maximum concurrent activity counting**:
- **Min-heap approach**: Track ending times, reuse "rooms"
- **Two-array approach**: Sort starts and ends separately
- **O(n log n) time**: Sorting or heap operations
- **Line sweep variant**: Count +1 at start, -1 at end
- **Real-world ubiquity**: Resource sizing is everywhere

