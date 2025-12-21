#include <gtest/gtest.h>
#include <string>
#include <stdexcept>

#include "heap.h"

TEST(Heap, EmptyHeap) {
    Heap<int, 5> heap;

    EXPECT_TRUE(heap.isEmpty());
    EXPECT_FALSE(heap.isFull());
    EXPECT_EQ(heap.size(), 0);
}

TEST(Heap, InsertAndGetMin) {
    Heap<int, 5> heap;

    heap.insert(10);
    EXPECT_EQ(heap.getMin(), 10);
    EXPECT_EQ(heap.size(), 1);

    heap.insert(5);
    EXPECT_EQ(heap.getMin(), 5);
    EXPECT_EQ(heap.size(), 2);

    heap.insert(15);
    EXPECT_EQ(heap.getMin(), 5);
    EXPECT_EQ(heap.size(), 3);

    heap.insert(3);
    EXPECT_EQ(heap.getMin(), 3);

    heap.insert(7);
    EXPECT_EQ(heap.getMin(), 3);
    EXPECT_EQ(heap.size(), 5);
    EXPECT_TRUE(heap.isFull());
}

TEST(Heap, ExtractMinAscendingOrder) {
    Heap<int, 6> heap;

    heap.insert(20);
    heap.insert(10);
    heap.insert(30);
    heap.insert(5);
    heap.insert(15);
    heap.insert(25);

    int prev = heap.extractMin();
    EXPECT_EQ(prev, 5);

    while (!heap.isEmpty()) {
        int current = heap.extractMin();
        EXPECT_GE(current, prev);
        prev = current;
    }

    EXPECT_TRUE(heap.isEmpty());
}

TEST(Heap, StringsAlphabetical) {
    Heap<std::string, 5> heap;

    heap.insert("zebra");
    heap.insert("apple");
    heap.insert("banana");
    heap.insert("cherry");
    heap.insert("date");

    EXPECT_EQ(heap.getMin(), "apple");
    EXPECT_EQ(heap.extractMin(), "apple");

    EXPECT_EQ(heap.getMin(), "banana");
    EXPECT_EQ(heap.extractMin(), "banana");

    EXPECT_EQ(heap.getMin(), "cherry");
    EXPECT_EQ(heap.extractMin(), "cherry");

    EXPECT_EQ(heap.getMin(), "date");
    EXPECT_EQ(heap.extractMin(), "date");

    EXPECT_EQ(heap.getMin(), "zebra");
    EXPECT_EQ(heap.extractMin(), "zebra");

    EXPECT_TRUE(heap.isEmpty());
}

TEST(Heap, Exceptions) {
    Heap<int, 2> smallHeap;
    smallHeap.insert(1);
    smallHeap.insert(2);
    EXPECT_THROW(smallHeap.insert(3), std::overflow_error);

    Heap<int, 3> emptyHeap;
    EXPECT_THROW(emptyHeap.extractMin(), std::underflow_error);

    Heap<int, 3> anotherEmptyHeap;
    EXPECT_THROW(anotherEmptyHeap.getMin(), std::underflow_error);
}

TEST(Heap, ComplexScenario) {
    Heap<int, 10> heap;

    heap.insert(50);
    heap.insert(20);
    heap.insert(80);

    EXPECT_EQ(heap.extractMin(), 20);
    EXPECT_EQ(heap.getMin(), 50);

    heap.insert(10);
    EXPECT_EQ(heap.getMin(), 10);

    heap.insert(30);
    heap.insert(40);

    EXPECT_EQ(heap.extractMin(), 10);
    EXPECT_EQ(heap.extractMin(), 30);
    EXPECT_EQ(heap.extractMin(), 40);
    EXPECT_EQ(heap.extractMin(), 50);
    EXPECT_EQ(heap.extractMin(), 80);

    EXPECT_TRUE(heap.isEmpty());
}

TEST(Heap, HeapPropertyVerification) {
    Heap<int, 7> heap;

    int values[] = {9, 4, 7, 1, 3, 6, 2};
    for (int v : values) heap.insert(v);

    int expected[] = {1, 2, 3, 4, 6, 7, 9};
    for (int i = 0; i < 7; i++) {
        EXPECT_EQ(heap.extractMin(), expected[i]);
    }
}

