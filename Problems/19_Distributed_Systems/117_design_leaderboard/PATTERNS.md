# Patterns to Recognize - Design Leaderboard

## Pattern Category
**Top-K with Dynamic Updates** - Maintain rankings with changing scores.

## Recognition Triggers

1. **"Leaderboard/ranking"** - Sorted access to data
2. **"Top K"** - Need highest elements
3. **"Score updates"** - Dynamic changes
4. **"Sum of top K"** - Aggregation over rankings

## Mental Model

```
Data: {playerId → score}

Operations:
- addScore: Increment/set score
- top(K): Sum K highest scores
- reset: Set score to 0

Trade-off: Fast updates vs fast queries
```

## Approaches

| Approach | addScore | top(K) | reset | Space |
|----------|----------|--------|-------|-------|
| HashMap + Sort | O(1) | O(n log n) | O(1) | O(n) |
| HashMap + MinHeap | O(1) | O(n log K) | O(1) | O(n) |
| TreeMap (multiset) | O(log n) | O(K) | O(log n) | O(n) |

## Approach 1: HashMap (Simple)

```cpp
unordered_map<int, int> scores;

void addScore(int id, int score) {
    scores[id] += score;
}

int top(int K) {
    vector<int> vals;
    for (auto& p : scores) vals.push_back(p.second);
    sort(vals.rbegin(), vals.rend());
    return accumulate(vals.begin(), vals.begin() + K, 0);
}

void reset(int id) {
    scores[id] = 0;
}
```

## Approach 2: TreeMap (Balanced)

```cpp
unordered_map<int, int> scores;       // id → score
multiset<int, greater<int>> sorted;   // sorted scores

void addScore(int id, int score) {
    if (scores.count(id)) {
        sorted.erase(sorted.find(scores[id]));
    }
    scores[id] += score;
    sorted.insert(scores[id]);
}

int top(int K) {
    int sum = 0;
    auto it = sorted.begin();
    for (int i = 0; i < K && it != sorted.end(); ++i, ++it) {
        sum += *it;
    }
    return sum;
}
```

## Common Mistakes

1. **Forgetting to update sorted structure**: Must remove old, add new
2. **Off-by-one in top K**: Check if K > size
3. **Reset doesn't remove from sorted**: Must handle score=0 entries

## C++11 Specific Notes

```cpp
// multiset for sorted access with duplicates
std::multiset<int, std::greater<int>> sorted;

// partial_sort for top K
std::vector<int> scores;
std::partial_sort(scores.begin(), scores.begin() + K, scores.end(),
                  std::greater<int>());
```

## Related Problems

- Kth Largest Element (LC 215)
- Top K Frequent Elements (LC 347)
- Design Search Autocomplete (LC 642)
