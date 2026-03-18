# Design Twitter - Solution

## The Core Insight

getNewsFeed is essentially "Merge K Sorted Lists" where K is the number of users being
followed. Each user's tweet list is sorted by timestamp (newest first).

### What is K-Way Merge?

K-way merge combines K individually sorted sequences into one sorted output. The naive
approach concatenates all sequences and sorts (O(N log N) where N = total elements). The
optimal approach uses a **min-heap of size K**:

1. Insert the first (most recent) element from each of the K sequences into the heap
2. Extract the top element (globally most recent) — this is the next output element
3. Insert the next element from the same sequence that produced the extracted element
4. Repeat until done

**Why the heap gives O(N log K):** Each of the N total elements is inserted into and
extracted from a heap of size K. Each heap operation is O(log K). Total: O(N log K).

When K is much smaller than N (few users followed, many tweets), this is significantly
better than O(N log N).

**For this problem specifically:** We only need the top 10 tweets, not a full merge.
So we can stop after extracting 10 elements from the heap — O(10 log K) = O(log K).
The simplified approach below pushes all tweets into a single heap instead, which is
acceptable for LeetCode constraints but not how a production system would work.

## Approach: HashMap + Min-Heap

### Data Structures

```cpp
struct Tweet {
    int id;
    int timestamp;
};

class Twitter {
    int globalTime = 0;  // Increases with each tweet
    unordered_map<int, vector<Tweet>> tweets;      // userId -> tweets
    unordered_map<int, unordered_set<int>> follows; // userId -> followed users
};
```

### postTweet(userId, tweetId)

```cpp
void postTweet(int userId, int tweetId) {
    tweets[userId].push_back({tweetId, globalTime++});
}
```

Time: O(1)

### follow(followerId, followeeId)

```cpp
void follow(int followerId, int followeeId) {
    if (followerId != followeeId) {  // Can't follow self
        follows[followerId].insert(followeeId);
    }
}
```

Time: O(1)

### unfollow(followerId, followeeId)

```cpp
void unfollow(int followerId, int followeeId) {
    follows[followerId].erase(followeeId);
}
```

Time: O(1)

### getNewsFeed(userId)

The key algorithm. Merge tweets from self and all followed users.

**Simple approach (for small data):**
```cpp
vector<int> getNewsFeed(int userId) {
    vector<Tweet> allTweets;

    // Add own tweets
    for (auto& t : tweets[userId]) {
        allTweets.push_back(t);
    }

    // Add followed users' tweets
    for (int followee : follows[userId]) {
        for (auto& t : tweets[followee]) {
            allTweets.push_back(t);
        }
    }

    // Sort by timestamp (descending)
    sort(allTweets.begin(), allTweets.end(),
         [](const Tweet& a, const Tweet& b) {
             return a.timestamp > b.timestamp;
         });

    // Take top 10
    vector<int> result;
    for (int i = 0; i < min(10, (int)allTweets.size()); ++i) {
        result.push_back(allTweets[i].id);
    }
    return result;
}
```

Time: O(N log N) where N = total tweets from relevant users

**Optimized approach (min-heap merge):**

```cpp
vector<int> getNewsFeed(int userId) {
    // Max-heap: (timestamp, tweetId)
    auto cmp = [](pair<int,int>& a, pair<int,int>& b) {
        return a.first < b.first;
    };
    priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> pq(cmp);

    // Add recent tweets from self and followed
    auto addRecent = [&](int uid) {
        if (tweets.count(uid)) {
            for (auto& t : tweets[uid]) {
                pq.push({t.timestamp, t.id});
            }
        }
    };

    addRecent(userId);
    for (int followee : follows[userId]) {
        addRecent(followee);
    }

    // Extract top 10
    vector<int> result;
    while (!pq.empty() && result.size() < 10) {
        result.push_back(pq.top().second);
        pq.pop();
    }

    return result;
}
```

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| postTweet | O(1) | O(1) |
| follow | O(1) | O(1) |
| unfollow | O(1) | O(1) |
| getNewsFeed | O(N log N) | O(N) |

Where N = total tweets from user and followed users.

## Optimization: Limit Tweet History

In real system, only keep recent tweets in memory:
- Store only last 100 tweets per user
- Older tweets archived to disk

## Scale Considerations

For millions of users:
1. **Shard by userId**: Distribute data
2. **Cache popular feeds**: Reduce computation
3. **Fan-out on write**: Pre-compute feeds when posting
