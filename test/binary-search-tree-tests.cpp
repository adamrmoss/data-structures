#include <gtest/gtest.h>

#include <moss/binary-search-tree.hpp>
#include <moss/collections.hpp>
#include <moss/number.hpp>
#include <moss/string.hpp>

using namespace moss;
using namespace testing;

template <typename Operation>
static void expectException(Operation operation, const char* message)
{
    try
    {
        operation();
        FAIL();
    }
    catch (const Exception& error)
    {
        EXPECT_STREQ(error.message(), message);
    }
}

static void expectKeys(
    const BinarySearchTree<Number<int>, Number<int>>& tree,
    const int* keys,
    size_t count
)
{
    auto entries = toList(tree);

    ASSERT_EQ(entries.count(), count);
    ASSERT_EQ(tree.count(), count);

    for (size_t index = 0; index < count; index++)
    {
        EXPECT_EQ(entries[index].key.value(), keys[index]);
        EXPECT_TRUE(tree.contains(Number<int>(keys[index])));
    }
}

class BinarySearchTreeTests : public Test
{
protected:
    BinarySearchTree<Number<int>, Number<int>> values;
};

TEST_F(BinarySearchTreeTests, EmptyTreeHasNoEntries)
{
    EXPECT_EQ(this->values.count(), 0);
    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_EQ(toList(this->values).count(), 0);
    EXPECT_FALSE(this->values.begin() != this->values.end());
}

TEST_F(BinarySearchTreeTests, SubscriptInsertsADefaultValue)
{
    EXPECT_EQ(this->values[Number<int>(1)].value(), 0);
    EXPECT_EQ(this->values.count(), 1);
    EXPECT_TRUE(this->values.contains(Number<int>(1)));
}

TEST_F(BinarySearchTreeTests, SubscriptInsertsAndReplaces)
{
    this->values[Number<int>(1)] = Number<int>(10);
    this->values[Number<int>(2)] = Number<int>(20);
    this->values[Number<int>(1)] = Number<int>(11);

    EXPECT_EQ(this->values[Number<int>(1)].value(), 11);
    EXPECT_EQ(this->values[Number<int>(2)].value(), 20);
    EXPECT_EQ(this->values.count(), 2);
}

TEST_F(BinarySearchTreeTests, ConstSubscriptReadsAPresentKey)
{
    this->values[Number<int>(1)] = Number<int>(10);
    const auto& frozen = this->values;

    EXPECT_EQ(frozen[Number<int>(1)].value(), 10);
}

TEST_F(BinarySearchTreeTests, ConstSubscriptMissingKeyThrows)
{
    const auto& frozen = this->values;

    expectException(
        [&]()
        {
            frozen[Number<int>(1)];
        },
        "key"
    );
}

TEST_F(BinarySearchTreeTests, ContainsFollowsInsertReplaceAndRemove)
{
    EXPECT_FALSE(this->values.contains(Number<int>(1)));

    this->values[Number<int>(1)] = Number<int>(10);
    EXPECT_TRUE(this->values.contains(Number<int>(1)));

    this->values[Number<int>(1)] = Number<int>(11);
    EXPECT_TRUE(this->values.contains(Number<int>(1)));

    this->values.remove(Number<int>(1));
    EXPECT_FALSE(this->values.contains(Number<int>(1)));
}

TEST_F(BinarySearchTreeTests, RemoveReturnsTheValue)
{
    this->values[Number<int>(1)] = Number<int>(10);
    this->values[Number<int>(2)] = Number<int>(20);

    EXPECT_EQ(this->values.remove(Number<int>(1)).value(), 10);
    EXPECT_EQ(this->values.count(), 1);
    EXPECT_FALSE(this->values.contains(Number<int>(1)));
    EXPECT_TRUE(this->values.contains(Number<int>(2)));
}

TEST_F(BinarySearchTreeTests, RemoveMissingKeyThrows)
{
    expectException(
        [&]()
        {
            this->values.remove(Number<int>(1));
        },
        "key"
    );
}

