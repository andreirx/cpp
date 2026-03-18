# Design Leaderboard - Solution

## The Core Insight

Trade-off between update speed and query speed:
- HashMap: O(1) updates, O(n log n) top(K)
- Sorted structure: O(log n) updates, O(K) top(K)

Given constraints (≤1000 calls), HashMap is sufficient.

## Approach 1: HashMap + Sort (Simple)

```cpp
class Leaderboard {
    unordered_map<int, int> scores;

public:
    void addScore(int playerId, int score) {
        scores[playerId] += score;
    }

    int top(int K) {
        vector<int> vals;
        for (auto& p : scores) {
            if (p.second > 0) vals.push_back(p.second);
        }
        sort(vals.rbegin(), vals.rend());
        int sum = 0;
        for (int i = 0; i < K && i < (int)vals.size(); ++i) {
            sum += vals[i];
        }
        return sum;
    }

    void reset(int playerId) {
        scores[playerId] = 0;
    }
};
```

**Complexity:**
- addScore: O(1)
- top(K): O(n log n)
- reset: O(1)

## Approach 2: HashMap + Heap (Optimized Query)

Use partial_sort or min-heap of size K:

```cpp
int top(int K) {
    priority_queue<int, vector<int>, greater<int>> minHeap;  // size K

    for (auto& p : scores) {
        if (p.second > 0) {
            minHeap.push(p.second);
            if (minHeap.size() > K) minHeap.pop();
        }
    }

    int sum = 0;
    while (!minHeap.empty()) {
        sum += minHeap.top();
        minHeap.pop();
    }
    return sum;
}
```

**top(K):** O(n log K) instead of O(n log n)

## Approach 3: Multiset (Balanced Operations)

```cpp
class Leaderboard {
    unordered_map<int, int> scores;
    multiset<int, greater<int>> sorted;

public:
    void addScore(int playerId, int score) {
        if (scores.count(playerId) && scores[playerId] > 0) {
            sorted.erase(sorted.find(scores[playerId]));
        }
        scores[playerId] += score;
        sorted.insert(scores[playerId]);
    }

    int top(int K) {
        int sum = 0;
        auto it = sorted.begin();
        for (int i = 0; i < K && it != sorted.end(); ++i, ++it) {
            sum += *it;
        }
        return sum;
    }

    void reset(int playerId) {
        if (scores[playerId] > 0) {
            sorted.erase(sorted.find(scores[playerId]));
        }
        scores[playerId] = 0;
    }
};
```

**Complexity:**
- addScore: O(log n)
- top(K): O(K)
- reset: O(log n)

## Walkthrough

```
addScore(1, 73):  scores = {1:73}
addScore(2, 56):  scores = {1:73, 2:56}
addScore(3, 39):  scores = {1:73, 2:56, 3:39}
addScore(4, 51):  scores = {1:73, 2:56, 3:39, 4:51}
addScore(5, 4):   scores = {1:73, 2:56, 3:39, 4:51, 5:4}

top(1): sorted = [73, 56, 51, 39, 4] → return 73

reset(1): scores = {1:0, 2:56, 3:39, 4:51, 5:4}
reset(2): scores = {1:0, 2:0, 3:39, 4:51, 5:4}

addScore(2, 51): scores = {1:0, 2:51, 3:39, 4:51, 5:4}

top(3): sorted = [51, 51, 39, 4] → return 51 + 51 + 39 = 141
```

## Which Approach to Use?

- **Small n, infrequent queries**: HashMap + Sort
- **Frequent top(K) with small K**: Multiset
- **Large scale**: External sorted storage (Redis Sorted Set)
