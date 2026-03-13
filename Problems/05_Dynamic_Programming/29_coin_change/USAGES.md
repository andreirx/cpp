# Real-World Applications - Coin Change

## Real-World Applications

### Export File Size Targeting
Find minimum combination of compression settings to hit target file size.

### Batch Job Scheduling
Minimum number of standard job sizes to process N items.

### License Allocation
Minimum license packs to cover N seats.

### Storage Tier Optimization
Minimum storage blocks to meet capacity requirement.

---

## Gaming

### Resource Spending
Minimum purchases to acquire target amount of in-game currency.

### Crafting Systems
Minimum crafting operations to produce required items.

### Damage Calculation
Minimum hits with different weapons to defeat enemy.

### XP Distribution
Minimum quests to reach target experience level.

---

## Browser Technology

### Chunk Loading
Minimum script bundles to load for a feature.

### Image Sizing
Minimum responsive image set to cover breakpoints.

### Resource Budgeting
Minimum requests to fetch required data.

### Pagination
Minimum page fetches to load N items.

---

## System Libraries

### Memory Allocation
Minimum power-of-2 blocks to satisfy request (buddy allocator).

### Packet Assembly
Minimum packets to send N bytes with MTU constraints.

### Disk Block Allocation
Minimum blocks to store file.

### Thread Pool Sizing
Minimum worker configurations for workload.

---

## Finance

### Cash Register
Classic: minimum coins/bills for change.

### Investment Portfolios
Minimum positions to achieve target allocation.

### Payment Processing
Minimum transactions to transfer amount.

---

## Operations Research

### Vehicle Routing
Minimum vehicles to cover all deliveries.

### Bin Packing
Minimum containers for items (related problem).

### Staff Scheduling
Minimum shifts to cover all hours.

---

## Telecommunications

### Bandwidth Allocation
Minimum channels to meet capacity.

### Network Routing
Minimum hops with different link capacities.

---

## Why This Matters

This is the **unbounded knapsack pattern**:
- **DP with coin reuse**: Each coin can be used unlimited times
- **Build up to target**: dp[i] = min coins to make amount i
- **O(amount × coins) time**: Two nested loops
- **O(amount) space**: 1D DP array sufficient
- **Foundation for variants**: Ways to make change, bounded coins

