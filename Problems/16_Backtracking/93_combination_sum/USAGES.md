# Real-World Applications - Combination Sum

## Financial Systems

### Making Change
Given coin denominations, find all ways to make a target amount. This is the classic "coin change" problem.

### Budget Allocation
Allocate budget to projects where each project can receive multiple funding units until target is reached.

### Investment Portfolios
Find all ways to invest a target amount using available asset units (can buy multiple shares of same stock).

---

## Resource Planning

### Server Provisioning
Select VM types (can use multiple of same type) to achieve target compute capacity.

### Storage Allocation
Combine storage tiers (can use multiples) to meet capacity requirements.

### Bandwidth Allocation
Allocate network capacity using available link types.

---

## Logistics and Operations

### Load Optimization
Fill shipping containers using available box sizes (unlimited quantities).

### Batch Processing
Combine worker pools (can use multiple of same type) to achieve target throughput.

### Time Slot Filling
Fill time duration with available activity durations (repeatable).

---

## Gaming

### Item Crafting
Find all recipes to achieve target stats using repeatable ingredients.

### Resource Gathering
Determine ways to collect target resources using available actions (repeatable).

### Score Achievement
Find all ways to reach a score using available point values.

---

## Scheduling

### Meeting Duration
Fill a time block with available meeting lengths (can repeat).

### Shift Coverage
Cover required hours with available shift types (can assign multiple).

---

## Mathematics and Combinatorics

### Integer Partitions (constrained)
Find ways to partition a number using a restricted set of parts.

### Polynomial Combinations
Generate polynomial terms that sum to a target degree.

---

## Why This Matters

Unbounded selection teaches:

1. **Recursive reuse**: `backtrack(i, ...)` vs `backtrack(i+1, ...)`
2. **State tracking**: Running sum/remaining amount
3. **Pruning**: Early termination when sum exceeds target
4. **DP connection**: Same logic as unbounded knapsack

This pattern appears in:
- Coin change problems
- Resource allocation
- Capacity planning
- Knapsack variants
