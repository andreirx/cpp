# Real-World Applications - Best Time to Buy and Sell Stock

## Real-World Applications

### Resource Usage Optimization
Find best window to schedule heavy renders (lowest to highest resource availability).

### Storage Tier Migration
Optimal time to move assets between storage tiers.

### License Usage
Find best period to reallocate floating licenses.

### Render Farm Scheduling
Identify optimal job submission windows.

---

## Gaming

### In-Game Economy
Optimal trading strategy for virtual markets.

### Resource Gathering
Best timing for harvest/sell cycles.

### Character Stats
Find best level-up window (lowest grind, highest reward).

### Speedrun Optimization
Identify lowest-risk routes with highest payoff.

---

## Browser Technology

### Performance Optimization
Find best time window to prefetch resources.

### Cache Strategy
Optimal cache population timing.

### Ad Bidding
Best moment to place/update bids.

### Resource Loading
Optimal time to download heavy assets.

---

## System Libraries

### Memory Management
Best time to perform garbage collection.

### Disk I/O Scheduling
Optimal time to perform defragmentation.

### Power Management
Best sleep/wake cycles for battery optimization.

### Network Utilization
Optimal time for bulk data transfers.

---

## Finance (Direct Application)

### Stock Trading
Classic maximum profit problem.

### Currency Exchange
Optimal forex trading timing.

### Commodity Trading
Best buy/sell points for physical goods.

### Options Pricing
Calculate maximum intrinsic value.

---

## Operations

### Inventory Management
Buy low, sell high for physical inventory.

### Energy Trading
Optimal electricity purchase/sale timing.

### Capacity Planning
Best time to scale up/down resources.

---

## Time Series Analysis

### Trend Detection
Maximum upswing identification.

### Anomaly Detection
Largest deviation patterns.

### Forecasting Validation
Measure prediction accuracy by max profit achievable.

---

## Why This Matters

This is the **minimum-so-far tracking** pattern:
- **Single pass O(n)**: Track minimum seen so far
- **Running maximum profit**: Update when current - minimum is larger
- **Space O(1)**: Only store minimum and max profit
- **Foundation for variants**: Multiple transactions, cooldown, fees
- **Kadane's algorithm relationship**: Maximum subarray connection

