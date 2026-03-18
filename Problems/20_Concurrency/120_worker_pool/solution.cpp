/**
 * Worker Pool (Thread Pool)
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * A thread pool maintains pre-created worker threads that execute tasks from
 * a shared queue. This amortizes thread creation cost and limits concurrency.
 *
 * Key components:
 * - Task queue: holds pending work
 * - Worker threads: execute tasks in loop
 * - Synchronization: coordinate queue access and shutdown
 *
 * ============================================================================
 * UNDER THE HOOD: std::future / std::promise
 * ============================================================================
 *
 * Promise-future pair enables returning results from async tasks:
 *
 * std::promise<T>: Producer side
 *   - set_value(v): Store result, unblock future.get()
 *   - set_exception(e): Store exception, future.get() throws
 *
 * std::future<T>: Consumer side
 *   - get(): Block until result available, return it
 *   - wait(): Block until ready (don't consume result)
 *   - valid(): Check if has shared state
 *
 * Promise creates shared state, future reads it. One-shot communication.
 *
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <future>
#include <atomic>
#include <chrono>
#include <random>

/**
 * ThreadPool: Reusable pool of worker threads
 */
class ThreadPool {
private:
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;

    std::mutex queueMutex;
    std::condition_variable cv;

    std::atomic<bool> stopFlag{false};
    std::atomic<int> activeTasks{0};
    std::atomic<int> completedTasks{0};

    /**
     * Worker thread function
     *
     * Runs in infinite loop:
     * 1. Wait for task or shutdown
     * 2. Execute task
     * 3. Update stats
     */
    void workerFunction(int id) {
        std::cout << "[Worker " << id << "] Started\n";

        while (true) {
            std::function<void()> task;

            {
                std::unique_lock<std::mutex> lock(queueMutex);

                // Wait until: (1) task available OR (2) shutdown
                cv.wait(lock, [this]() {
                    return stopFlag.load() || !tasks.empty();
                });

                // Exit if shutdown AND no more tasks
                if (stopFlag.load() && tasks.empty()) {
                    std::cout << "[Worker " << id << "] Shutting down\n";
                    return;
                }

                // Dequeue task
                task = std::move(tasks.front());
                tasks.pop();
                ++activeTasks;
            }

            // Execute task (outside lock!)
            task();

            --activeTasks;
            ++completedTasks;
        }
    }

public:
    /**
     * Create thread pool with specified number of workers
     *
     * Threads are created immediately and start waiting for tasks.
     */
    explicit ThreadPool(size_t numThreads) {
        std::cout << "=== CREATING THREAD POOL ===\n";
        std::cout << "Workers: " << numThreads << "\n\n";

        for (size_t i = 0; i < numThreads; ++i) {
            workers.emplace_back(&ThreadPool::workerFunction, this, static_cast<int>(i));
        }
    }

    /**
     * Destructor: Shutdown pool gracefully
     */
    ~ThreadPool() {
        shutdown();
    }

    /**
     * Submit task and get future for result
     *
     * Uses std::packaged_task to wrap callable and get future.
     *
     * Template magic explained:
     * - F is the callable type (lambda, function pointer, etc.)
     * - decltype(f()) is the return type of F
     * - We create a packaged_task that wraps f
     * - Get future from packaged_task before moving it to queue
     */
    template<typename F>
    auto submit(F&& f) -> std::future<decltype(f())> {
        using ReturnType = decltype(f());

        // Create packaged_task (wraps callable + provides future)
        auto task = std::make_shared<std::packaged_task<ReturnType()>>(
            std::forward<F>(f)
        );

        // Get future before task is moved
        std::future<ReturnType> result = task->get_future();

        // Enqueue task
        {
            std::lock_guard<std::mutex> lock(queueMutex);

            if (stopFlag.load()) {
                throw std::runtime_error("Cannot submit to stopped pool");
            }

            // Wrap packaged_task in void() function
            tasks.push([task]() { (*task)(); });
        }

        cv.notify_one();
        return result;
    }

    /**
     * Graceful shutdown: finish queued tasks, then stop
     */
    void shutdown() {
        std::cout << "\n=== SHUTTING DOWN POOL ===\n";

        stopFlag.store(true);
        cv.notify_all();

        for (auto& worker : workers) {
            if (worker.joinable()) {
                worker.join();
            }
        }

        std::cout << "Pool shutdown complete\n";
        std::cout << "Total completed: " << completedTasks.load() << "\n";
    }

    // Statistics
    size_t queueSize() {
        std::lock_guard<std::mutex> lock(queueMutex);
        return tasks.size();
    }

    int getActiveTasks() const { return activeTasks.load(); }
    int getCompletedTasks() const { return completedTasks.load(); }
};

// Example task: compute square with random delay
int computeSquare(int x, int taskId) {
    // Simulate varying computation time
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> delay(100, 500);

    std::this_thread::sleep_for(std::chrono::milliseconds(delay(gen)));

    int result = x * x;
    std::cout << "[Task " << taskId << "] " << x << "^2 = " << result << "\n";
    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  num_threads\n";
        std::cerr << "  num_tasks\n";
        std::cerr << "  value1 value2 ... valueN\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open " << argv[1] << "\n";
        return 1;
    }

    int numThreads, numTasks;
    fin >> numThreads >> numTasks;

    std::vector<int> values(numTasks);
    for (int i = 0; i < numTasks; ++i) {
        fin >> values[i];
    }

    ThreadPool pool(numThreads);

    std::cout << "=== SUBMITTING TASKS ===\n";

    std::vector<std::future<int>> futures;
    for (int i = 0; i < numTasks; ++i) {
        int val = values[i];
        int taskId = i;

        futures.push_back(pool.submit([val, taskId]() {
            return computeSquare(val, taskId);
        }));

        std::cout << "Submitted task " << i << " (value=" << val << ")\n";
    }

    std::cout << "\n=== WAITING FOR RESULTS ===\n";

    // Collect results
    std::vector<int> results;
    for (int i = 0; i < numTasks; ++i) {
        try {
            int result = futures[i].get();  // Blocks until ready
            results.push_back(result);
            std::cout << "Got result for task " << i << ": " << result << "\n";
        } catch (const std::exception& e) {
            std::cout << "Task " << i << " threw exception: " << e.what() << "\n";
        }
    }

    std::cout << "\n=== FINAL RESULTS ===\n";
    for (int i = 0; i < numTasks; ++i) {
        std::cout << values[i] << "^2 = " << results[i] << "\n";
    }

    pool.shutdown();

    return 0;
}
