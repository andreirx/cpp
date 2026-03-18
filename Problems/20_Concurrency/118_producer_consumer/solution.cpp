/**
 * Producer-Consumer with Bounded Buffer
 *
 * ============================================================================
 * CORE INSIGHT
 * ============================================================================
 *
 * The classic concurrency problem demonstrating:
 * - Mutual exclusion (mutex)
 * - Condition synchronization (condition_variable)
 * - Blocking without busy-waiting
 *
 * Two conditions to wait on:
 * - notFull: producers wait when buffer is full
 * - notEmpty: consumers wait when buffer is empty
 *
 * ============================================================================
 * UNDER THE HOOD: std::condition_variable
 * ============================================================================
 *
 * A condition_variable is backed by the OS (pthread_cond on Unix, Event on Win):
 *
 * wait(lock):
 *   1. Atomically: release lock + add thread to wait queue
 *   2. Thread sleeps (not consuming CPU)
 *   3. On wakeup: re-acquire lock
 *   4. Return to caller
 *
 * notify_one():
 *   1. Move one thread from wait queue to ready queue
 *   2. That thread will eventually be scheduled
 *
 * Key: wait() releases the lock ATOMICALLY with sleeping. This prevents
 * the "lost wakeup" problem.
 *
 * ============================================================================
 * COMPILE WITH: clang++ -std=c++11 -pthread -o solution solution.cpp
 * ============================================================================
 */

#include <iostream>
#include <fstream>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <chrono>
#include <atomic>

/**
 * BoundedBuffer: Thread-safe queue with blocking on full/empty.
 *
 * Template parameter T is the element type.
 */
template<typename T>
class BoundedBuffer {
private:
    std::queue<T> buffer;
    size_t capacity;

    std::mutex mtx;
    std::condition_variable notFull;   // Signaled when item removed
    std::condition_variable notEmpty;  // Signaled when item added

    // Statistics for visualization
    std::atomic<int> totalProduced{0};
    std::atomic<int> totalConsumed{0};

public:
    explicit BoundedBuffer(size_t cap) : capacity(cap) {
        std::cout << "[Buffer] Created with capacity " << cap << "\n";
    }

    /**
     * Produce (enqueue) an item.
     *
     * Blocks if buffer is full until space is available.
     *
     * MEMORY MODEL:
     * - unique_lock needed (not lock_guard) because wait() releases/re-acquires
     * - Lambda predicate form handles spurious wakeups automatically
     */
    void produce(T item, int producerId) {
        std::unique_lock<std::mutex> lock(mtx);

        // Wait while buffer is full
        // Lambda form: wait(lock, predicate) is equivalent to:
        //   while (!predicate()) wait(lock);
        notFull.wait(lock, [this]() {
            return buffer.size() < capacity;
        });

        // Critical section: add item
        buffer.push(item);
        ++totalProduced;

        std::cout << "[Producer " << producerId << "] Produced: " << item
                  << " | Buffer size: " << buffer.size() << "/" << capacity << "\n";

        // Signal one waiting consumer
        // Note: signal INSIDE lock ensures consumer sees the new item
        notEmpty.notify_one();

        // Lock released automatically when unique_lock goes out of scope
    }

    /**
     * Consume (dequeue) an item.
     *
     * Blocks if buffer is empty until item is available.
     */
    T consume(int consumerId) {
        std::unique_lock<std::mutex> lock(mtx);

        // Wait while buffer is empty
        notEmpty.wait(lock, [this]() {
            return !buffer.empty();
        });

        // Critical section: remove item
        T item = buffer.front();
        buffer.pop();
        ++totalConsumed;

        std::cout << "[Consumer " << consumerId << "] Consumed: " << item
                  << " | Buffer size: " << buffer.size() << "/" << capacity << "\n";

        // Signal one waiting producer
        notFull.notify_one();

        return item;
    }

    // For reporting
    int getProducedCount() const { return totalProduced.load(); }
    int getConsumedCount() const { return totalConsumed.load(); }
    size_t size() {
        std::lock_guard<std::mutex> lock(mtx);
        return buffer.size();
    }
};

// Producer thread function
void producerThread(BoundedBuffer<int>& buffer, int id, int count) {
    for (int i = 0; i < count; ++i) {
        int item = id * 1000 + i;  // Unique item ID
        buffer.produce(item, id);

        // Simulate variable production time
        std::this_thread::sleep_for(std::chrono::milliseconds(50 + (id * 10)));
    }
    std::cout << "[Producer " << id << "] Finished producing " << count << " items\n";
}

// Consumer thread function
void consumerThread(BoundedBuffer<int>& buffer, int id, int count) {
    for (int i = 0; i < count; ++i) {
        int item = buffer.consume(id);

        // Simulate variable consumption time
        std::this_thread::sleep_for(std::chrono::milliseconds(70 + (id * 15)));
    }
    std::cout << "[Consumer " << id << "] Finished consuming " << count << " items\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        std::cerr << "Input format:\n";
        std::cerr << "  buffer_capacity\n";
        std::cerr << "  num_producers num_consumers\n";
        std::cerr << "  items_per_producer items_per_consumer\n";
        return 1;
    }

    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Error: Cannot open " << argv[1] << "\n";
        return 1;
    }

    int capacity;
    int numProducers, numConsumers;
    int itemsPerProducer, itemsPerConsumer;

    fin >> capacity;
    fin >> numProducers >> numConsumers;
    fin >> itemsPerProducer >> itemsPerConsumer;

    std::cout << "=== PRODUCER-CONSUMER DEMO ===\n";
    std::cout << "Buffer capacity: " << capacity << "\n";
    std::cout << "Producers: " << numProducers << " (each produces " << itemsPerProducer << " items)\n";
    std::cout << "Consumers: " << numConsumers << " (each consumes " << itemsPerConsumer << " items)\n";
    std::cout << "Total production: " << numProducers * itemsPerProducer << "\n";
    std::cout << "Total consumption: " << numConsumers * itemsPerConsumer << "\n";
    std::cout << "\n=== EXECUTION ===\n";

    BoundedBuffer<int> buffer(capacity);

    std::vector<std::thread> producers;
    std::vector<std::thread> consumers;

    // Start producer threads
    for (int i = 0; i < numProducers; ++i) {
        producers.emplace_back(producerThread, std::ref(buffer), i, itemsPerProducer);
    }

    // Start consumer threads
    for (int i = 0; i < numConsumers; ++i) {
        consumers.emplace_back(consumerThread, std::ref(buffer), i, itemsPerConsumer);
    }

    // Wait for all threads to complete
    for (auto& t : producers) {
        t.join();
    }
    for (auto& t : consumers) {
        t.join();
    }

    std::cout << "\n=== FINAL STATISTICS ===\n";
    std::cout << "Total produced: " << buffer.getProducedCount() << "\n";
    std::cout << "Total consumed: " << buffer.getConsumedCount() << "\n";
    std::cout << "Buffer remaining: " << buffer.size() << "\n";

    return 0;
}
