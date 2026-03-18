/**
 * Design Twitter
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * getNewsFeed is "Merge K Sorted Lists" in disguise:
 * - K = number of users being followed
 * - Each list = one user's tweets (sorted by timestamp)
 * - Result = top 10 from merged list
 *
 * ============================================================================
 * DATA STRUCTURES
 * ============================================================================
 *
 * 1. Tweet storage: userId -> vector<Tweet>
 *    Each user has a list of their tweets, newest at end
 *
 * 2. Follow graph: userId -> set<userId>
 *    Track who each user follows
 *
 * 3. Global timestamp counter
 *    Monotonically increasing to order tweets
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <algorithm>

struct Tweet {
    int id;
    int timestamp;

    Tweet(int i, int t) : id(i), timestamp(t) {}
};

class Twitter {
private:
    int globalTime;
    std::unordered_map<int, std::vector<Tweet>> tweets;
    std::unordered_map<int, std::unordered_set<int>> follows;

public:
    Twitter() : globalTime(0) {
        std::cout << "[Twitter] Initialized\n";
    }

    /**
     * Post a new tweet
     *
     * Append to user's tweet list with current timestamp.
     * Increment global time after.
     */
    void postTweet(int userId, int tweetId) {
        tweets[userId].emplace_back(tweetId, globalTime++);
        std::cout << "[postTweet] User " << userId << " posted tweet " << tweetId
                  << " (time=" << globalTime - 1 << ")\n";
    }

    /**
     * Get news feed for user
     *
     * Merges tweets from self and all followed users.
     * Returns up to 10 most recent tweets.
     *
     * Uses max-heap to efficiently get top K from N items.
     */
    std::vector<int> getNewsFeed(int userId) {
        std::cout << "[getNewsFeed] Fetching feed for user " << userId << "\n";

        // Collect all relevant user IDs (self + followed)
        std::vector<int> sources;
        sources.push_back(userId);
        if (follows.count(userId)) {
            for (int followee : follows[userId]) {
                sources.push_back(followee);
            }
        }

        // Max-heap: (timestamp, tweetId)
        // We want highest timestamps first
        auto cmp = [](const std::pair<int,int>& a, const std::pair<int,int>& b) {
            return a.first < b.first;  // Max-heap
        };
        std::priority_queue<std::pair<int,int>,
                           std::vector<std::pair<int,int>>,
                           decltype(cmp)> pq(cmp);

        // Add all tweets from relevant users to heap
        for (int uid : sources) {
            if (tweets.count(uid)) {
                for (const auto& tweet : tweets[uid]) {
                    pq.push({tweet.timestamp, tweet.id});
                }
            }
        }

        // Extract top 10
        std::vector<int> result;
        while (!pq.empty() && result.size() < 10) {
            result.push_back(pq.top().second);
            pq.pop();
        }

        std::cout << "  Feed: [";
        for (size_t i = 0; i < result.size(); ++i) {
            std::cout << result[i];
            if (i < result.size() - 1) std::cout << ", ";
        }
        std::cout << "]\n";

        return result;
    }

    /**
     * User follows another user
     */
    void follow(int followerId, int followeeId) {
        if (followerId != followeeId) {  // Can't follow self
            follows[followerId].insert(followeeId);
            std::cout << "[follow] User " << followerId << " follows user " << followeeId << "\n";
        }
    }

    /**
     * User unfollows another user
     */
    void unfollow(int followerId, int followeeId) {
        if (follows.count(followerId)) {
            follows[followerId].erase(followeeId);
            std::cout << "[unfollow] User " << followerId << " unfollows user " << followeeId << "\n";
        }
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  n (number of operations)\n";
        std::cerr << "  operation [args...]\n";
        std::cerr << "Operations: postTweet userId tweetId, getNewsFeed userId,\n";
        std::cerr << "            follow followerId followeeId, unfollow followerId followeeId\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open " << argv[1] << "\n";
        return 1;
    }

    std::cout << "=== DESIGN TWITTER ===\n";
    std::cout << "Input file: " << argv[1] << "\n\n";

    Twitter twitter;

    int n;
    fin >> n;

    for (int i = 0; i < n; ++i) {
        std::string op;
        fin >> op;

        if (op == "postTweet") {
            int userId, tweetId;
            fin >> userId >> tweetId;
            twitter.postTweet(userId, tweetId);
        } else if (op == "getNewsFeed") {
            int userId;
            fin >> userId;
            twitter.getNewsFeed(userId);
        } else if (op == "follow") {
            int followerId, followeeId;
            fin >> followerId >> followeeId;
            twitter.follow(followerId, followeeId);
        } else if (op == "unfollow") {
            int followerId, followeeId;
            fin >> followerId >> followeeId;
            twitter.unfollow(followerId, followeeId);
        }
    }

    std::cout << "\n=== DONE ===\n";

    return 0;
}
