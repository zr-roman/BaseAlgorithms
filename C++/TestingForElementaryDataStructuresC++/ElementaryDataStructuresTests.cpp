#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>
#include <gtest/gtest.h>
#include "ElementaryDataStructuresC++/Stack.h"
#include "ElementaryDataStructuresC++/Queue.h"
#include "ElementaryDataStructuresC++/Lists.h"

template<class T> class StackTest : public ::testing::Test {};
using StackTypes = ::testing::Types<Stack_vector<int>, Stack_array<int>, Stack_list<int>, Stack_two_queues<int>>;
TYPED_TEST_SUITE(StackTest, StackTypes);

TYPED_TEST(StackTest, FollowsLifoAndPeekDoesNotRemove) {
    TypeParam stack;
    stack.Push(1); stack.Push(2); stack.Push(3);
    EXPECT_EQ(stack.Peek(), 3);
    EXPECT_EQ(stack.Peek(), 3);
    EXPECT_EQ(stack.Pop(), 3);
    EXPECT_EQ(stack.Pop(), 2);
    EXPECT_EQ(stack.Pop(), 1);
}
TYPED_TEST(StackTest, PushAfterPopUsesNewValue) {
    TypeParam stack;
    stack.Push(1); stack.Push(2);
    EXPECT_EQ(stack.Pop(), 2);
    stack.Push(3);
    EXPECT_EQ(stack.Pop(), 3);
    EXPECT_EQ(stack.Pop(), 1);
}
TEST(StackArray, RejectsOverflowAndCanReuseSpace) {
    Stack_array<int> stack;
    for (int i = 0; i < 10; ++i) stack.Push(i);
    EXPECT_THROW(stack.Push(10), std::runtime_error);
    EXPECT_EQ(stack.Pop(), 9);
    stack.Push(10);
    EXPECT_EQ(stack.Pop(), 10);
}
TEST(StackList, EmptyOperationsThrow) {
    Stack_list<int> stack;
    EXPECT_TRUE(stack.IsStackEmpty());
    EXPECT_THROW(stack.Pop(), std::runtime_error);
    EXPECT_THROW(stack.Peek(), std::runtime_error);
}
TEST(StackTwoQueues, EmptyOperationsThrow) {
    Stack_two_queues<int> stack;
    EXPECT_THROW(stack.Pop(), std::runtime_error);
    EXPECT_THROW(stack.Peek(), std::runtime_error);
}

template<class T> class QueueTest : public ::testing::Test {};
using QueueTypes = ::testing::Types<Queue_vector<int>, Queue_array<int>, Queue_list<int>, Queue_two_stacks<int>>;
TYPED_TEST_SUITE(QueueTest, QueueTypes);
TYPED_TEST(QueueTest, FollowsFifoWithInterleavedOperations) {
    TypeParam queue;
    queue.Enqueue(1); queue.Enqueue(2); queue.Enqueue(3);
    EXPECT_EQ(queue.Dequeue(), 1);
    queue.Enqueue(4);
    EXPECT_EQ(queue.Dequeue(), 2);
    EXPECT_EQ(queue.Dequeue(), 3);
    EXPECT_EQ(queue.Dequeue(), 4);
}
TYPED_TEST(QueueTest, CanEnqueueAfterBecomingEmpty) {
    TypeParam queue;
    queue.Enqueue(1);
    EXPECT_EQ(queue.Dequeue(), 1);
    queue.Enqueue(2);
    EXPECT_EQ(queue.Dequeue(), 2);
}
TEST(QueueArray, WrapsAroundAndRetainsFifoOrder) {
    Queue_array<int> queue;
    for (int i = 0; i < 10; ++i) queue.Enqueue(i);
    for (int i = 0; i < 5; ++i) EXPECT_EQ(queue.Dequeue(), i);
    for (int i = 10; i < 15; ++i) queue.Enqueue(i);
    for (int i = 5; i < 15; ++i) EXPECT_EQ(queue.Dequeue(), i);
}
TEST(QueueArray, OverflowPreservesContentsAndEmptyOperationsThrow) {
    Queue_array<int> queue;
    EXPECT_THROW(queue.Dequeue(), std::runtime_error);
    EXPECT_THROW(queue.Peek(), std::runtime_error);
    for (int i = 0; i < 10; ++i) queue.Enqueue(i);
    EXPECT_THROW(queue.Enqueue(10), std::runtime_error);
    EXPECT_EQ(queue.Peek(), 0);
    for (int i = 0; i < 5; ++i) EXPECT_EQ(queue.Dequeue(), i);
    for (int i = 10; i < 15; ++i) queue.Enqueue(i);
    EXPECT_THROW(queue.Enqueue(15), std::runtime_error);
    for (int i = 5; i < 15; ++i) EXPECT_EQ(queue.Dequeue(), i);
    EXPECT_THROW(queue.Dequeue(), std::runtime_error);
    queue.Enqueue(42);
    EXPECT_EQ(queue.Dequeue(), 42);
}
TEST(QueueList, EmptyOperationsThrow) {
    Queue_list<int> queue;
    EXPECT_THROW(queue.Dequeue(), std::runtime_error);
    EXPECT_THROW(queue.Peek(), std::runtime_error);
}

template<class T> class ListTest : public ::testing::Test {};
using ListTypes = ::testing::Types<List_three_arrays<int>, List_one_array<int>, List_one_array_sp<int>>;
TYPED_TEST_SUITE(ListTest, ListTypes);
TYPED_TEST(ListTest, DeleteMissingAndMiddleElement) {
    TypeParam list;
    EXPECT_EQ(list.Delete(99), "Not found");
    list.Insert(1); list.Insert(2); list.Insert(3);
    EXPECT_EQ(list.Delete(2), "Deleted successfully");
    EXPECT_EQ(list.Delete(2), "Not found");
    EXPECT_EQ(list.Delete(1), "Deleted successfully");
}
TYPED_TEST(ListTest, ReusesSlotAfterDeletingMiddle) {
    TypeParam list;
    list.Insert(1); list.Insert(2); list.Insert(3);
    EXPECT_EQ(list.Delete(2), "Deleted successfully");
    list.Insert(4);
    EXPECT_EQ(list.Delete(4), "Deleted successfully");
}
TEST(ThreeArrayList, SearchAndIterationPreserveInsertionOrder) {
    auto list = std::make_shared<List_three_arrays<int>>();
    list->Insert(1); list->Insert(2); list->Insert(3);
    EXPECT_EQ(list->Search(2).first, "Found!");
    EXPECT_EQ(list->Search(9).first, "Not Found!");
    List_three_arrays<int>::iterator it(list);
    std::vector<int> values;
    for (it.First(); !it.IsDone(); it.Next()) values.push_back(it.CurrentItem());
    EXPECT_EQ(values, (std::vector<int>{1, 2, 3}));
}
