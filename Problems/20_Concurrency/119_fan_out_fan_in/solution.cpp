/**
 * Fan-Out / Fan-In Pattern
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * Fan-out: Distribute work from single source to multiple workers
 * Fan-in: Collect results from multiple workers to single destination
 *
 * This enables parallel processing of independent tasks.
 *
 * ============================================================================
 * ARCHITECTURE
 * ============================================================================
 *
 *      [Submit]──▶[Input Queue]──▶[Worker 1]──┐
 *                       │                      │
 *                       ├────▶[Worker 2]───────┼──▶[Output Queue]──▶[Collect]
 *                       │                      │
 *                       └────▶[Worker 3]──────┘
 *
 * Shared input queue = automatic load balancing
 * Workers pull tasks, push results
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <functional>
#include <chrono>
#include <atomic>
#include <random>

/**
 * Task: Unit of work to process
 */
struct Task {
    int id;
    int data;
    bool isPoisonPill;  // Signals worker to shut down

    Task() : id(-1), data(0), isPoisonPill(true) {}  // Poison pill constructor
    Task(int i, int d) : id(i), data(d), isPoisonPill(false) {}
};

/**
 * Result: Output from processing a task
 */
struct Result {
    int taskId;
    int workerId;
    int output;
    int processingTimeMs;
};

/**
 * FanOutFanIn: Pipeline with parallel workers
 */
class FanOutFanIn {
private:
    int numWorkers;
    std::vector<std::thread> workers;

    // Input queue (tasks)
    std::queue<Task> inputQueue;
    std::mutex inputMutex;
    std::condition_variable inputCV;

    // Output queue (results)
    std::queue<Result> outputQueue;
    std::mutex outputMutex;
    std::condition_variable outputCV;

    // Statistics
    std::atomic<int> tasksProcessed{0};

    /**
     * Worker thread function
     *
     * Loops until receiving poison pill:
     * 1. Wait for task
     * 2. Process task
     * 3. Push result
     */
    void workerFunction(int workerId) {
        std::cout << "[Worker " << workerId << "] Started\n";

        // Random delay to simulate varying processing times
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> delayDist(50, 200);

        while (true) {
            Task task;

            // Fan-out: Pull task from shared input queue
            {
                std::unique_lock<std::mutex> lock(inputMutex);
                inputCV.wait(lock, [this]() {
                    return !inputQueue.empty();
                });

                task = inputQueue.front();
                inputQueue.pop();
            }

            // Check for shutdown signal
            if (task.isPoisonPill) {
                std::cout << "[Worker " << workerId << "] Received shutdown signal\n";
                break;
            }

            // Process task (simulate work)
            auto startTime = std::chrono::steady_clock::now();
            int delay = delayDist(gen);
            std::this_thread::sleep_for(std::chrono::milliseconds(delay));

            // Compute result
            int output = task.data * task.data;  // Example: square the data

            auto endTime = std::chrono::steady_clock::now();
            int actualTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                endTime - startTime).count();

            std::cout << "[Worker " << workerId << "] Processed task " << task.id
                      << ": " << task.data << " -> " << output
                      << " (" << actualTime << "ms)\n";

            // Fan-in: Push result to output queue
            {
                std::lock_guard<std::mutex> lock(outputMutex);
                outputQueue.push({task.id, workerId, output, actualTime});
            }
            outputCV.notify_one();

            ++tasksProcessed;
        }

        std::cout << "[Worker " << workerId << "] Stopped\n";
    }

public:
    explicit FanOutFanIn(int nWorkers) : numWorkers(nWorkers) {
        std::cout << "=== FAN-OUT / FAN-IN PIPELINE ===\n";
        std::cout << "Creating " << numWorkers << " workers\n\n";

        // Start worker threads
        for (int i = 0; i < numWorkers; ++i) {
            workers.emplace_back(&FanOutFanIn::workerFunction, this, i);
        }
    }

    ~FanOutFanIn() {
        // Ensure shutdown is called
        shutdown();
    }

    /**
     * Submit tasks for processing (Fan-Out)
     *
     * Tasks are distributed to workers via shared queue.
     */
    void submit(const std::vector<Task>& tasks) {
        std::cout << "=== SUBMITTING " << tasks.size() << " TASKS ===\n";

        for (const auto& task : tasks) {
            {
                std::lock_guard<std::mutex> lock(inputMutex);
                inputQueue.push(task);
                std::cout << "Submitted task " << task.id
                          << " (data=" << task.data << ")\n";
            }
            inputCV.notify_one();
        }

        std::cout << "\n=== PROCESSING ===\n";
    }

    /**
     * Collect results (Fan-In)
     *
     * Waits for specified number of results.
     */
    std::vector<Result> collect(int numResults) {
        std::vector<Result> results;
        results.reserve(numResults);

        for (int i = 0; i < numResults; ++i) {
            std::unique_lock<std::mutex> lock(outputMutex);
            outputCV.wait(lock, [this]() {
                return !outputQueue.empty();
            });

            results.push_back(outputQueue.front());
            outputQueue.pop();
        }

        return results;
    }

    /**
     * Shutdown workers using poison pills
     */
    void shutdown() {
        std::cout << "\n=== SHUTDOWN ===\n";

        // Send poison pill to each worker
        {
            std::lock_guard<std::mutex> lock(inputMutex);
            for (int i = 0; i < numWorkers; ++i) {
                inputQueue.push(Task());  // Poison pill
            }
        }
        inputCV.notify_all();

        // Wait for workers to finish
        for (auto& t : workers) {
            if (t.joinable()) {
                t.join();
            }
        }

        std::cout << "All workers stopped\n";
        std::cout << "Total tasks processed: " << tasksProcessed.load() << "\n";
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  num_workers\n";
        std::cerr << "  num_tasks\n";
        std::cerr << "  task1_data task2_data ...\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open " << argv[1] << "\n";
        return 1;
    }

    int numWorkers, numTasks;
    fin >> numWorkers >> numTasks;

    std::vector<Task> tasks;
    for (int i = 0; i < numTasks; ++i) {
        int data;
        fin >> data;
        tasks.emplace_back(i, data);
    }

    FanOutFanIn pipeline(numWorkers);
    pipeline.submit(tasks);

    std::vector<Result> results = pipeline.collect(numTasks);

    std::cout << "\n=== RESULTS (completion order) ===\n";
    for (const auto& r : results) {
        std::cout << "Task " << r.taskId << ": output=" << r.output
                  << " (worker " << r.workerId << ", " << r.processingTimeMs << "ms)\n";
    }

    pipeline.shutdown();

    return 0;
}
