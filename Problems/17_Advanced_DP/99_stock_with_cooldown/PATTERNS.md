# Patterns to Recognize - Stock with Cooldown

## Pattern Category
**State Machine DP / Finite State Automata DP**

## Recognition Triggers

1. **"After selling, cannot buy next day"** - State transition constraint
2. **"Hold/Sell/Cooldown states"** - Multiple mutually exclusive states
3. **"Maximum profit with constraints"** - Optimization with state tracking

## Key Insight

Model as a state machine:
```
States: HOLD (have stock), SOLD (just sold), COOLDOWN (can buy)

Transitions:
  HOLD -> HOLD (do nothing)
  HOLD -> SOLD (sell stock)
  SOLD -> COOLDOWN (mandatory cooldown)
  COOLDOWN -> COOLDOWN (do nothing)
  COOLDOWN -> HOLD (buy stock)
```

## The Template

```cpp
int maxProfit(vector<int>& prices) {
    int n = prices.size();
    if (n <= 1) return 0;

    // State variables: max profit at each state
    int hold = -prices[0];  // Bought on day 0
    int sold = 0;           // Cannot sell on day 0 (didn't hold)
    int cooldown = 0;       // Starting state

    for (int i = 1; i < n; i++) {
        int prevHold = hold;

        // hold: keep holding OR buy from cooldown
        hold = max(hold, cooldown - prices[i]);

        // cooldown: stay in cooldown OR transition from sold
        cooldown = max(cooldown, sold);

        // sold: must sell from hold state
        sold = prevHold + prices[i];
    }

    // End state: either just sold or in cooldown
    return max(sold, cooldown);
}
```

## State Machine Diagram

```
          buy (-price)
    +--------<--------+
    |                 |
    v                 |
  [HOLD] --------> [SOLD]
    |     sell       |
    |    (+price)    |
    |                v
    |            [COOLDOWN]
    |                |
    +------<---------+
          wait
```

## State Transition Table

| Current State | Action | Next State | Profit Change |
|--------------|--------|------------|---------------|
| COOLDOWN | buy | HOLD | -price |
| COOLDOWN | wait | COOLDOWN | 0 |
| HOLD | sell | SOLD | +price |
| HOLD | wait | HOLD | 0 |
| SOLD | forced | COOLDOWN | 0 |

## Time & Space Complexity

- Time: O(n) - single pass
- Space: O(1) - only 3 state variables

## Common Mistakes

1. **Forgetting sold->cooldown is mandatory**: Cannot buy immediately after selling
2. **Wrong order of updates**: Must save prevHold before updating hold
3. **Initial state wrong**: hold = -prices[0] (as if bought on day 0)

## Why State Machine Works

Stock problems with constraints map to FSM:
- States = configurations (holding, not holding, cooldown)
- Transitions = actions (buy, sell, wait)
- Edge weights = profit changes

DP finds optimal path through state space.

## Variations by Constraint

| Variant | States | Key Difference |
|---------|--------|----------------|
| Cooldown 1 day | hold, sold, cooldown | sold -> cooldown mandatory |
| K transactions | hold[k], nothold[k] | Count transactions used |
| Transaction fee | hold, nothold | Subtract fee on sell |
| Cooldown N days | hold, cooldown[0..N-1] | N cooldown states |

## C++11 Specific Notes

```cpp
// Space-optimized: only 3 variables
int hold = -prices[0];
int sold = 0;
int cooldown = 0;

// If you need to track choices, use arrays
vector<int> dp_hold(n), dp_sold(n), dp_cool(n);

// For debugging, track state history
vector<tuple<int, int, int>> history;  // C++11 tuple
```

## STL Tools Table

| Component | C++ Tool | Why? |
|-----------|----------|------|
| **State vars** | `int` variables | O(1) space for 3 states |
| **Transition** | `std::max` | Optimal choice at each state |
| **Save prev** | temp variable | Avoid dependency issues |

## Related Problems

- Best Time to Buy and Sell Stock with Transaction Fee (LC 714)
- Best Time to Buy and Sell Stock III (LC 123) - 2 transactions
- Best Time to Buy and Sell Stock IV (LC 188) - K transactions
