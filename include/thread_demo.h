#ifndef THREAD_DEMO_H
#define THREAD_DEMO_H

#include <condition_variable>
#include <mutex>
#include <queue>
#include <string>
#include <vector>

namespace ThreadDemo {

/**
 * @brief Thread-safe queue for producer-consumer pattern
 *
 * Demonstrates mutex locks and condition variables for synchronization
 */
template <typename T>
class ThreadSafeQueue {
   public:
    /**
     * @brief Add an item to the queue
     * @param item The item to add
     */
    void push(T item);

    /**
     * @brief Remove and return an item from the queue
     * @param item Reference to store the popped item
     * @return true if item was popped, false if queue is shutting down
     */
    bool pop(T& item);

    /**
     * @brief Signal all waiting threads to stop
     */
    void shutdown();

   private:
    std::queue<T> queue_;
    std::mutex mutex_;
    std::condition_variable condVar_;
    bool isShuttingDown_ = false;
};

/**
 * @brief Shared counter with mutex protection
 *
 * Demonstrates basic mutex locking for thread-safe operations
 */
class SharedCounter {
   public:
    SharedCounter() : count_(0) {}

    /**
     * @brief Increment the counter in a thread-safe manner
     */
    void increment();

    /**
     * @brief Get the current count
     * @return Current counter value
     */
    int getCount() const;

   private:
    mutable std::mutex mutex_;
    int count_;
};

/**
 * @brief Demonstrates producer-consumer pattern with multiple threads
 */
void demonstrateProducerConsumer();

/**
 * @brief Demonstrates multiple threads incrementing a shared counter
 */
void demonstrateSharedCounter();

/**
 * @brief Demonstrates parallel computation using multiple threads
 */
void demonstrateParallelComputation();

/**
 * @brief Run all threading demonstrations
 */
void runAll();

}  // namespace ThreadDemo

#endif  // THREAD_DEMO_H
