#include <iostream>
#include <memory>
#include <climits>
#include <limits>
#include <stdexcept>
#include <gtest/gtest.h>
#include "DynamicProgrammingC++/FibonacciNumbers.h"
#include "DynamicProgrammingC++/Knapsack.h"
#include "DynamicProgrammingC++/LongestCommonSubsequence.h"
#include "DynamicProgrammingC++/MatrixChainMultiplication.h"
#include "DynamicProgrammingC++/UniquePaths.h"

TEST(Fibonacci, NormalValues) {
    EXPECT_EQ(FibNaive(8), 13);
    EXPECT_EQ(FibMemoizedRecursive(8), 13);
    EXPECT_EQ(FibMemoizedIterative(8), 13);
}
TEST(Fibonacci, InvalidAndOverflow) {
    for (auto fib : {FibNaive, FibMemoizedRecursive, FibMemoizedIterative}) {
        EXPECT_EQ(fib(1), 0);
        EXPECT_EQ(fib(2), 1);
        EXPECT_THROW(fib(0), std::invalid_argument);
        EXPECT_THROW(fib(-1), std::invalid_argument);
        EXPECT_THROW(fib(48), std::overflow_error);
    }
    EXPECT_EQ(FibMemoizedRecursive(47), 1836311903);
    EXPECT_EQ(FibMemoizedIterative(47), 1836311903);
}
TEST(Paths, Square) { EXPECT_EQ(UniquePaths(4, 4), 20u); }
TEST(Paths, Rectangular) {
    EXPECT_EQ(UniquePaths(2, 4), 4u);
    EXPECT_EQ(UniquePaths(4, 2), 4u);
}
TEST(Paths, BoundariesAndOverflow) {
    EXPECT_EQ(UniquePaths(0, 4), 0u);
    EXPECT_EQ(UniquePaths(4, -1), 0u);
    EXPECT_EQ(UniquePaths(1, 100), 1u);
    EXPECT_EQ(UniquePaths(100, 1), 1u);
    EXPECT_EQ(UniquePaths(34, 34), 7219428434016265740ULL);
    EXPECT_THROW(UniquePaths(35, 35), std::overflow_error);
}
TEST(Knapsack, ZeroCapacityAndZeroWeight) {
    std::vector<Item> items{{10, 0}};
    auto result = Knapsack(items, 0);
    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result[0].value, 10u);
}
TEST(Knapsack, ZeroWeightItemsAndFullCapacity) {
    std::vector<Item> items{{5, 0}, {7, 2}, {3, 0}, {6, 2}};
    auto result = Knapsack(items, 2);
    size_t value = 0, weight = 0;
    for (const auto& item : result) {
        value += item.value;
        weight += item.weight;
    }
    EXPECT_EQ(result.size(), 3u);
    EXPECT_EQ(value, 15u);
    EXPECT_EQ(weight, 2u);
}
TEST(Lcs, EmptyAndMultipleAnswers) {
    EXPECT_EQ(LongestCommonSubsequence("", "abc"), "");
    auto answer = LongestCommonSubsequence("ab", "ba");
    EXPECT_TRUE(answer == "a" || answer == "b");
}
TEST(MatrixChain, EdgeCases) {
    std::vector<size_t> empty;
    EXPECT_THROW(MatrixChainOrder(empty), std::invalid_argument);
    EXPECT_THROW(MatrixChainOrder(std::vector<size_t>{10}), std::invalid_argument);
    EXPECT_THROW(MatrixChainOrder((std::vector<size_t>{10, 0})), std::invalid_argument);
    std::vector<size_t> one{10, 20};
    EXPECT_EQ(MatrixChainOrder(one)->arr_m[0][0], 0u);
    if (sizeof(size_t) >= 8) {
        std::vector<size_t> large{2000, 2000, 2000};
        EXPECT_EQ(MatrixChainOrder(large)->arr_m[0][1], 8000000000ULL);
    }
}
TEST(MatrixChain, TextbookExample) {
    const auto result = MatrixChainOrder({30, 35, 15, 5, 10, 20, 25});
    EXPECT_EQ(result->arr_m[0][5], 15125u);
    EXPECT_EQ(result->arr_m[0][2], 7875u);
    EXPECT_EQ(result->arr_s[0][5], 2u);
}
TEST(MatrixChain, OverflowAndAlternativeOrder) {
    const size_t max = std::numeric_limits<size_t>::max();
    EXPECT_THROW(MatrixChainOrder((std::vector<size_t>{max, 2, 2})), std::overflow_error);
    EXPECT_THROW(MatrixChainOrder((std::vector<size_t>{1, max, 1, 1})), std::overflow_error);
    const auto result = MatrixChainOrder({1, 2, 1, max / 2});
    EXPECT_EQ(result->arr_m[0][2], max / 2 + 2);
    EXPECT_EQ(result->arr_s[0][2], 1u);
    EXPECT_EQ(MatrixChainOrder((std::vector<size_t>{1, 1, max}))->arr_m[0][1], max);
}
