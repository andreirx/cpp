# Real-World Applications - House Robber

## Real-World Applications

### Selection Constraints
Maximum selection value where adjacent items can't both be selected.

### Render Scheduling
Maximum jobs with mutual exclusion constraints.

### Export Batching
Maximum value with alternating batch strategy.

### License Optimization
Maximize features without conflicting licenses.

---

## Gaming

### Resource Collection
Maximum loot from non-adjacent locations.

### Turn-Based Strategy
Maximum actions with cooldown constraints.

### Quest Selection
Maximum XP from mutually exclusive quests.

### Skill Selection
Maximum build value with adjacent skill conflicts.

---

## Browser Technology

### Ad Placement
Maximum revenue with spacing constraints.

### Content Loading
Maximum priority loads without consecutive heavy requests.

### Feature Toggles
Maximum features without adjacent conflicts.

### Animation Scheduling
Maximum effects without consecutive frame-intensive animations.

---

## System Libraries

### Task Scheduling
Maximum priority tasks with exclusion zones.

### Memory Allocation
Maximum efficiency avoiding adjacent fragmentation.

### Disk I/O
Maximum throughput avoiding adjacent sector access.

### Process Scheduling
Maximum work with cooldown constraints.

---

## Finance

### Investment Timing
Maximum return with lock-up periods.

### Arbitrage
Maximum profit avoiding correlated positions.

### Resource Allocation
Maximum value with mutual exclusion constraints.

---

## Telecommunications

### Channel Allocation
Maximum channels avoiding adjacent interference.

### Spectrum Allocation
Classic frequency assignment problem.

---

## Healthcare

### Medication Scheduling
Maximum doses with minimum spacing requirements.

### Treatment Planning
Maximum interventions with recovery periods.

---

## Why This Matters

This is the **non-adjacent selection DP pattern**:
- **Two choices per element**: Take it (add to skip-1 total) or skip it
- **O(n) time, O(1) space**: Only need two previous values
- **Foundation for variants**: House Robber II (circular), III (tree)
- **Maximum independent set on path graph**: Graph theory perspective
- **Greedy doesn't work**: Must consider all options via DP

