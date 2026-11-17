#include "../include/structures/vector.hpp"

#include <gtest/gtest.h>

#include <limits>
#include <optional>

TEST(VectorTest,
     EmptySetHasNoKeys) {
    //Assign
    vector::Vector values;

    //Assert
    EXPECT_EQ(values.query(-10, 10), 0);
    EXPECT_EQ(values.n_less_than_x(0), 0);
    EXPECT_EQ(values.min_i(1), std::nullopt);
}

TEST(VectorTest,
     InsertKeepsKeysSortedAndUnique) {
    //Assign
    vector::Vector values;

    //Act
    values.insert(5);
    values.insert(-1);
    values.insert(3);
    values.insert(5);

    //Assert
    EXPECT_EQ(values.min_i(1), std::optional<int>{-1});
    EXPECT_EQ(values.min_i(2), std::optional<int>{3});
    EXPECT_EQ(values.min_i(3), std::optional<int>{5});
    EXPECT_EQ(values.min_i(4), std::nullopt);
}

TEST(VectorTest,
     QueryExcludesLeftAndIncludesRight) {
    //Assign
    vector::Vector values;
    values.insert(2);
    values.insert(5);
    values.insert(8);

    //Act
    const int count = values.query(2, 8);

    //Assert
    EXPECT_EQ(count, 2);
}

TEST(VectorTest,
     QueryHandlesMissingAndInvalidBounds) {
    //Assign
    vector::Vector values;
    values.insert(2);
    values.insert(5);
    values.insert(8);

    //Assert
    EXPECT_EQ(values.query(3, 7), 1);
    EXPECT_EQ(values.query(-5, 1), 0);
    EXPECT_EQ(values.query(9, 12), 0);
    EXPECT_EQ(values.query(-5, 10), 3);
    EXPECT_EQ(values.query(2, 2), 0);
    EXPECT_EQ(values.query(8, 2), 0);
}

TEST(VectorTest,
     MinIRejectsInvalidIndices) {
    //Assign
    vector::Vector values;
    values.insert(5);

    //Assert
    EXPECT_EQ(values.min_i(-1), std::nullopt);
    EXPECT_EQ(values.min_i(0), std::nullopt);
    EXPECT_EQ(values.min_i(1), std::optional<int>{5});
    EXPECT_EQ(values.min_i(2), std::nullopt);
}

TEST(VectorTest,
     NLessThanXCountsOnlySmallerKeys) {
    //Assign
    vector::Vector values;
    values.insert(3);
    values.insert(5);
    values.insert(8);

    //Assert
    EXPECT_EQ(values.n_less_than_x(2), 0);
    EXPECT_EQ(values.n_less_than_x(3), 0);
    EXPECT_EQ(values.n_less_than_x(4), 1);
    EXPECT_EQ(values.n_less_than_x(5), 1);
    EXPECT_EQ(values.n_less_than_x(8), 2);
    EXPECT_EQ(values.n_less_than_x(9), 3);
}

TEST(VectorTest,
     HandlesExtremeIntegerKeys) {
    //Assign
    vector::Vector values;
    const int smallest = std::numeric_limits<int>::min();
    const int largest = std::numeric_limits<int>::max();

    //Act
    values.insert(largest);
    values.insert(smallest);
    values.insert(0);

    //Assert
    EXPECT_EQ(values.query(smallest, largest), 2);
    EXPECT_EQ(values.n_less_than_x(smallest), 0);
    EXPECT_EQ(values.n_less_than_x(largest), 2);
    EXPECT_EQ(values.min_i(1), std::optional<int>{smallest});
    EXPECT_EQ(values.min_i(3), std::optional<int>{largest});
}

