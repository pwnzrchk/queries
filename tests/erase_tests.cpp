#include "structures/avl_tree.hpp"
#include "structures/btree.hpp"
#include "structures/setwrap.hpp"
#include "structures/vector.hpp"

#include <gtest/gtest.h>

#include <limits>
#include <optional>

template <typename Structure>
class EraseTest : public testing::Test {};

using Structures = testing::Types<query::Vector, query::SetWrapper, query::AVLtree, query::BTree<>>;
TYPED_TEST_SUITE(EraseTest, Structures);

TYPED_TEST(EraseTest, MissingKeysLeaveNeighborsIntact) {
    //Assign
    TypeParam values;

    //Act
    values.erase(0);
    values.insert(-1);
    values.insert(1);
    values.erase(0);
    values.erase(2);

    //Assert
    EXPECT_EQ(values.min_i(1), -1);
    EXPECT_EQ(values.min_i(2), 1);
    EXPECT_EQ(values.min_i(3), std::nullopt);
}

TYPED_TEST(EraseTest, RepeatedEraseUpdatesRanksOnlyOnce) {
    //Assign
    TypeParam values;
    for (int key : {2, 1, 3})
        values.insert(key);

    //Act
    values.erase(2);
    values.erase(2);

    //Assert
    EXPECT_EQ(values.min_i(2), 3);
    EXPECT_EQ(values.count_less_than_elem(3), 1u);
    EXPECT_EQ(values.distance(1, 2), 0u);
    EXPECT_EQ(values.distance(2, 3), 1u);
}

TYPED_TEST(EraseTest, EraseExtremeKeysAndReuseEmptyStructure) {
    //Assign
    TypeParam values;
    const int low = std::numeric_limits<int>::min();
    const int high = std::numeric_limits<int>::max();
    values.insert(high);
    values.insert(low);

    //Act
    values.erase(high);
    EXPECT_EQ(values.min_i(1), low);
    EXPECT_EQ(values.distance(low, high), 0u);
    values.erase(low);
    EXPECT_EQ(values.min_i(1), std::nullopt);
    values.insert(high);

    //Assert
    EXPECT_EQ(values.min_i(1), high);
    EXPECT_EQ(values.distance(low, high), 1u);
}
