#include "thread_demo.h"

#include <chrono>
#include <iostream>
#include <numeric>
#include <thread>

namespace ThreadDemo {

// ThreadSafeQueue implementation
template <typename T>
void ThreadSafeQueue<T>::push(T item) {
    std::lock_guard<std::mutex> lock(mutex_);
    queue_.push(std::move(item));
    condVar_.notify_one();
}

template <typename T>
bool ThreadSafeQueue<T>::pop(T& item) {
    std::unique_lock<std::mutex> lock(mutex_);
    condVar_.wait(lock, [this] { return !queue_.empty() || isShuttingDown_; });

    if (isShuttingDown_ && queue_.empty()) {
        return false;
    }

    item = std::move(queue_.front());
    queue_.pop();
    return true;
}

template <typename T>
void ThreadSafeQueue<T>::shutdown() {
    std::lock_guard<std::mutex> lock(mutex_);
    isShuttingDown_ = true;
    condVar_.notify_all();
}

// Explicit template instantiations
template class ThreadSafeQueue<int>;
template class ThreadSafeQueue<std::string>;

// SharedCounter implementation
void SharedCounter::increment() {
    std::lock_guard<std::mutex> lock(mutex_);
    ++count_;
}

int SharedCounter::getCount() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return count_;
}

// Producer function for producer-consumer demo
void producer(ThreadSafeQueue<int>& queue, int id, int itemCount) {
    for (int i = 0; i < itemCount; ++i) {
        int value = id * 100 + i;
        queue.push(value);
        std::cout << "Producer " << id << " produced: " << value << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    std::cout << "Producer " << id << " finished" << std::endl;
}

// Consumer function for producer-consumer demo
void consumer(ThreadSafeQueue<int>& queue, int id) {
    int item = 0;
    while (queue.pop(item)) {
        std::cout << "  Consumer " << id << " consumed: " << item << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
    }
    std::cout << "  Consumer " << id << " finished" << std::endl;
}

void demonstrateProducerConsumer() {
    std::cout << "\n=== Producer-Consumer Pattern Demo ===" << std::endl;
    std::cout << "Demonstrating thread-safe queue with condition variables\n" << std::endl;

    ThreadSafeQueue<int> queue;
    std::vector<std::thread> threads;

    // Create 2 producers
    const int itemsPerProducer = 5;
    for (int i = 0; i < 2; ++i) {
        threads.emplace_back(producer, std::ref(queue), i + 1, itemsPerProducer);
    }

    // Create 3 consumers
    for (int i = 0; i < 3; ++i) {
        threads.emplace_back(consumer, std::ref(queue), i + 1);
    }

    // Wait for producers to finish
    for (size_t i = 0; i < 2; ++i) {
        threads[i].join();
    }

    // Signal consumers to stop after producers are done
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    queue.shutdown();

    // Wait for consumers to finish
    for (size_t i = 2; i < threads.size(); ++i) {
        threads[i].join();
    }

    std::cout << "\nProducer-Consumer demo completed!" << std::endl;
}

// Worker function for shared counter demo
void incrementCounter(SharedCounter& counter, int iterations) {
    for (int i = 0; i < iterations; ++i) {
        counter.increment();
        std::this_thread::sleep_for(std::chrono::microseconds(1));
    }
}

void demonstrateSharedCounter() {
    std::cout << "\n=== Shared Counter Demo ===" << std::endl;
    std::cout << "Multiple threads incrementing a shared counter\n" << std::endl;

    SharedCounter counter;
    std::vector<std::thread> threads;

    const int threadCount = 5;
    const int incrementsPerThread = 1000;

    std::cout << "Starting " << threadCount << " threads, each incrementing " << incrementsPerThread
              << " times..." << std::endl;

    // Create threads
    for (int i = 0; i < threadCount; ++i) {
        threads.emplace_back(incrementCounter, std::ref(counter), incrementsPerThread);
    }

    // Wait for all threads to complete
    for (auto& thread : threads) {
        thread.join();
    }

    int finalCount = counter.getCount();
    int expectedCount = threadCount * incrementsPerThread;

    std::cout << "Final counter value: " << finalCount << std::endl;
    std::cout << "Expected value: " << expectedCount << std::endl;
    std::cout << "Result: " << (finalCount == expectedCount ? "✓ CORRECT" : "✗ INCORRECT")
              << std::endl;
}

// Parallel sum computation
void partialSum(const std::vector<int>& data, size_t start, size_t end, long long& result,
                std::mutex& resultMutex) {
    long long localSum = 0;
    for (size_t i = start; i < end; ++i) {
        localSum += data[i];
    }

    std::lock_guard<std::mutex> lock(resultMutex);
    result += localSum;
}

void demonstrateParallelComputation() {
    std::cout << "\n=== Parallel Computation Demo ===" << std::endl;
    std::cout << "Computing sum of large array using multiple threads\n" << std::endl;

    // Create a large vector
    const size_t dataSize = 10000000;
    std::vector<int> data(dataSize);
    for (size_t i = 0; i < dataSize; ++i) {
        data[i] = static_cast<int>(i % 100);
    }

    // Single-threaded computation
    auto start = std::chrono::high_resolution_clock::now();
    long long singleThreadSum = std::accumulate(data.begin(), data.end(), 0LL);
    auto end = std::chrono::high_resolution_clock::now();
    auto singleThreadTime = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    // Multi-threaded computation
    const int threadCount = 4;
    std::vector<std::thread> threads;
    long long multiThreadSum = 0;
    std::mutex resultMutex;

    start = std::chrono::high_resolution_clock::now();

    size_t chunkSize = dataSize / threadCount;
    for (int i = 0; i < threadCount; ++i) {
        size_t startIdx = i * chunkSize;
        size_t endIdx = (i == threadCount - 1) ? dataSize : (i + 1) * chunkSize;
        threads.emplace_back(partialSum, std::cref(data), startIdx, endIdx,
                             std::ref(multiThreadSum), std::ref(resultMutex));
    }

    for (auto& thread : threads) {
        thread.join();
    }

    end = std::chrono::high_resolution_clock::now();
    auto multiThreadTime = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "Array size: " << dataSize << " elements" << std::endl;
    std::cout << "Single-threaded sum: " << singleThreadSum << " (took " << singleThreadTime.count()
              << "ms)" << std::endl;
    std::cout << "Multi-threaded sum:  " << multiThreadSum << " (took " << multiThreadTime.count()
              << "ms, using " << threadCount << " threads)" << std::endl;
    std::cout << "Result: " << (singleThreadSum == multiThreadSum ? "✓ CORRECT" : "✗ INCORRECT")
              << std::endl;

    if (singleThreadTime.count() > 0) {
        double speedup = static_cast<double>(singleThreadTime.count()) / multiThreadTime.count();
        std::cout << "Speedup: " << speedup << "x" << std::endl;
    }
}

void runAll() {
    std::cout << "\n╔════════════════════════════════════════╗" << std::endl;
    std::cout << "║   C++ Multithreading Demonstrations    ║" << std::endl;
    std::cout << "╚════════════════════════════════════════╝" << std::endl;

    demonstrateProducerConsumer();
    demonstrateSharedCounter();
    demonstrateParallelComputation();

    std::cout << "\n=== All threading demos completed! ===" << std::endl;
}

}  // namespace ThreadDemo
