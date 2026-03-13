# Real-World Applications - Unique Paths

## Real-World Applications

### Grid Layout Possibilities
Count possible arrangements in InDesign grid layouts.

### Pixel Path Analysis
In **Photoshop**, count paths through image regions.

### Timeline Arrangements
Count possible clip arrangements in grid view.

### Layer Ordering
Count valid layer stack combinations.

---

## Gaming

### Grid Navigation
Count possible paths in grid-based games.

### Procedural Generation
Enumerate dungeon layouts.

### Puzzle Design
Count solutions in grid puzzles.

### Board Game Analysis
Count possible game progressions.

---

## Browser Technology

### Layout Flow
Count text flow possibilities in CSS Grid.

### Navigation Paths
Count user journey possibilities.

### Test Coverage
Count possible interaction sequences.

### State Machine Paths
Count valid state transitions.

---

## System Libraries

### Routing Tables
Count possible packet paths.

### Memory Layout
Count allocation arrangement possibilities.

### Dependency Resolution
Count valid resolution orderings.

---

## Mathematics

### Combinatorics
Direct application: C(m+n-2, m-1) calculation.

### Pascal's Triangle
Each cell is sum of neighbors (same as Pascal's).

### Lattice Paths
Classic combinatorial problem.

---

## Robotics

### Path Planning
Count possible robot trajectories.

### Coverage Patterns
Enumerate cleaning robot paths.

---

## Biology

### Protein Folding
Count possible folding paths on lattice.

### Cell Migration
Model cell movement possibilities.

---

## Logistics

### Warehouse Navigation
Count robot paths to pickup locations.

### Delivery Routes
Count grid-constrained delivery paths.

---

## Why This Matters

This demonstrates **2D DP with simple recurrence**:
- **dp[i][j] = dp[i-1][j] + dp[i][j-1]**: Only come from left or above
- **Base case**: First row and column are all 1
- **Space optimization**: Only need previous row
- **O(1) math solution**: Combinatorics formula
- **Foundation for variants**: Unique Paths II (obstacles), III (visit all)

