# Real-World Applications - Permutations II

## Data Processing

### Deduplication in ETL Pipelines
When generating all orderings of records for processing, avoid processing the same logical ordering multiple times when records have identical keys.

### Batch Job Scheduling
Schedule jobs where multiple jobs have the same priority. Generate unique orderings without duplicating equivalent schedules.

---

## Resource Allocation

### Identical Resource Assignment
Assign n workers to n tasks where some workers have identical skills. Avoid generating equivalent assignments.

### Load Balancing
Distribute requests across identical server instances. Find unique distribution patterns.

---

## Combinatorial Optimization

### Vehicle Routing
Route planning where multiple stops have identical characteristics. Avoid redundant route calculations.

### Warehouse Layout
Arrange identical items on shelves. Unique arrangements reduce search space for optimization.

---

## Testing

### Test Input Generation
Generate unique test cases from a pool that includes duplicates. Avoid running identical tests.

### Mutation Testing
When mutating code, identical mutations should not create duplicate test scenarios.

---

## Gaming

### Card Game Hands
Calculate unique hands when deck contains identical cards (multiple copies of same card in some games).

### Tile-based Puzzles
Games with duplicate tiles (like Mahjong) need unique arrangement enumeration.

---

## Cryptography

### Key Space Analysis
When analyzing encryption keys with repeated elements, calculate actual unique key count, not overcounted factorial.

---

## Why This Pattern Matters

The duplicate-handling technique teaches:

1. **Preprocessing**: Sorting to group duplicates is a common pattern
2. **Pruning**: Skip branches that lead to duplicate solutions
3. **Invariant Maintenance**: "Use duplicates in order" as a constraint
4. **Efficiency**: Reduces n! to n!/(k1!*k2!*...) for elements with duplicates

This pattern appears in:
- Subsets II
- Combination Sum II
- Palindrome Partitioning
- Any backtracking with duplicate elements