TEST_F(BinarySearchTreeTests, CountTracksInsertReplaceAndRemove)
{
    this->values[Number<int>(1)] = Number<int>(10);
    this->values[Number<int>(2)] = Number<int>(20);
    EXPECT_EQ(this->values.count(), 2);

    this->values[Number<int>(1)] = Number<int>(11);
    EXPECT_EQ(this->values.count(), 2);

    this->values.remove(Number<int>(2));
    EXPECT_EQ(this->values.count(), 1);
}

TEST_F(BinarySearchTreeTests, ToListFollowsKeyOrder)
{
    this->values[Number<int>(3)] = Number<int>(30);
    this->values[Number<int>(1)] = Number<int>(10);
    this->values[Number<int>(2)] = Number<int>(20);
    int keys[] = {1, 2, 3};

    expectKeys(this->values, keys, 3);
    EXPECT_EQ(toList(this->values)[0].value.value(), 10);
    EXPECT_EQ(toList(this->values)[1].value.value(), 20);
    EXPECT_EQ(toList(this->values)[2].value.value(), 30);
}

TEST_F(BinarySearchTreeTests, AscendingInsertsStaySearchableAndSorted)
{
    for (int key = 1; key <= 15; key++)
    {
        this->values[Number<int>(key)] = Number<int>(key * 10);
    }

    int keys[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    expectKeys(this->values, keys, 15);

    for (int key = 1; key <= 15; key++)
    {
        EXPECT_EQ(this->values[Number<int>(key)].value(), key * 10);
    }
}

TEST_F(BinarySearchTreeTests, DescendingInsertsStaySearchableAndSorted)
{
    for (int key = 15; key >= 1; key--)
    {
        this->values[Number<int>(key)] = Number<int>(key * 10);
    }

    int keys[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    expectKeys(this->values, keys, 15);
}

TEST_F(BinarySearchTreeTests, MixedInsertsStaySearchableAndSorted)
{
    int inserted[] = {8, 3, 10, 1, 6, 14, 4, 7, 13};
    int keys[] = {1, 3, 4, 6, 7, 8, 10, 13, 14};

    for (int key : inserted)
    {
        this->values[Number<int>(key)] = Number<int>(key);
    }

    expectKeys(this->values, keys, 9);
}

TEST_F(BinarySearchTreeTests, RemoveLeafOneChildAndTwoChildren)
{
    int inserted[] = {8, 3, 10, 1, 6, 14, 4, 7, 13};

    for (int key : inserted)
    {
        this->values[Number<int>(key)] = Number<int>(key);
    }

    EXPECT_EQ(this->values.remove(Number<int>(1)).value(), 1);
    EXPECT_EQ(this->values.remove(Number<int>(14)).value(), 14);
    EXPECT_EQ(this->values.remove(Number<int>(3)).value(), 3);

    int keys[] = {4, 6, 7, 8, 10, 13};
    expectKeys(this->values, keys, 6);
}

TEST_F(BinarySearchTreeTests, LongInsertAndRemoveSequenceStaysSorted)
{
    for (int key = 1; key <= 20; key++)
    {
        this->values[Number<int>(key)] = Number<int>(key);
        EXPECT_TRUE(this->values.contains(Number<int>(key)));
    }

    for (int key = 1; key <= 20; key += 2)
    {
        EXPECT_EQ(this->values.remove(Number<int>(key)).value(), key);
    }

    int keys[] = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
    expectKeys(this->values, keys, 10);
}

TEST_F(BinarySearchTreeTests, CopyMatchesAndIsSeparate)
{
    this->values[Number<int>(1)] = Number<int>(10);
    auto copy = this->values;

    copy[Number<int>(1)] = Number<int>(99);
    copy[Number<int>(2)] = Number<int>(20);

    EXPECT_EQ(this->values[Number<int>(1)].value(), 10);
    EXPECT_EQ(copy[Number<int>(1)].value(), 99);
    EXPECT_EQ(copy.count(), 2);
    EXPECT_EQ(this->values.count(), 1);
}

TEST_F(BinarySearchTreeTests, MoveLeavesTheSourceEmpty)
{
    this->values[Number<int>(1)] = Number<int>(10);
    auto taken = static_cast<BinarySearchTree<Number<int>, Number<int>>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_EQ(taken[Number<int>(1)].value(), 10);
}

TEST_F(BinarySearchTreeTests, AssignReplacesEntries)
{
    this->values[Number<int>(1)] = Number<int>(10);
    BinarySearchTree<Number<int>, Number<int>> other;
    other[Number<int>(9)] = Number<int>(90);

    other = this->values;

    EXPECT_EQ(other[Number<int>(1)].value(), 10);
    EXPECT_FALSE(other.contains(Number<int>(9)));
}

TEST_F(BinarySearchTreeTests, AssignToSelfKeepsEntries)
{
    this->values[Number<int>(1)] = Number<int>(10);

    this->values = this->values;

    EXPECT_EQ(this->values[Number<int>(1)].value(), 10);
}

TEST_F(BinarySearchTreeTests, MoveAssignLeavesTheSourceEmpty)
{
    this->values[Number<int>(1)] = Number<int>(10);
    BinarySearchTree<Number<int>, Number<int>> other;
    other[Number<int>(9)] = Number<int>(90);

    other = static_cast<BinarySearchTree<Number<int>, Number<int>>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_EQ(other[Number<int>(1)].value(), 10);
}

TEST_F(BinarySearchTreeTests, MoveAssignToSelfKeepsEntries)
{
    this->values[Number<int>(1)] = Number<int>(10);

    this->values = static_cast<BinarySearchTree<Number<int>, Number<int>>&&>(this->values);

    EXPECT_EQ(this->values[Number<int>(1)].value(), 10);
}

TEST_F(BinarySearchTreeTests, IteratorAndRangeForFollowKeyOrder)
{
    this->values[Number<int>(3)] = Number<int>(30);
    this->values[Number<int>(1)] = Number<int>(10);
    this->values[Number<int>(2)] = Number<int>(20);
    int keys[] = {1, 2, 3};
    size_t index = 0;

    for (auto& entry : this->values)
    {
        EXPECT_EQ(entry.key.value(), keys[index]);
        index++;
    }

    EXPECT_EQ(index, 3);

    const auto& frozen = this->values;
    index = 0;

    for (const auto& entry : frozen)
    {
        EXPECT_EQ(entry.key.value(), keys[index]);
        index++;
    }

    EXPECT_EQ(index, 3);
}

TEST_F(BinarySearchTreeTests, WorksThroughADictionaryReference)
{
    Dictionary<Number<int>, Number<int>>& dictionary = this->values;
    dictionary[Number<int>(1)] = Number<int>(10);

    EXPECT_EQ(dictionary[Number<int>(1)].value(), 10);
    EXPECT_TRUE(dictionary.contains(Number<int>(1)));
    EXPECT_EQ(dictionary.remove(Number<int>(1)).value(), 10);
    EXPECT_TRUE(dictionary.isEmpty());
}

TEST_F(BinarySearchTreeTests, StringKeysAndValues)
{
    BinarySearchTree<String, String> words;
    words[String("oak")] = String("tree");
    words[String("ash")] = String("tree");

    EXPECT_STREQ(toList(words)[0].key.encode(), "ash");
    EXPECT_STREQ(words[String("oak")].encode(), "tree");
}

TEST_F(BinarySearchTreeTests, EqualsHashAndToString)
{
    this->values[Number<int>(2)] = Number<int>(20);
    this->values[Number<int>(1)] = Number<int>(10);

    BinarySearchTree<Number<int>, Number<int>> same;
    same[Number<int>(1)] = Number<int>(10);
    same[Number<int>(2)] = Number<int>(20);

    BinarySearchTree<Number<int>, Number<int>> different;
    different[Number<int>(1)] = Number<int>(10);
    different[Number<int>(2)] = Number<int>(99);

    BinarySearchTree<Number<int>, Number<int>> empty;

    EXPECT_EQ(this->values, same);
    EXPECT_NE(this->values, different);
    EXPECT_EQ(this->values.hash(), same.hash());
    EXPECT_STREQ(this->values.toString().encode(), "{1: 10, 2: 20}");
    EXPECT_STREQ(empty.toString().encode(), "{}");
}
