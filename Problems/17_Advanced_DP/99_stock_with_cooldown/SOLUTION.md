# Stock with Cooldown - Solution

## The Core Insight

Model the problem as a state machine. On each day, you're in one of three states:
- **HOLD**: You own a stock
- **SOLD**: You just sold (must cooldown tomorrow)
- **COOLDOWN**: You can buy

## What is State Machine DP?

State machine DP models a problem as a **finite state automaton** where:

1. **States** represent mutually exclusive configurations the system can be in
2. **Transitions** represent valid actions that move between states
3. **Recurrence relations** are derived directly from the transition edges

The key insight: instead of tracking a single dp[i] value per position, you track one value
per state per position. Each state evolves according to its incoming transitions.

**Why it works:** Many optimization problems have constraints that partition the space of
"what we're doing right now" into a small set of modes. At any point in time, we're in
exactly one mode. The optimal value at each mode depends only on the optimal values at
modes we could have transitioned from.

**When to use it:**
- The problem has explicit constraints on sequences of actions (cooldown, transaction limits)
- You can identify a small, fixed set of mutually exclusive configurations
- Transitions between configurations follow deterministic rules

**The formal structure:**

```
For each time step i:
  For each state s:
    dp[s][i] = optimize over all transitions into s:
               transition_value(prev_state, s, i)
```

This is equivalent to finding the optimal path through a weighted directed graph where
nodes are (state, time) pairs. The graph is a DAG (time only moves forward), so DP works.

**Stock problems are the canonical example.** The states are always some variation of
"holding stock" and "not holding stock," with additional states for constraints like
cooldown periods or transaction counts.

## State Transitions

```
From HOLD:
  - Stay HOLD (do nothing)
  - Go to SOLD (sell stock, gain +price)

From SOLD:
  - Must go to COOLDOWN (forced cooldown)

From COOLDOWN:
  - Stay COOLDOWN (do nothing)
  - Go to HOLD (buy stock, pay -price)
```

## Recurrence Relations

```
hold[i] = max(hold[i-1], cooldown[i-1] - prices[i])
          // keep holding OR buy from cooldown

sold[i] = hold[i-1] + prices[i]
          // sell what we were holding

cooldown[i] = max(cooldown[i-1], sold[i-1])
              // stay cooldown OR transition from sold
```

## Base Cases

```
hold[0] = -prices[0]   // Bought on day 0
sold[0] = 0            // Cannot sell on day 0 (invalid, but 0 for max)
cooldown[0] = 0        // Haven't done anything
```

## Approach 1: O(1) Space State Machine

### Algorithm Steps

```
1. Initialize: hold = -prices[0], sold = 0, cooldown = 0
2. For each day i from 1 to n-1:
   a. Save prevHold = hold
   b. hold = max(hold, cooldown - prices[i])
   c. cooldown = max(cooldown, sold)
   d. sold = prevHold + prices[i]
3. Return max(sold, cooldown)
```

### Why Save prevHold?

The `sold` calculation needs the hold value from the PREVIOUS day, not the updated value. If we update hold first, we lose the old value.

### Walkthrough Example

```
prices = [1, 2, 3, 0, 2]

Day 0: hold = -1, sold = 0, cooldown = 0
       (bought at price 1)

Day 1: price = 2
       prevHold = -1
       hold = max(-1, 0 - 2) = max(-1, -2) = -1  (keep holding)
       cooldown = max(0, 0) = 0  (stay cooldown)
       sold = -1 + 2 = 1  (if sold: profit 1)

Day 2: price = 3
       prevHold = -1
       hold = max(-1, 0 - 3) = -1  (keep holding)
       cooldown = max(0, 1) = 1  (transition from sold)
       sold = -1 + 3 = 2  (if sold: profit 2)

Day 3: price = 0
       prevHold = -1
       hold = max(-1, 1 - 0) = 1  (buy from cooldown!)
       cooldown = max(1, 2) = 2  (take sold path)
       sold = -1 + 0 = -1  (selling at 0 is bad)

Day 4: price = 2
       prevHold = 1
       hold = max(1, 2 - 2) = 1  (keep holding)
       cooldown = max(2, -1) = 2  (stay cooldown)
       sold = 1 + 2 = 3  (sell for profit 3!)

Result: max(3, 2) = 3
Optimal: Buy at 1, sell at 2, cooldown, buy at 0, sell at 2
```

## Complexity Analysis

**Time: O(n)** - single pass through prices

**Space: O(1)** - only 3 state variables

## Approach 2: O(n) Space DP Arrays

More intuitive, useful for debugging.

```cpp
int maxProfit(vector<int>& prices) {
    int n = prices.size();
    if (n <= 1) return 0;

    vector<int> hold(n), sold(n), cool(n);

    hold[0] = -prices[0];
    sold[0] = 0;
    cool[0] = 0;

    for (int i = 1; i < n; i++) {
        hold[i] = max(hold[i-1], cool[i-1] - prices[i]);
        sold[i] = hold[i-1] + prices[i];
        cool[i] = max(cool[i-1], sold[i-1]);
    }

    return max(sold[n-1], cool[n-1]);
}
```

## Why We Return max(sold, cool)?

At the end, we either:
1. Just sold (SOLD state) - captured final profit
2. In cooldown (COOLDOWN state) - sold earlier, waited

We cannot end in HOLD state (that would mean unrealized profit).

## Edge Cases

1. **n = 0**: Return 0 (no prices)
2. **n = 1**: Return 0 (cannot sell same day)
3. **Decreasing prices**: Return 0 (never buy)
4. **Two prices**: max(0, prices[1] - prices[0])

## State Machine Diagram

```
          buy
    +-----(-p)-----+
    |              |
    v              |
  [HOLD] --(+p)--> [SOLD]
    |               |
    | hold          | forced
    v               v
  [HOLD]        [COOLDOWN]
                    |
              +-----+
              |
              v
          [COOLDOWN]
```

## C++ Implementation

```cpp
int maxProfit(vector<int>& prices) {
    int n = prices.size();
    if (n <= 1) return 0;

    int hold = -prices[0];
    int sold = 0;
    int cooldown = 0;

    for (int i = 1; i < n; i++) {
        int prevHold = hold;
        hold = max(hold, cooldown - prices[i]);
        cooldown = max(cooldown, sold);
        sold = prevHold + prices[i];
    }

    return max(sold, cooldown);
}
```

## Why State Machine Over 2D DP?

2D DP would be `dp[day][state]` - same idea but more memory.
State machine uses O(1) space by tracking only current state values.

## Connection to Other Stock Problems

| Problem | States | Key Constraint |
|---------|--------|----------------|
| LC 121 (One transaction) | nothold, hold | Only one buy-sell |
| LC 122 (Unlimited) | nothold, hold | No constraint |
| LC 309 (Cooldown) | hold, sold, cool | Cooldown after sell |
| LC 714 (Fee) | nothold, hold | Subtract fee on sell |
| LC 188 (K transactions) | hold[k], nothold[k] | At most K buys |
