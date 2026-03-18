# Real-World Applications - Combination Sum II

## Financial Applications

### Budget Allocation
Select from available budget items (each usable once) to exactly match a budget target.

### Investment Portfolio
Choose from available stocks (limited quantity each) to match an investment target.

### Expense Reimbursement
Match receipts to a total expense claim, each receipt used once.

### Coin Change (Limited Coins)
Given specific coins (not unlimited), find ways to make exact change.

---

## Resource Planning

### Task Assignment
Assign tasks with specific durations to fill a time slot exactly.

### Container Loading
Select packages to fill container to exact capacity.

### Memory Allocation
Allocate from available memory blocks to satisfy exact request.

### Bandwidth Allocation
Assign available bandwidth chunks to meet exact requirement.

---

## Scheduling

### Meeting Room Booking
Combine available time slots to cover required meeting duration.

### Shift Coverage
Select from available worker shifts to cover required hours.

### Equipment Rental
Combine rental periods to match project duration.

---

## E-Commerce

### Gift Card Combinations
Find ways to combine available gift cards to match purchase total.

### Coupon Stacking
Select from available one-time coupons to maximize discount.

### Order Fulfillment
Select from available inventory items to fulfill order.

---

## Gaming

### Item Crafting
Combine available (limited) materials to craft item with exact cost.

### Loadout Selection
Select equipment pieces to hit exact stat threshold.

### Resource Spending
Spend limited resources to reach exact upgrade requirement.

---

## Scientific Applications

### Chemical Mixtures
Combine available reagents (limited amounts) to achieve target concentration.

### Mass Spectrometry
Match fragment masses to identify compound.

### Dosage Calculation
Combine available pill sizes to achieve exact dosage.

---

## Why This Matters

This pattern appears whenever:
- **Bounded selection**: Each option used at most once
- **Exact target**: Must match exactly (not approximately)
- **Multiple solutions**: Need all valid combinations
- **Duplicate options**: Same value may appear multiple times in input

The duplicate handling logic (`i > start && same`) is a fundamental technique that applies to many subset/permutation problems.
