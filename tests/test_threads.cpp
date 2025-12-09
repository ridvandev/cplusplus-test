#include <thread>

#include <gtest/gtest.h>

#include "thread_demo.h"

using namespace ThreadDemo;

// Test ThreadSafeQueue basic operations
TEST(ThreadSafeQueueTest, PushAndPop) {
    ThreadSafeQueue<int> queue;

    queue.push(1);
    queue.push(2);
    queue.push(3);

    int item = 0;
    EXPECT_TRUE(queue.pop(item));
    EXPECT_EQ(item, 1);

    EXPECT_TRUE(queue.pop(item));
    EXPECT_EQ(item, 2);

    EXPECT_TRUE(queue.pop(item));
    EXPECT_EQ(item, 3);
}

TEST(ThreadSafeQueueTest, ShutdownStopsWaiting) {
    ThreadSafeQueue<int> queue;

    // Start a thread that will wait on empty queue
    bool popResult = true;
    int item = 0;
    std::thread consumer([&queue, &popResult, &item]() { popResult = queue.pop(item); });

    // Give thread time to start waiting
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    // Shutdown should wake up the waiting thread
    queue.shutdown();
    consumer.join();

    EXPECT_FALSE(popResult);
}

TEST(ThreadSafeQueueTest, MultipleThreadsPushPop) {
    ThreadSafeQueue<int> queue;
    const int itemsPerThread = 100;
    const int producerCount = 3;

    std::vector<std::thread> producers;
    for (int i = 0; i < producerCount; ++i) {
        producers.emplace_back([&queue, i, itemsPerThread]() {
            for (int j = 0; j < itemsPerThread; ++j) {
                queue.push(i * 1000 + j);
            }
        });
    }

    for (auto& thread : producers) {
        thread.join();
    }

    // Pop all items
    int count = 0;
    int item = 0;
    std::thread consumer([&queue, &count, &item]() {
        while (count < producerCount * itemsPerThread && queue.pop(item)) {
            ++count;
        }
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    queue.shutdown();
    consumer.join();

    EXPECT_EQ(count, producerCount * itemsPerThread);
}

// Test SharedCounter
TEST(SharedCounterTest, SingleThreadIncrement) {
    SharedCounter counter;

    for (int i = 0; i < 100; ++i) {
        counter.increment();
    }

    EXPECT_EQ(counter.getCount(), 100);
}

TEST(SharedCounterTest, MultiThreadIncrement) {
    SharedCounter counter;
    const int threadCount = 10;
    const int incrementsPerThread = 1000;

    std::vector<std::thread> threads;
    for (int i = 0; i < threadCount; ++i) {
        threads.emplace_back([&counter, incrementsPerThread]() {
            for (int j = 0; j < incrementsPerThread; ++j) {
                counter.increment();
            }
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    EXPECT_EQ(counter.getCount(), threadCount * incrementsPerThread);
}

TEST(SharedCounterTest, InitialValueIsZero) {
    SharedCounter counter;
    EXPECT_EQ(counter.getCount(), 0);
}

// Test thread safety with string queue
TEST(ThreadSafeQueueTest, StringQueue) {
    ThreadSafeQueue<std::string> queue;

    queue.push("Hello");
    queue.push("World");

    std::string item;
    EXPECT_TRUE(queue.pop(item));
    EXPECT_EQ(item, "Hello");

    EXPECT_TRUE(queue.pop(item));
    EXPECT_EQ(item, "World");
}

// Test concurrent push operations
TEST(ThreadSafeQueueTest, ConcurrentPush) {
    ThreadSafeQueue<int> queue;
    const int threadCount = 5;
    const int itemsPerThread = 200;

    std::vector<std::thread> threads;
    for (int i = 0; i < threadCount; ++i) {
        threads.emplace_back([&queue, itemsPerThread]() {
            for (int j = 0; j < itemsPerThread; ++j) {
                queue.push(j);
            }
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    // Verify we can pop all items
    int count = 0;
    int item = 0;
    while (count < threadCount * itemsPerThread) {
        if (queue.pop(item)) {
            ++count;
        }
    }

    EXPECT_EQ(count, threadCount * itemsPerThread);
}

// Test SharedCounter thread safety
TEST(SharedCounterTest, StressTest) {
    SharedCounter counter;
    const int threadCount = 20;
    const int incrementsPerThread = 500;

    std::vector<std::thread> threads;
    for (int i = 0; i < threadCount; ++i) {
        threads.emplace_back([&counter, incrementsPerThread]() {
            for (int j = 0; j < incrementsPerThread; ++j) {
                counter.increment();
            }
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    EXPECT_EQ(counter.getCount(), threadCount * incrementsPerThread);
}
