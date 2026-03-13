# Real-World Applications - Two Sum II (Sorted)

## Real-World Applications

### Timeline Clip Selection
In **Premiere Pro**, given a sorted timeline of clip start times, find two clips that together span a target duration for a seamless transition.

### Font Size Pairing
In **InDesign**, from a sorted list of font sizes, find two sizes whose visual ratio creates a specific typographic hierarchy (e.g., headline + body that sum to a target readability score).

### Keyframe Interpolation
In **After Effects**, find two keyframe timestamps that bracket a target time for smooth animation interpolation.

---

## Gaming

### Difficulty Balancing
From a sorted list of enemy strengths, pick two enemies whose combined difficulty matches the player's current level.

### Spawn Timing
Find two spawn intervals that together create a target gameplay pacing.

### Loot Tables
From sorted item values, find two drops that provide fair reward without overpowering.

---

## Browser Technology

### Viewport Breakpoints
From sorted breakpoint widths, find two that bracket the current viewport for responsive design decisions.

### Scroll Position Snapping
Find two scroll positions that frame content sections for smooth snapping behavior.

### Z-Index Layer Management
From sorted z-index values, find insertion points for new elements.

---

## System Libraries

### Binary Search Trees
Two-pointer techniques on sorted data underpin BST range queries.

### Database Range Queries
Index scans use similar converging pointer logic for range-bound queries.

### Merge Operations
Foundation for merge sort and sorted stream merging.

---

## Signal Processing

### Frequency Band Selection
From sorted frequency bins, select two bands that together cover a target frequency range.

### Audio Crossfade Points
Find two timestamps in sorted audio samples for optimal crossfade positioning.

---

## Why This Matters

Two-pointer on sorted data achieves **O(n) time with O(1) space** - often better than hash-based approaches when:
- Data is already sorted (free!)
- Memory is constrained
- You need indices, not just values
- Building toward multi-sum problems (3Sum uses this internally)
