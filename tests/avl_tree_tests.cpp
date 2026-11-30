#include "structures/avl_tree.hpp"

#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <optional>

TEST(AVLtreeTest,
     EmptyTreeHasNoKeys) {
    //Assign
    query::AVLtree values;

    //Assert
    EXPECT_EQ(values.query(-10, 10), 0u);
    EXPECT_EQ(values.count_less_than_elem(0), 0u);
    EXPECT_EQ(values.min_i(1u), std::nullopt);
}

TEST(AVLtreeTest,
     InsertKeepsKeysSortedAndUnique) {
    //Assign
    query::AVLtree values;

    //Act
    values.insert(5);
    values.insert(-1);
    values.insert(3);
    values.insert(5);

    //Assert
    EXPECT_EQ(values.min_i(0u), std::nullopt);
    EXPECT_EQ(values.min_i(1u), std::optional<int>{-1});
    EXPECT_EQ(values.min_i(2u), std::optional<int>{3});
    EXPECT_EQ(values.min_i(3u), std::optional<int>{5});
    EXPECT_EQ(values.min_i(4u), std::nullopt);
    EXPECT_EQ(values.min_i(std::numeric_limits<unsigned>::max()), std::nullopt);
}

TEST(AVLtreeTest,
     CountLessThanElemCountsOnlySmallerKeys) {
    //Assign
    query::AVLtree values;
    values.insert(20);
    values.insert(10);
    values.insert(30);
    values.insert(25);

    //Assert
    EXPECT_EQ(values.count_less_than_elem(10), 0u);
    EXPECT_EQ(values.count_less_than_elem(30), 3u);
    EXPECT_EQ(values.count_less_than_elem(27), 3u);
    EXPECT_EQ(values.count_less_than_elem(31), 4u);
}

TEST(AVLtreeTest,
     QueryHandlesInclusiveRightAndExclusiveLeftBounds) {
    //Assign
    query::AVLtree values;
    values.insert(10);
    values.insert(20);
    values.insert(30);

    //Assert
    EXPECT_EQ(values.query(10, 20), 1u);
    EXPECT_EQ(values.query(10, 19), 0u);
    EXPECT_EQ(values.query(19, 20), 1u);
    EXPECT_EQ(values.query(11, 29), 1u);
    EXPECT_EQ(values.query(20, 20), 0u);
    EXPECT_EQ(values.query(20, 10), 0u);
}

TEST(AVLtreeTest,
     HandlesExtremeIntegerKeys) {
    //Assign
    query::AVLtree values;
    const int smallest = std::numeric_limits<int>::min();
    const int largest = std::numeric_limits<int>::max();
    values.insert(smallest);
    values.insert(0);
    values.insert(largest - 1);

    //Act
    const unsigned count_before_insert = values.query(largest - 1, largest);
    values.insert(largest);

    //Assert
    EXPECT_EQ(count_before_insert, 0u);
    EXPECT_EQ(values.query(largest - 1, largest), 1u);
    EXPECT_EQ(values.query(smallest, largest), 3u);
    EXPECT_EQ(values.query(largest, largest), 0u);
    EXPECT_EQ(values.count_less_than_elem(smallest), 0u);
    EXPECT_EQ(values.count_less_than_elem(largest), 3u);
    EXPECT_EQ(values.min_i(1u), std::optional<int>{smallest});
    EXPECT_EQ(values.min_i(4u), std::optional<int>{largest});
}

TEST(AVLtreeTest,
     QueriesRemainCorrectAfterRotations) {
    //Assign
    const std::array orders{
        std::array{30, 20, 10},
        std::array{10, 20, 30},
        std::array{30, 10, 20},
        std::array{10, 30, 20},
    };

    for (const auto& order : orders) {
        SCOPED_TRACE(::testing::PrintToString(order));
        query::AVLtree values;

        //Act
        for (int key : order)
            values.insert(key);

        //Assert
        EXPECT_EQ(values.min_i(1u), std::optional<int>{10});
        EXPECT_EQ(values.min_i(2u), std::optional<int>{20});
        EXPECT_EQ(values.min_i(3u), std::optional<int>{30});
        EXPECT_EQ(values.count_less_than_elem(30), 2u);
        EXPECT_EQ(values.query(10, 30), 2u);
    }
}
