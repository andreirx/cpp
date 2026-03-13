# Real-World Applications - Climbing Stairs

## Real-World Applications

### Undo Step Combinations
Calculate possible paths through undo history with different step sizes.

### Export Quality Levels
Count ways to reach target file size with different compression steps.

### Keyframe Interpolation
Number of paths between keyframes with different easing steps.

### Batch Processing
Count ways to process N files in batches of 1 or 2.

---

## Gaming

### Movement Combinations
Count ways to reach a tile with different move distances.

### Skill Progression
Number of paths through skill tree with different point investments.

### Level Completion
Count ways to beat a level with different action sequences.

### Combo Systems
Calculate possible input sequences for combo attacks.

---

## Browser Technology

### Animation Steps
Count frame interpolation paths.

### Navigation History
Possible browsing paths with back/forward steps.

### Form Wizard
Count ways to complete multi-step form.

### Scroll Positions
Possible scroll paths to reach element.

---

## System Libraries

### Memory Allocation
Count ways to allocate blocks of sizes 1 or 2.

### Task Scheduling
Number of valid task orderings with dependencies.

### Network Packets
Count ways to send N bytes with different packet sizes.

### File Chunking
Possible ways to split file into chunks.

---

## Mathematics

### Fibonacci Sequence
Climbing stairs IS Fibonacci (direct relationship).

### Combinatorics
Foundation for counting problems.

### Tiling Problems
Count ways to tile a 2×n board with dominoes.

---

## Biology

### DNA Sequences
Count possible sequences with constraints.

### Protein Folding
Number of valid folding configurations.

---

## Linguistics

### Syllable Patterns
Count valid word structures with syllable constraints.

### Poetry Meter
Number of valid metrical patterns.

---

## Why This Matters

This is the **simplest DP recurrence**:
- **Overlapping subproblems**: F(n) = F(n-1) + F(n-2)
- **Optimal substructure**: Solution builds from smaller solutions
- **O(1) space optimization**: Only need last two values
- **Foundation for complex DP**: Same pattern scales to harder problems
- **Fibonacci connection**: Exact same recurrence relation

