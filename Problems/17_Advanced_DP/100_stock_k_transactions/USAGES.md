# Real-World Applications - Stock K Transactions

## Real-World Applications

### Trading Systems
Actual algorithmic trading with transaction limits per day/week.

### Position Limit Compliance
Regulatory limits on number of trades per time period.

### Commission Optimization
Minimizing trades when each trade has fixed cost.

### Portfolio Rebalancing
Limited rebalancing events per quarter.

---

## Gaming

### Limited Ability Uses
Ultimate abilities with limited uses per match.

### Item Trading
Limited trades allowed in auction house per day.

### Resource Exchanges
Maximum exchanges allowed between resources.

### Turn-Based Decisions
Limited major actions per game.

---

## Browser Technology

### Request Budgeting
Maximum API calls per page load.

### Connection Limits
Limited HTTP/2 streams per domain.

### State Transitions
Maximum route changes tracked in history.

### Resource Fetching
Limited parallel downloads.

---

## System Libraries

### Transaction Processing
Database transaction limits per connection.

### Memory Allocation
Limited large allocations per phase.

### I/O Operations
Limited syscalls per batch.

### Context Switches
Minimize thread switches (expensive).

---

## Operations Research

### Vehicle Routing
Limited stops per route.

### Machine Setup
Limited job type changes (setup time).

### Staff Assignments
Limited task switches per shift.

### Inventory Transfers
Limited inter-warehouse transfers.

---

## Finance

### Trading Limits
Day trading rules (pattern day trader: min 4 trades).

### Tax Optimization
Limited sales for tax-loss harvesting.

### Fund Rebalancing
Quarterly rebalancing with trade limits.

---

## Why This Matters

This is the **bounded state machine DP pattern**:
- **K-limited transactions**: Track transaction count in state
- **3D to 2D optimization**: Only need previous day
- **Special case optimization**: k >= n/2 reduces to greedy
- **O(nk) time**: Linear in both dimensions
- **Foundation for**: All resource-bounded optimization
