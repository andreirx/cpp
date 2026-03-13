/*******************************************************************************
 * PROBLEM 73: Rate Limiter (Sliding Window)
 *
 * CORE INSIGHT:
 * Allow at most K requests per client within a sliding time window of W
 * milliseconds. Use a TIMESTAMP QUEUE per client: store timestamps of recent
 * requests, evict expired ones, count remaining.
 *
 * THE SLIDING WINDOW APPROACH:
 * For each client, maintain a queue of request timestamps.
 * On each request at time T:
 * 1. Remove all timestamps <= (T - W) from front of queue (expired)
 * 2. If queue.size() < K: Allow request, add T to queue
 * 3. Else: Reject request (rate limit exceeded)
 *
 * WHY QUEUE (FIFO):
 * Timestamps arrive in increasing order. Oldest timestamps are at front.
 * Expired timestamps are always at front (they have the smallest values).
 * Queue provides O(1) front access and pop_front - perfect for eviction.
 *
 * UNDER THE HOOD - Sliding vs Fixed Window:
 *
 * Fixed Window:
 * - Divide time into fixed intervals [0,W), [W,2W), [2W,3W)...
 * - Count requests in each interval
 * - Problem: Burst at end of window + burst at start of next = 2K requests
 *   in window-sized period
 *
 * Sliding Window:
 * - For each request, look back exactly W time units
 * - No boundary issues, smoother rate limiting
 * - More accurate but requires storing individual timestamps
 *
 * TIMESTAMP QUEUE VISUALIZATION:
 *
 * Window = 1000ms, Max = 3 requests
 * Client "A" requests at: 100, 200, 500, 800, 1200
 *
 * T=100:  Queue=[100], size=1 < 3, ALLOW
 * T=200:  Queue=[100,200], size=2 < 3, ALLOW
 * T=500:  Queue=[100,200,500], size=3 = 3, but not > 3, ALLOW
 * T=800:  Queue=[100,200,500,800], size=4 > 3? No wait...
 *         First evict: T-W = 800-1000 = -200, nothing expired
 *         Queue=[100,200,500], size=3, REJECT (at capacity)
 *
 * T=1200: T-W = 1200-1000 = 200
 *         Evict timestamps <= 200: Remove 100, 200
 *         Queue=[500], size=1 < 3, ALLOW, Queue=[500,1200]
 *
 * DATA STRUCTURE:
 * unordered_map<clientId, queue<timestamp>>
 *
 * Each client has their own queue. New clients auto-created on first request.
 *
 * AMORTIZED ANALYSIS:
 * Each timestamp is pushed once and popped once.
 * Over N requests, total push + pop operations = 2N.
 * Amortized O(1) per request.
 *
 * COMPLEXITY:
 * - shouldAllow: O(1) amortized
 *   - Eviction: Each timestamp evicted at most once over its lifetime
 *   - Push: O(1)
 *   - Size check: O(1)
 * - Space: O(K * C) where K = max requests per window, C = number of clients
 *   Each client stores at most K timestamps
 *
 * ALTERNATIVE: Token Bucket Algorithm
 * - Each client has a bucket of tokens (capacity K)
 * - Tokens refill at rate K/W per millisecond
 * - Request consumes one token; rejected if no tokens
 * - More memory-efficient (just store count + last_refill_time)
 * - But sliding window is more intuitive for "K requests per W ms"
 *
 * DISTRIBUTED RATE LIMITING:
 * In production, rate limiter state must be shared across servers.
 * Common approach: Redis with ZSET (sorted set) for timestamps.
 * ZADD for insert, ZREMRANGEBYSCORE for eviction, ZCARD for count.
 *
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <queue>

class RateLimiter {
    int maxRequests;
    int windowMs;
    // Each client has a queue of request timestamps
    std::unordered_map<std::string, std::queue<int>> clientTimestamps;

public:
    RateLimiter(int maxReq, int windowSize)
        : maxRequests(maxReq), windowMs(windowSize) {
        std::cout << "Created RateLimiter: max " << maxRequests
                  << " requests per " << windowMs << "ms window\n\n";
    }

    bool shouldAllow(const std::string& clientId, int timestamp) {
        std::cout << "SHOULD_ALLOW(\"" << clientId << "\", " << timestamp << ")\n";

        auto& q = clientTimestamps[clientId];
        int windowStart = timestamp - windowMs;

        std::cout << "  Window: (" << windowStart << ", " << timestamp << "]\n";

        // Evict expired timestamps (those outside the sliding window)
        // Expired = timestamp <= windowStart (strictly before current window)
        int evicted = 0;
        while (!q.empty() && q.front() <= windowStart) {
            std::cout << "  Evicting expired timestamp: " << q.front() << "\n";
            q.pop();
            evicted++;
        }
        if (evicted > 0) {
            std::cout << "  Evicted " << evicted << " expired request(s)\n";
        }

        // Print current queue state
        std::cout << "  Current requests in window: " << q.size() << "/" << maxRequests << "\n";

        // Check if under capacity
        if ((int)q.size() < maxRequests) {
            q.push(timestamp);
            std::cout << "  ALLOWED - request recorded at " << timestamp << "\n";
            printClientState(clientId);
            return true;
        }

        std::cout << "  REJECTED - rate limit exceeded\n";
        printClientState(clientId);
        return false;
    }

private:
    void printClientState(const std::string& clientId) {
        std::cout << "  Client \"" << clientId << "\" timestamps: [";

        // Copy queue to print (necessary since queue doesn't support iteration)
        std::queue<int> copy = clientTimestamps[clientId];
        bool first = true;
        while (!copy.empty()) {
            if (!first) std::cout << ", ";
            std::cout << copy.front();
            copy.pop();
            first = false;
        }
        std::cout << "]\n\n";
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Cannot open file: " << argv[1] << "\n";
        return 1;
    }

    RateLimiter* rl = nullptr;

    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string op;
        iss >> op;

        if (op == "init") {
            int maxReq, windowMs;
            iss >> maxReq >> windowMs;
            delete rl;
            rl = new RateLimiter(maxReq, windowMs);
        } else if (op == "allow") {
            std::string clientId;
            int timestamp;
            iss >> clientId >> timestamp;
            bool result = rl->shouldAllow(clientId, timestamp);
            std::cout << "  Result: " << (result ? "true" : "false") << "\n\n";
        }
    }

    delete rl;
    return 0;
}
