# Patterns to Recognize - Design Twitter

## Pattern Category
**Merge K Sorted Lists** - News feed is a merge of multiple tweet streams.

## Recognition Triggers

1. **"Most recent from multiple sources"** - Merge sorted streams
2. **"News feed"** - Aggregation of followed users
3. **"Follow/unfollow"** - Graph relationship tracking
4. **"Top K from multiple lists"** - Min-heap merge pattern

## Mental Model

```
User 1 follows: [2, 3, 4]

User 1 tweets: [t5, t3, t1]  (newest to oldest)
User 2 tweets: [t6, t2]
User 3 tweets: [t7, t4]
User 4 tweets: []

getNewsFeed(1):
  Merge all lists, take top 10
  = [t7, t6, t5, t4, t3, t2, t1]

Use min-heap of size K to efficiently merge K lists.
```

## Data Structures

| Component | Structure | Purpose |
|-----------|-----------|---------|
| User Tweets | HashMap<userId, vector<Tweet>> | Store each user's tweets |
| Follows | HashMap<userId, set<userId>> | Who each user follows |
| Global Time | Counter | Timestamp for ordering |

## Algorithm for getNewsFeed

1. Gather all tweet lists (self + followed users)
2. Use min-heap to merge
3. Each heap entry: (timestamp, tweetId, listIndex, positionInList)
4. Pop 10 times to get result

**Alternative:** Push all relevant tweets to heap, pop 10. Simpler but less efficient for large tweet histories.

## Common Mistakes

1. **Forgetting self tweets**: User sees their own tweets too
2. **Wrong ordering**: Most recent first (max timestamp first)
3. **Unfollowing self**: Some implementations allow this (usually shouldn't)
4. **Global time not unique**: Use counter, not real time

## C++11 Specific Notes

```cpp
// Tweet with timestamp
struct Tweet {
    int id;
    int time;
};

// Use priority_queue with custom comparator
auto cmp = [](const auto& a, const auto& b) {
    return a.time < b.time;  // Max-heap by time
};
std::priority_queue<Tweet, vector<Tweet>, decltype(cmp)> pq(cmp);

// HashSet for follows
std::unordered_map<int, std::unordered_set<int>> follows;
```

## Related Problems

- Merge K Sorted Lists (LC 23)
- Kth Largest Element in N Arrays
- Design Search Autocomplete
