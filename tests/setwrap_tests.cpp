#include "structures/setwrap.hpp"

#include <gtest/gtest.h>

#include <limits>
#include <optional>

TEST(SetWrapperTest,
     EmptySetHasNoKey) {
    //Assign
    query::SetWrapper values;

    //Assert
    EXPECT_EQ(values.distance(-10, 10), 0u);
    EXPECT_EQ(values.count_less_than_elem(0), 0u);
    EXPECT_EQ(values.min_i(1u), std::nullopt);
}

TEST(SetWrapperTest, InsertKeepsKeysSortedAndUnique) {
    //Assign
    query::SetWrapper values;

    //Act
    values.insert(5);
    values.insert(-1);
    values.insert(3);
    values.insert(5);

    //Assert
    EXPECT_EQ(values.min_i(1u), std::optional<int>{-1});
    EXPECT_EQ(values.min_i(2u), std::optional<int>{3});
    EXPECT_EQ(values.min_i(3u), std::optional<int>{5});
    EXPECT_EQ(values.min_i(4u), std::nullopt);
}

TEST(SetWrapperTest, QueryExcludesLeftAndIncludesRight) {
    //Assign
    query::SetWrapper values;

    //Act
    values.insert(2);
    values.insert(5);
    values.insert(8);
    values.insert(10);

    //Assert
    EXPECT_EQ(values.distance(2, 8), 2u);
    EXPECT_EQ(values.distance(5, 8), 1u);
}

TEST(SetWrapperTest, QueryHandlesMissingAndInvalidBounds) {
    //Assign
    query::SetWrapper values;
    values.insert(2);
    values.insert(5);
    values.insert(8);

    //Assert
    EXPECT_EQ(values.distance(3, 7), 1u);
    EXPECT_EQ(values.distance(-5, 1), 0u);
    EXPECT_EQ(values.distance(9, 12), 0u);
    EXPECT_EQ(values.distance(-5, 10), 3u);
    EXPECT_EQ(values.distance(2, 2), 0u);
    EXPECT_EQ(values.distance(8, 2), 0u);
}

TEST(SetWrapperTest, MinIRejectsInvalidIndices) {
    //Assign
    query::SetWrapper values;
    values.insert(5);

    //Assert
    EXPECT_EQ(values.min_i(0u), std::nullopt);
    EXPECT_EQ(values.min_i(1u), std::optional<int>{5});
    EXPECT_EQ(values.min_i(2u), std::nullopt);
    EXPECT_EQ(values.min_i(std::numeric_limits<unsigned>::max()), std::nullopt);
}

TEST(SetWrapperTest, CountLessThanElemCountsOnlySmallerKeys) {
    //Assign
    query::SetWrapper values;
    values.insert(3);
    values.insert(5);
    values.insert(8);

    //Assert
    EXPECT_EQ(values.count_less_than_elem(2), 0u);
    EXPECT_EQ(values.count_less_than_elem(3), 0u);
    EXPECT_EQ(values.count_less_than_elem(4), 1u);
    EXPECT_EQ(values.count_less_than_elem(5), 1u);
    EXPECT_EQ(values.count_less_than_elem(8), 2u);
    EXPECT_EQ(values.count_less_than_elem(9), 3u);
}

TEST(SetWrapperTest, HandlesExtremeIntegerKeys) {
    //Assign
    query::SetWrapper values;
    const int smallest = std::numeric_limits<int>::min();
    const int largest = std::numeric_limits<int>::max();

    //Act
    values.insert(largest);
    values.insert(smallest);
    values.insert(0);

    //Assert
    EXPECT_EQ(values.distance(smallest, largest), 2u);
    EXPECT_EQ(values.count_less_than_elem(smallest), 0u);
    EXPECT_EQ(values.count_less_than_elem(largest), 2u);
    EXPECT_EQ(values.min_i(1u), std::optional<int>{smallest});
    EXPECT_EQ(values.min_i(3u), std::optional<int>{largest});
}

