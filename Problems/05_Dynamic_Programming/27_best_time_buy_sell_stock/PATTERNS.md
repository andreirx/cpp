# Patterns to Recognize - Best Time to Buy and Sell Stock

## Pattern Category
**Single Pass with Running Minimum**

## Recognition Triggers

1. **"Buy and sell"** - Profit = sell price - buy price
2. **"Maximum profit"** - Track best outcome
3. **"One transaction"** - Single buy-sell pair

## Key Insight

For each day, the best profit is: `current_price - minimum_price_so_far`

Track minimum as we go, update max profit.

## The Template

```cpp
int maxProfit(vector<int>& prices) {
    int minPrice = INT_MAX;
    int maxProfit = 0;

    for (int price : prices) {
        minPrice = min(minPrice, price);
        maxProfit = max(maxProfit, price - minPrice);
    }

    return maxProfit;
}
```

## Why This Works

```
prices = [7, 1, 5, 3, 6, 4]

Day 0: price=7, minPrice=7, profit=0
Day 1: price=1, minPrice=1, profit=0
Day 2: price=5, minPrice=1, profit=4  ← best so far
Day 3: price=3, minPrice=1, profit=2
Day 4: price=6, minPrice=1, profit=5  ← new best!
Day 5: price=4, minPrice=1, profit=3
```

## Time & Space Complexity

- Time: O(n) - single pass
- Space: O(1) - two variables

## Variations

| Problem | Approach |
|---------|----------|
| One transaction | Track min, calculate profit |
| Unlimited transactions | Sum all positive differences |
| At most 2 transactions | DP with states |
| With cooldown | DP with hold/sold/rest states |
| With fee | DP, subtract fee when selling |

## Common Mistakes

1. **Selling before buying**: Min must come before current price
2. **Negative profit**: Return 0 if no profit possible
3. **Off-by-one**: Can't buy and sell same day (usually)

## Interview Discussion Points

1. **Why not two pointers?** - Don't need to find pair, just track minimum
2. **Can we use DP?** - Yes, but overkill for single transaction
3. **What if prices are descending?** - Return 0, no profitable trade

## C++11 Specific Notes

```cpp
#include <vector>
#include <algorithm>  // std::min, std::max
#include <climits>    // INT_MAX

// Initialize with INT_MAX
int minPrice = INT_MAX;

// Range-based for loop (C++11)
for (int price : prices) {
    minPrice = std::min(minPrice, price);
    maxProfit = std::max(maxProfit, price - minPrice);
}

// Alternative: Use auto with iterators
for (auto it = prices.begin(); it != prices.end(); ++it) {
    // ...
}
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **Min/Max** | `std::min`, `std::max` | Optimized, branchless on modern CPUs |
| **Initial** | `INT_MAX` | Safe initial minimum |
| **Container** | `std::vector<int>` | O(1) random access |

**Common interview question.

## Related Problems

- Best Time to Buy and Sell Stock II (unlimited)
- Best Time to Buy and Sell Stock III (at most 2)
- Best Time to Buy and Sell Stock IV (at most k)
- Best Time to Buy and Sell Stock with Cooldown
