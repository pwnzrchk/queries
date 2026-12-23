#include "structures/btree.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <limits>
#include <optional>
#include <vector>

TEST(BTreeTest,
     EmptyTreeHasNoKeys) {
    //Assign
    const query::BTree<2> values;

    //Assert
    EXPECT_EQ(values.distance(-10, 10), 0u);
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
    EXPECT_EQ(values.distance(1, 2), 1u);
    EXPECT_EQ(values.distance(2, 3), 1u);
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
    EXPECT_EQ(values.distance(smallest, -1), 0u);
    EXPECT_EQ(values.distance(0, largest - 1), 0u);
    EXPECT_EQ(values.distance(1, largest), 1u);
    EXPECT_EQ(values.distance(0, 0), 0u);
    EXPECT_EQ(values.distance(largest, smallest), 0u);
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

TEST(BTreeTest,
     InsertShiftsKeysInsideNonfullLeaf) {
    //Assign
    query::BTree<> values;
    values.insert(10);
    values.insert(40);

    //Act
    values.insert(20);

    //Assert
    EXPECT_EQ(values.min_i(2), 20);
    EXPECT_EQ(values.min_i(3), 40);
    EXPECT_EQ(values.distance(19, 39), 1u);
}

TEST(BTreeTest,
     SplittingLeftChildPreservesItsRightSibling) {
    //Assign
    query::BTree<2> values;
    for (int key : {30, 40, 50, 20})
        values.insert(key);

    //Act
    values.insert(10);

    //Assert
    for (unsigned rank = 1; rank <= 5; ++rank)
        EXPECT_EQ(values.min_i(rank), static_cast<int>(10 * rank));
    EXPECT_EQ(values.count_less_than_elem(45), 4u);
}

TEST(BTreeTest,
     OddNodeCapacityPreservesAllKeysAcrossInternalSplits) {
    //Assign
    query::BTree<3> values;

    //Act
    for (int key = 24; key >= 1; --key)
        values.insert(key);

    //Assert
    for (unsigned rank = 1; rank <= 24; ++rank) {
        SCOPED_TRACE(rank);
        EXPECT_EQ(values.min_i(rank), static_cast<int>(rank));
        EXPECT_EQ(values.count_less_than_elem(static_cast<int>(rank)), rank - 1);
    }
    EXPECT_EQ(values.distance(4, 20), 16u);
}

TEST(BTreeTest,
     MixedInsertionsMatchSortedKeysAtEveryStep) {
    //Assign
    query::BTree<4> values;
    std::vector<int> expected;

    //Act
    // Multiplication by 37 permutes the 127 positions, filling different leaves.
    for (int i = 0; i < 127; ++i) {
        const int key = 2 * ((37 * i) % 127);
        values.insert(key);
        expected.insert(std::lower_bound(expected.begin(), expected.end(), key), key);

        //Assert
        for (unsigned index = 0; index < expected.size(); ++index) {
            const int stored = expected[index];
            ASSERT_EQ(values.min_i(index + 1), stored) << "insertion " << i;
            ASSERT_EQ(values.count_less_than_elem(stored + 1), index + 1) << "key " << stored;
        }
        ASSERT_EQ(values.distance(key - 1, key + 1), 1u);
    }
}

TEST(BTreeTest,
     MinIRejectsRanksBeyondRightmostChild) {
    //Assign
    query::BTree<2> values;
    for (int key : {1, 2, 3, 4})
        values.insert(key);

    //Act
    const auto last = values.min_i(4);
    const auto missing = values.min_i(std::numeric_limits<unsigned>::max());

    //Assert
    EXPECT_EQ(last, 4);
    EXPECT_EQ(missing, std::nullopt);
}

TEST(BTreeTest,
     CopyConstructsAnEmptyTree) {
    //Assign
    const query::BTree<2> source;

    //Act
    const query::BTree<2> copy(source);

    //Assert
    EXPECT_EQ(copy.min_i(1), std::nullopt);
    EXPECT_EQ(copy.distance(-10, 10), 0u);
}

TEST(BTreeTest,
     CopyPreservesRanksAndAllowsIndependentInsertions) {
    //Assign
    query::BTree<2> source;
    for (int key = 10; key <= 150; key += 10)
        source.insert(key);

    //Act
    query::BTree<2> copy(source);

    //Assert
    for (unsigned rank = 1; rank <= 15; ++rank) {
        SCOPED_TRACE(rank);
        const int key = static_cast<int>(10 * rank);
        ASSERT_EQ(copy.min_i(rank), key);
        EXPECT_EQ(copy.count_less_than_elem(key), rank - 1);
    }
    EXPECT_EQ(copy.min_i(16), std::nullopt);

    //Act
    source.insert(160);
    copy.insert(5);
    copy.insert(1);

    //Assert
    EXPECT_EQ(source.min_i(1), 10);
    EXPECT_EQ(source.min_i(16), 160);
    EXPECT_EQ(copy.min_i(1), 1);
    EXPECT_EQ(copy.min_i(2), 5);
    EXPECT_EQ(copy.min_i(17), 150);
    EXPECT_EQ(copy.min_i(18), std::nullopt);
    EXPECT_EQ(copy.distance(0, 160), 17u);
}

TEST(BTreeTest,
     CopyAssignmentReplacesKeysAndOutlivesSource) {
    //Assign
    query::BTree<2> destination;
    for (int key : {90, 100, 110})
        destination.insert(key);
    {
        query::BTree<2> source;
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

TEST(BTreeTest,
     CopyAssignmentFromEmptyTreeClearsDestination) {
    //Assign
    const query::BTree<2> source;
    query::BTree<2> destination;
    destination.insert(42);

    //Act
    destination = source;

    //Assert
    EXPECT_EQ(destination.min_i(1), std::nullopt);
    EXPECT_EQ(destination.count_less_than_elem(43), 0u);
}

TEST(BTreeTest,
     SelfCopyAssignmentPreservesKeys) {
    //Assign
    query::BTree<2> values;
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

TEST(BTreeTest,
     CopyWithDefaultCapacityPreservesWideNodes) {
    //Assign
    query::BTree<> source;
    constexpr unsigned key_count = 100;
    for (unsigned rank = 1; rank <= key_count; ++rank)
        source.insert(static_cast<int>(rank));

    //Act
    const query::BTree<> copy(source);

    //Assert
    for (unsigned rank = 1; rank <= key_count; ++rank) {
        SCOPED_TRACE(rank);
        const int key = static_cast<int>(rank);
        ASSERT_EQ(copy.min_i(rank), key);
        EXPECT_EQ(copy.count_less_than_elem(key), rank - 1);
    }
    EXPECT_EQ(copy.min_i(key_count + 1), std::nullopt);
}

TEST(BTreeTest,
     EraseBorrowsFromLeftSibling) {
    //Assign
    query::BTree<2> values;
    for (int key : {2, 3, 4, 1})
        values.insert(key);

    //Act
    values.erase(4);

    //Assert
    EXPECT_EQ(values.min_i(1), 1);
    EXPECT_EQ(values.min_i(2), 2);
    EXPECT_EQ(values.min_i(3), 3);
    EXPECT_EQ(values.count_less_than_elem(4), 3u);
}

TEST(BTreeTest,
     EraseBorrowsFromRightSibling) {
    //Assign
    query::BTree<2> values;
    for (int key : {1, 2, 3, 4})
        values.insert(key);

    //Act
    values.erase(1);

    //Assert
    EXPECT_EQ(values.min_i(1), 2);
    EXPECT_EQ(values.min_i(2), 3);
    EXPECT_EQ(values.min_i(3), 4);
    EXPECT_EQ(values.distance(1, 4), 3u);
}

TEST(BTreeTest,
     EraseInternalKeyMergesLevelsAndAllowsNewSplits) {
    //Assign
    query::BTree<2> values;
    for (int key = 1; key <= 7; ++key)
        values.insert(key);

    //Act
    values.erase(4);
    values.erase(4);
    values.erase(0);

    //Assert
    EXPECT_EQ(values.min_i(4), 5);
    EXPECT_EQ(values.count_less_than_elem(7), 5u);
    values.insert(4);
    for (unsigned rank = 1; rank <= 7; ++rank)
        EXPECT_EQ(values.min_i(rank), static_cast<int>(rank));
}

TEST(BTreeTest,
     EraseFromOddCapacityTreeMatchesSortedKeysAfterEachMerge) {
    //Assign
    query::BTree<3> values;
    std::vector<int> expected;
    for (int key = 0; key < 127; ++key) {
        values.insert(key);
        expected.push_back(key);
    }

    //Act
    for (int step = 0; step < 127; ++step) {
        const int key = (37 * step) % 127;
        SCOPED_TRACE(key);
        values.erase(key);
        expected.erase(std::lower_bound(expected.begin(), expected.end(), key));

        //Assert
        for (unsigned i = 0; i < expected.size(); ++i) {
            ASSERT_EQ(values.min_i(i + 1), expected[i]);
            ASSERT_EQ(values.count_less_than_elem(expected[i]), i);
        }
        ASSERT_EQ(values.min_i(expected.size() + 1), std::nullopt);
        ASSERT_EQ(values.distance(-1, 126), expected.size());
    }
}
