#include "structures/avl_tree.hpp"

#include <gtest/gtest.h>

#include <initializer_list>
#include <array>
#include <limits>
#include <optional>
#include <utility>

TEST(AVLtreeTest,
     EmptyTreeHasNoKeys) {
    //Assign
    query::AVLtree values;

    //Assert
    EXPECT_EQ(values.distance(-10, 10), 0u);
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
    EXPECT_EQ(values.distance(10, 20), 1u);
    EXPECT_EQ(values.distance(10, 19), 0u);
    EXPECT_EQ(values.distance(19, 20), 1u);
    EXPECT_EQ(values.distance(11, 29), 1u);
    EXPECT_EQ(values.distance(20, 20), 0u);
    EXPECT_EQ(values.distance(20, 10), 0u);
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
    const unsigned count_before_insert = values.distance(largest - 1, largest);
    values.insert(largest);

    //Assert
    EXPECT_EQ(count_before_insert, 0u);
    EXPECT_EQ(values.distance(largest - 1, largest), 1u);
    EXPECT_EQ(values.distance(smallest, largest), 3u);
    EXPECT_EQ(values.distance(largest, largest), 0u);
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
        EXPECT_EQ(values.distance(10, 30), 2u);
    }
}

TEST(AVLtreeTest,
     RightRotationPreservesMiddleSubtree) {
    //Assign
    query::AVLtree values;
    for (int key : {40, 20, 50, 10, 30})
        values.insert(key);

    //Act
    values.insert(5);

    //Assert
    EXPECT_EQ(values.min_i(4), 30);
    EXPECT_EQ(values.count_less_than_elem(40), 4u);
    EXPECT_EQ(values.distance(20, 50), 3u);
}

TEST(AVLtreeTest,
     LeftRotationPreservesMiddleSubtree) {
    //Assign
    query::AVLtree values;
    for (int key : {20, 10, 40, 30, 50})
        values.insert(key);

    //Act
    values.insert(60);

    //Assert
    EXPECT_EQ(values.min_i(3), 30);
    EXPECT_EQ(values.count_less_than_elem(40), 3u);
    EXPECT_EQ(values.distance(10, 40), 3u);
}

TEST(AVLtreeTest,
     DuplicateInternalKeyPreservesBothSubtrees) {
    //Assign
    query::AVLtree values;
    for (int key : {40, 20, 60, 10, 30, 50, 70})
        values.insert(key);

    //Act
    values.insert(20);

    //Assert
    EXPECT_EQ(values.min_i(1), 10);
    EXPECT_EQ(values.min_i(3), 30);
    EXPECT_EQ(values.count_less_than_elem(40), 3u);
    EXPECT_EQ(values.min_i(8), std::nullopt);
}

TEST(AVLtreeTest,
     QueriesRemainCorrectAfterMoveAssignment) {
    //Assign
    query::AVLtree source;
    for (int key : {5, 1, 3})
        source.insert(key);
    query::AVLtree destination;
    destination.insert(99);

    //Act
    destination = std::move(source);
    source.insert(7);

    //Assert
    EXPECT_EQ(destination.min_i(2), 3);
    EXPECT_EQ(destination.distance(0, 100), 3u);
    EXPECT_EQ(source.distance(6, 7), 1u);
    EXPECT_EQ(destination.distance(6, 7), 0u);
}

TEST(AVLtreeTest,
     CopyConstructsAnEmptyTree) {
    //Assign
    const query::AVLtree source;

    //Act
    const query::AVLtree copy(source);

    //Assert
    EXPECT_EQ(copy.min_i(1), std::nullopt);
    EXPECT_EQ(copy.distance(-10, 10), 0u);
}

TEST(AVLtreeTest,
     CopyPreservesRanksAndAllowsIndependentInsertions) {
    //Assign
    query::AVLtree source;
    for (int key : {40, 20, 60, 10, 30, 50, 70})
        source.insert(key);

    //Act
    query::AVLtree copy(source);

    //Assert
    for (unsigned rank = 1; rank <= 7; ++rank) {
        SCOPED_TRACE(rank);
        const int key = static_cast<int>(10 * rank);
        ASSERT_EQ(copy.min_i(rank), key);
        EXPECT_EQ(copy.count_less_than_elem(key), rank - 1);
    }
    EXPECT_EQ(copy.min_i(8), std::nullopt);

    //Act
    source.insert(80);
    copy.insert(5);
    copy.insert(1);

    //Assert
    EXPECT_EQ(source.min_i(1), 10);
    EXPECT_EQ(source.min_i(8), 80);
    EXPECT_EQ(copy.min_i(1), 1);
    EXPECT_EQ(copy.min_i(2), 5);
    EXPECT_EQ(copy.min_i(9), 70);
    EXPECT_EQ(copy.min_i(10), std::nullopt);
    EXPECT_EQ(copy.distance(0, 80), 9u);
}

