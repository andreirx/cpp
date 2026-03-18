# Design Twitter

**Difficulty:** Medium
**LeetCode:** 355
**Category:** System Design, Heap, Hash Table

## Problem Statement

Design a simplified version of Twitter where users can post tweets, follow/unfollow other users, and view the 10 most recent tweets in their news feed.

Implement the `Twitter` class:
- `Twitter()` Initializes the twitter object.
- `void postTweet(int userId, int tweetId)` Composes a new tweet with ID `tweetId` by user `userId`.
- `vector<int> getNewsFeed(int userId)` Retrieves the 10 most recent tweet IDs in the user's news feed. Each item includes tweets from users the user follows and their own tweets. Tweets must be ordered from most recent to least recent.
- `void follow(int followerId, int followeeId)` The user with ID `followerId` follows the user with ID `followeeId`.
- `void unfollow(int followerId, int followeeId)` The user with ID `followerId` unfollows the user with ID `followeeId`.

## Constraints

- `1 <= userId, followerId, followeeId <= 500`
- `0 <= tweetId <= 10^4`
- All tweets have unique IDs.
- At most `3 * 10^4` calls to `postTweet`, `getNewsFeed`, `follow`, and `unfollow`.

## Examples

### Example 1
```
Input:
["Twitter", "postTweet", "getNewsFeed", "follow", "postTweet", "getNewsFeed", "unfollow", "getNewsFeed"]
[[], [1, 5], [1], [1, 2], [2, 6], [1], [1, 2], [1]]

Output:
[null, null, [5], null, null, [6, 5], null, [5]]

Explanation:
Twitter twitter = new Twitter();
twitter.postTweet(1, 5); // User 1 posts tweet 5
twitter.getNewsFeed(1);  // [5] - User 1's own tweet
twitter.follow(1, 2);    // User 1 follows User 2
twitter.postTweet(2, 6); // User 2 posts tweet 6
twitter.getNewsFeed(1);  // [6, 5] - User 1 sees User 2's tweet (most recent first)
twitter.unfollow(1, 2);  // User 1 unfollows User 2
twitter.getNewsFeed(1);  // [5] - Only User 1's own tweets now
```

## Key Interview Insight

This is a classic merge K sorted lists problem in disguise. Each user has a list of tweets (sorted by time), and getNewsFeed merges the K lists from followed users.
