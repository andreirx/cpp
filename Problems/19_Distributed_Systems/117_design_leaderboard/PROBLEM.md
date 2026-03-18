# Design Leaderboard

**Difficulty:** Medium
**LeetCode:** 1244
**Category:** Hash Table, Design, Sorting, Heap

## Problem Statement

Design a Leaderboard class that has the following functions:

- `addScore(playerId, score)`: Update the leaderboard by adding `score` to the given player's score. If there is no player with such id, add them with the given score.
- `top(K)`: Return the sum of the top `K` highest scores.
- `reset(playerId)`: Reset the score of the player with the given id to 0 (effectively removing them from the leaderboard). It is guaranteed the player was added before calling this function.

## Constraints

- `1 <= playerId, K <= 10000`
- `1 <= score <= 100`
- It is guaranteed that player was added before reset is called.
- At most `1000` calls to `addScore`, `top`, and `reset`.

## Examples

### Example 1
```
Input:
["Leaderboard","addScore","addScore","addScore","addScore","addScore","top","reset","reset","addScore","top"]
[[],[1,73],[2,56],[3,39],[4,51],[5,4],[1],[1],[2],[2,51],[3]]

Output:
[null,null,null,null,null,null,73,null,null,null,141]

Explanation:
Leaderboard leaderboard = new Leaderboard();
leaderboard.addScore(1,73);   // [[1,73]]
leaderboard.addScore(2,56);   // [[1,73],[2,56]]
leaderboard.addScore(3,39);   // [[1,73],[2,56],[3,39]]
leaderboard.addScore(4,51);   // [[1,73],[2,56],[3,39],[4,51]]
leaderboard.addScore(5,4);    // [[1,73],[2,56],[3,39],[4,51],[5,4]]
leaderboard.top(1);           // return 73
leaderboard.reset(1);         // [[2,56],[3,39],[4,51],[5,4]]
leaderboard.reset(2);         // [[3,39],[4,51],[5,4]]
leaderboard.addScore(2,51);   // [[2,51],[3,39],[4,51],[5,4]]
leaderboard.top(3);           // return 141 = 51 + 51 + 39
```

## Key Interview Insight

This problem explores the trade-off between different operations. Using a HashMap is simple but top(K) is O(n log n). Using a sorted structure improves top(K) but complicates updates.
