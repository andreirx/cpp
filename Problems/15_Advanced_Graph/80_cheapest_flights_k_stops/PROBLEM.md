# Cheapest Flights Within K Stops (LeetCode 787)

## Problem Statement

There are `n` cities connected by some number of flights. You are given an array `flights` where `flights[i] = [fromi, toi, pricei]` indicates there is a flight from city `fromi` to city `toi` with cost `pricei`.

You are also given three integers `src`, `dst`, and `k`, return the **cheapest price** from `src` to `dst` with at most `k` stops. If there is no such route, return `-1`.

A "stop" is an intermediate city (not counting src or dst).

## Examples

### Example 1:
```
Input:
n = 4, flights = [[0,1,100],[1,2,100],[2,0,100],[1,3,600],[2,3,200]]
src = 0, dst = 3, k = 1

Output: 700

Explanation:
The optimal path with at most 1 stop is 0 -> 1 -> 3 with cost 100 + 600 = 700.
Note: 0 -> 1 -> 2 -> 3 costs 400 but has 2 stops (nodes 1 and 2).
```

### Example 2:
```
Input:
n = 3, flights = [[0,1,100],[1,2,100],[0,2,500]]
src = 0, dst = 2, k = 1

Output: 200

Explanation:
With k=1, we can go 0 -> 1 -> 2 for cost 200.
Direct flight 0 -> 2 costs 500.
```

### Example 3:
```
Input:
n = 3, flights = [[0,1,100],[1,2,100],[0,2,500]]
src = 0, dst = 2, k = 0

Output: 500

Explanation:
With k=0 (no stops), only direct flight 0 -> 2 works.
Cost = 500.
```

## Constraints

- 1 <= n <= 100
- 0 <= flights.length <= (n * (n - 1) / 2)
- flights[i].length == 3
- 0 <= fromi, toi < n
- fromi != toi
- 1 <= pricei <= 10^4
- There are no duplicate flights
- 0 <= src, dst, k < n
- src != dst

## Key Observations

1. This is NOT standard Dijkstra - the stop constraint matters
2. A more expensive path with fewer stops might be better than a cheaper path with more stops
3. Bellman-Ford naturally handles the edge count constraint
4. K stops means at most K+1 edges in the path

## Follow-up

1. What if we needed exactly K stops instead of at most K?
2. How would you handle if the graph had negative edges?
3. Can you reconstruct the actual flight path?
