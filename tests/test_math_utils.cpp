#include <vector>

#include <gtest/gtest.h>

#include "math_utils.h"

// ============================================
// Tests for add() function
// ============================================

TEST(MathUtilsTest, AddPositiveNumbers) {
    EXPECT_EQ(add(2, 3), 5);
    EXPECT_EQ(add(10, 20), 30);
}

TEST(MathUtilsTest, AddNegativeNumbers) {
    EXPECT_EQ(add(-5, -3), -8);
    EXPECT_EQ(add(-10, 5), -5);
}

TEST(MathUtilsTest, AddZero) {
    EXPECT_EQ(add(0, 0), 0);
    EXPECT_EQ(add(5, 0), 5);
    EXPECT_EQ(add(0, 5), 5);
}

// ============================================
// Tests for calculateAverage() function
// ============================================

TEST(MathUtilsTest, CalculateAverageNormalCase) {
    std::vector<int> numbers = {10, 20, 30};
    EXPECT_DOUBLE_EQ(calculateAverage(numbers), 20.0);
}

TEST(MathUtilsTest, CalculateAverageSingleElement) {
    std::vector<int> numbers = {42};
    EXPECT_DOUBLE_EQ(calculateAverage(numbers), 42.0);
}

TEST(MathUtilsTest, CalculateAverageEmptyVector) {
    std::vector<int> numbers;
    EXPECT_DOUBLE_EQ(calculateAverage(numbers), 0.0);
}

TEST(MathUtilsTest, CalculateAverageNegativeNumbers) {
    std::vector<int> numbers = {-10, -20, -30};
    EXPECT_DOUBLE_EQ(calculateAverage(numbers), -20.0);
}

TEST(MathUtilsTest, CalculateAverageMixedNumbers) {
    std::vector<int> numbers = {-10, 0, 10};
    EXPECT_DOUBLE_EQ(calculateAverage(numbers), 0.0);
}

TEST(MathUtilsTest, CalculateAverageLargeVector) {
    std::vector<int> numbers = {5, 10, 15, 20, 25};
    EXPECT_DOUBLE_EQ(calculateAverage(numbers), 15.0);
}

// ============================================
// Edge cases and boundary tests
// ============================================

TEST(MathUtilsTest, AddLargeNumbers) {
    EXPECT_EQ(add(1000000, 2000000), 3000000);
}

TEST(MathUtilsTest, CalculateAverageAllSameValues) {
    std::vector<int> numbers = {7, 7, 7, 7, 7};
    EXPECT_DOUBLE_EQ(calculateAverage(numbers), 7.0);
}
