#include <gtest/gtest.h>
#include "../include/memory_pool.h"
#include "../include/queue.h"
#include <string>
#include <algorithm>

TEST(MemoryPoolTest, BasicAllocation) {
    memory_pool pool(1024);
    
    void* ptr1 = pool.allocate(64, 1);
    EXPECT_NE(ptr1, nullptr);
    EXPECT_EQ(pool.active_count(), 1);
    
    pool.deallocate(ptr1, 64, 1);
    EXPECT_EQ(pool.active_count(), 0);
    EXPECT_EQ(pool.free_count(), 1);
}

TEST(MemoryPoolTest, MemoryReuse) {
    memory_pool pool(256);
    
    void* ptr1 = pool.allocate(64, 1);
    EXPECT_NE(ptr1, nullptr);
    
    pool.deallocate(ptr1, 64, 1);
    EXPECT_EQ(pool.active_count(), 0);
    EXPECT_EQ(pool.free_count(), 1);
    
    void* ptr2 = pool.allocate(64, 1);
    EXPECT_NE(ptr2, nullptr);
    
    EXPECT_EQ(pool.free_count(), 0);
}

TEST(MemoryPoolTest, OutOfMemory) {
    memory_pool pool(0);
    
    EXPECT_THROW(pool.allocate(1, 1), std::bad_alloc);
    EXPECT_EQ(pool.active_count(), 0);
}

TEST(MemoryPoolTest, DifferentSizes) {
    memory_pool pool(512);
    
    void* ptr1 = pool.allocate(32, 1);
    void* ptr2 = pool.allocate(64, 1);
    
    EXPECT_NE(ptr1, nullptr);
    EXPECT_NE(ptr2, nullptr);
    EXPECT_EQ(pool.active_count(), 2);
    
    pool.deallocate(ptr1, 32, 1);
    pool.deallocate(ptr2, 64, 1);
    
    EXPECT_EQ(pool.active_count(), 0);
    EXPECT_EQ(pool.free_count(), 2);
}

TEST(MemoryPoolTest, FreeListExpansion) {
    memory_pool pool(1024);
    
    void* pointers[10];
    for (int i = 0; i < 10; ++i) {
        pointers[i] = pool.allocate(16, 1);
        EXPECT_NE(pointers[i], nullptr);
    }
    
    for (int i = 0; i < 10; ++i) {
        pool.deallocate(pointers[i], 16, 1);
    }
    
    EXPECT_EQ(pool.active_count(), 0);
    EXPECT_EQ(pool.free_count(), 10);
}

TEST(QueueTest, BasicOperations) {
    memory_pool pool(1024);
    Queue<int> q(&pool);
    
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(q.size(), 0);
    
    q.push(1);
    q.push(2);
    q.push(3);
    
    EXPECT_FALSE(q.empty());
    EXPECT_EQ(q.size(), 3);
    EXPECT_EQ(q.front(), 1);
    EXPECT_EQ(q.back(), 3);
    
    q.pop();
    EXPECT_EQ(q.front(), 2);
    EXPECT_EQ(q.size(), 2);
}

TEST(QueueTest, Iterator) {
    memory_pool pool(1024);
    Queue<int> q(&pool);
    
    q.push(1);
    q.push(2);
    q.push(3);
    
    auto it = q.begin();
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 3);
    ++it;
    EXPECT_EQ(it, q.end());
}

TEST(QueueTest, RangeBasedFor) {
    memory_pool pool(1024);
    Queue<int> q(&pool);
    
    for (int i = 1; i <= 5; ++i) {
        q.push(i);
    }
    
    int sum = 0;
    for (const auto& item : q) {
        sum += item;
    }
    
    EXPECT_EQ(sum, 15);
}

TEST(QueueTest, ComplexType) {
    memory_pool pool(2048);
    Queue<std::string> q(&pool);
    
    q.push("hello");
    q.push("world");
    
    EXPECT_EQ(q.front(), "hello");
    EXPECT_EQ(q.back(), "world");
    
    auto it = q.begin();
    EXPECT_EQ(*it, "hello");
}

TEST(QueueTest, ForwardIterator) {
    memory_pool pool(1024);
    Queue<int> q(&pool);
    
    q.push(1);
    q.push(2);
    
    auto it1 = q.begin();
    auto it2 = it1;
    
    EXPECT_EQ(it1, it2);
    ++it1;
    EXPECT_NE(it1, it2);
}

TEST(QueueTest, MemoryUsage) {
    memory_pool pool(1024);
    
    size_t initial_active = pool.active_count();
    size_t initial_free = pool.free_count();
    
    {
        Queue<int> q(&pool);
        q.push(1);
        q.push(2);
        q.push(3);
        
        EXPECT_GT(pool.active_count(), initial_active);
    }
    
    EXPECT_EQ(pool.active_count(), initial_active);
    EXPECT_GT(pool.free_count(), initial_free);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}