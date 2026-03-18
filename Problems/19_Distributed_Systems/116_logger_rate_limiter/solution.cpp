/**
 * Logger Rate Limiter
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Track last printed timestamp for each message using HashMap.
 * Allow print only if:
 * - Message never printed before, OR
 * - At least 10 seconds passed since last print
 *
 * ============================================================================
 * PRODUCTION CONSIDERATIONS
 * ============================================================================
 *
 * 1. Memory: Basic solution grows unbounded - need cleanup
 * 2. Concurrency: Need mutex for thread safety
 * 3. Distribution: For multiple servers, use Redis/Memcached
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <string>

class Logger {
private:
    std::unordered_map<std::string, int> lastPrinted;
    static const int COOLDOWN = 10;

public:
    Logger() {
        std::cout << "[Logger] Initialized with " << COOLDOWN << "s cooldown\n";
    }

    /**
     * Check if message should be printed at given timestamp.
     *
     * Returns true if:
     * - Message never seen before, OR
     * - At least COOLDOWN seconds since last print
     *
     * Time: O(1) - HashMap lookup/insert
     * Space: O(n) - stores all unique messages
     */
    bool shouldPrintMessage(int timestamp, const std::string& message) {
        auto it = lastPrinted.find(message);

        std::cout << "[shouldPrint] t=" << timestamp << ", msg=\"" << message << "\"";

        if (it == lastPrinted.end()) {
            // First occurrence
            lastPrinted[message] = timestamp;
            std::cout << " → ALLOW (first occurrence)\n";
            return true;
        }

        int timeSinceLast = timestamp - it->second;

        if (timeSinceLast >= COOLDOWN) {
            // Cooldown expired
            it->second = timestamp;  // Update timestamp
            std::cout << " → ALLOW (cooldown expired, waited " << timeSinceLast << "s)\n";
            return true;
        }

        // Still in cooldown
        std::cout << " → DENY (cooldown " << (COOLDOWN - timeSinceLast) << "s remaining)\n";
        return false;
    }

    /**
     * Debug: print internal state
     */
    void printState() {
        std::cout << "\n[State] Tracked messages:\n";
        for (const auto& pair : lastPrinted) {
            std::cout << "  \"" << pair.first << "\" → last at t=" << pair.second << "\n";
        }
        std::cout << "\n";
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  n\n";
        std::cerr << "  timestamp1 message1\n";
        std::cerr << "  timestamp2 message2\n";
        std::cerr << "  ...\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open " << argv[1] << "\n";
        return 1;
    }

    std::cout << "=== LOGGER RATE LIMITER ===\n";
    std::cout << "Input file: " << argv[1] << "\n\n";

    Logger logger;

    int n;
    fin >> n;

    std::vector<bool> results;

    for (int i = 0; i < n; ++i) {
        int timestamp;
        std::string message;
        fin >> timestamp >> message;

        bool result = logger.shouldPrintMessage(timestamp, message);
        results.push_back(result);
    }

    logger.printState();

    std::cout << "=== RESULTS ===\n";
    std::cout << "[";
    for (size_t i = 0; i < results.size(); ++i) {
        std::cout << (results[i] ? "true" : "false");
        if (i < results.size() - 1) std::cout << ", ";
    }
    std::cout << "]\n";

    return 0;
}