TEST(AVLtreeTest,
     CopyAssignmentReplacesKeysAndOutlivesSource) {
    //Assign
    query::AVLtree destination;
    for (int key : {90, 100, 110})
        destination.insert(key);
    {
        query::AVLtree source;
        for (int key : {0, -5, 5})
            source.insert(key);

        //Act
        auto& result = (destination = source);

        //Assert
        EXPECT_EQ(&result, &destination);
    }

    //Assert
    EXPECT_EQ(destination.min_i(1), -5);
    EXPECT_EQ(destination.min_i(2), 0);
    EXPECT_EQ(destination.min_i(3), 5);
    EXPECT_EQ(destination.min_i(4), std::nullopt);
    EXPECT_EQ(destination.distance(80, 110), 0u);
}

TEST(AVLtreeTest,
     CopyAssignmentFromEmptyTreeClearsDestination) {
    //Assign
    const query::AVLtree source;
    query::AVLtree destination;
    destination.insert(42);

    //Act
    destination = source;

    //Assert
    EXPECT_EQ(destination.min_i(1), std::nullopt);
    EXPECT_EQ(destination.count_less_than_elem(43), 0u);
}

TEST(AVLtreeTest,
     SelfCopyAssignmentPreservesKeys) {
    //Assign
    query::AVLtree values;
    for (int key : {2, 1, 3})
        values.insert(key);
    const auto& alias = values;

    //Act
    values = alias;

    //Assert
    EXPECT_EQ(values.min_i(1), 1);
    EXPECT_EQ(values.min_i(2), 2);
    EXPECT_EQ(values.min_i(3), 3);
    EXPECT_EQ(values.min_i(4), std::nullopt);
}

TEST(AVLtreeTest,
     CopyPreservesNodesWithOnlyOneChild) {
    //Assign
    query::AVLtree source;
    for (int key : {20, 10, 30, 5, 35})
        source.insert(key);

    //Act
    const query::AVLtree copy(source);

    //Assert
    EXPECT_EQ(copy.min_i(1), 5);
    EXPECT_EQ(copy.min_i(5), 35);
    EXPECT_EQ(copy.count_less_than_elem(20), 2u);
    EXPECT_EQ(copy.distance(20, 35), 2u);
}

TEST(AVLtreeTest,
     EraseRootPreservesSuccessorsRightChild) {
    //Assign
    query::AVLtree values;
    for (int key : {40, 20, 70, 10, 30, 50, 80, 60})
        values.insert(key);

    //Act
    values.erase(40);

    //Assert
    EXPECT_EQ(values.min_i(4), 50);
    EXPECT_EQ(values.min_i(5), 60);
    EXPECT_EQ(values.count_less_than_elem(70), 5u);
    EXPECT_EQ(values.distance(0, 80), 7u);
}

TEST(AVLtreeTest,
     ErasePreservesRanksAcrossSingleAndDoubleRotations) {
    //Assign
    const auto check = [](std::initializer_list<int> keys, int removed,
                          std::initializer_list<int> expected) {
        SCOPED_TRACE(::testing::PrintToString(keys));
        query::AVLtree values;
        for (int key : keys)
            values.insert(key);

        //Act
        values.erase(removed);

        //Assert
        unsigned rank = 0;
        for (int key : expected) {
            EXPECT_EQ(values.count_less_than_elem(key), rank);
            ++rank;
            EXPECT_EQ(values.min_i(rank), key);
        }
        EXPECT_EQ(values.min_i(rank + 1), std::nullopt);
    };

    check({4, 2, 5, 1, 3}, 5, {1, 2, 3, 4});
    check({2, 1, 4, 3, 5}, 1, {2, 3, 4, 5});
    check({4, 2, 5, 3}, 5, {2, 3, 4});
    check({2, 1, 4, 3}, 1, {2, 3, 4});
}
