#include "structures/btree.hpp"

#include <gtest/gtest.h>

#include <limits>
#include <optional>

TEST(BTreeTest,
     EmptyTreeHasNoKeys) {
    //Assign
    const query::BTree<2> values;

    //Assert
    EXPECT_EQ(values.query(-10, 10), 0u);
    EXPECT_EQ(values.count_less_than_elem(0), 0u);
    EXPECT_EQ(values.min_i(1u), std::nullopt);
}

TEST(BTreeTest,
     InsertIgnoresDuplicatesInLeafAndInternalNode) {
    //Assign
    query::BTree<2> values;
    values.insert(1);
    values.insert(2);
    values.insert(3);

    //Act
    values.insert(2);
    values.insert(3);

    //Assert
    EXPECT_EQ(values.query(1, 2), 1u);
    EXPECT_EQ(values.query(2, 3), 1u);
}

TEST(BTreeTest,
     HandlesExtremeIntegerKeys) {
    //Assign
    query::BTree<2> values;
    const int smallest = std::numeric_limits<int>::min();
    const int largest = std::numeric_limits<int>::max();
    values.insert(smallest);
    values.insert(0);
    values.insert(largest);

    //Assert
    EXPECT_EQ(values.query(smallest, -1), 0u);
    EXPECT_EQ(values.query(0, largest - 1), 0u);
    EXPECT_EQ(values.query(1, largest), 1u);
    EXPECT_EQ(values.query(0, 0), 0u);
    EXPECT_EQ(values.query(largest, smallest), 0u);
}

TEST(BTreeTest,
     OrderStatisticsRemainCorrectAfterCascadingSplits) {
    //Assign
    query::BTree<2> values;
    constexpr unsigned count = 15;

    //Act
    for (unsigned i = 1; i <= count; ++i)
        values.insert(static_cast<int>(i));

    //Assert
    for (unsigned i = 1; i <= count; ++i) {
        SCOPED_TRACE(i);
        const auto key = static_cast<int>(i);
        EXPECT_EQ(values.min_i(i), std::optional<int>{key});
        EXPECT_EQ(values.count_less_than_elem(key), i - 1);
    }
    EXPECT_EQ(values.min_i(0), std::nullopt);
    EXPECT_EQ(values.min_i(count + 1), std::nullopt);
}
