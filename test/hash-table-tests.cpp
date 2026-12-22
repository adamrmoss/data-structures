#include <gtest/gtest.h>

#include <moss/collections.hpp>
#include <moss/hash-table.hpp>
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

static bool holdsPair(
    const ArrayList<Pair<Number<int>, Number<int>>>& entries,
    int key,
    int value
)
{
    for (const auto& entry : entries)
    {
        if (entry.key.value() == key && entry.value.value() == value)
        {
            return true;
        }
    }

    return false;
}

class HashTableTests : public Test
{
protected:
    HashTable<Number<int>, Number<int>> values;
};

TEST_F(HashTableTests, EmptyTableHasNoEntries)
{
    EXPECT_EQ(this->values.count(), 0);
    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_EQ(toList(this->values).count(), 0);
    EXPECT_FALSE(this->values.begin() != this->values.end());
}

TEST_F(HashTableTests, SubscriptInsertsADefaultValue)
{
    EXPECT_EQ(this->values[Number<int>(1)].value(), 0);
    EXPECT_EQ(this->values.count(), 1);
    EXPECT_TRUE(this->values.contains(Number<int>(1)));
}

TEST_F(HashTableTests, SubscriptInsertsAndReplaces)
{
    this->values[Number<int>(1)] = Number<int>(10);
    this->values[Number<int>(2)] = Number<int>(20);
    this->values[Number<int>(1)] = Number<int>(11);

    EXPECT_EQ(this->values[Number<int>(1)].value(), 11);
    EXPECT_EQ(this->values[Number<int>(2)].value(), 20);
    EXPECT_EQ(this->values.count(), 2);
}

TEST_F(HashTableTests, ConstSubscriptReadsAPresentKey)
{
    this->values[Number<int>(1)] = Number<int>(10);
    const auto& frozen = this->values;

    EXPECT_EQ(frozen[Number<int>(1)].value(), 10);
}

TEST_F(HashTableTests, ConstSubscriptMissingKeyThrows)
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

TEST_F(HashTableTests, ContainsFollowsInsertReplaceAndRemove)
{
    EXPECT_FALSE(this->values.contains(Number<int>(1)));

    this->values[Number<int>(1)] = Number<int>(10);
    EXPECT_TRUE(this->values.contains(Number<int>(1)));

    this->values[Number<int>(1)] = Number<int>(11);
    EXPECT_TRUE(this->values.contains(Number<int>(1)));

    this->values.remove(Number<int>(1));
    EXPECT_FALSE(this->values.contains(Number<int>(1)));
}

TEST_F(HashTableTests, RemoveReturnsTheValue)
{
    this->values[Number<int>(1)] = Number<int>(10);
    this->values[Number<int>(2)] = Number<int>(20);

    EXPECT_EQ(this->values.remove(Number<int>(1)).value(), 10);
    EXPECT_EQ(this->values.count(), 1);
    EXPECT_FALSE(this->values.contains(Number<int>(1)));
    EXPECT_TRUE(this->values.contains(Number<int>(2)));
}

TEST_F(HashTableTests, RemoveMissingKeyThrows)
{
    expectException(
        [&]()
        {
            this->values.remove(Number<int>(1));
        },
        "key"
    );
}

TEST_F(HashTableTests, CountTracksInsertReplaceAndRemove)
{
    this->values[Number<int>(1)] = Number<int>(10);
    this->values[Number<int>(2)] = Number<int>(20);
    EXPECT_EQ(this->values.count(), 2);

    this->values[Number<int>(1)] = Number<int>(11);
    EXPECT_EQ(this->values.count(), 2);

    this->values.remove(Number<int>(2));
    EXPECT_EQ(this->values.count(), 1);
}

TEST_F(HashTableTests, ToListHoldsEveryPair)
{
    this->values[Number<int>(1)] = Number<int>(10);
    this->values[Number<int>(2)] = Number<int>(20);
    auto entries = toList(this->values);

    EXPECT_EQ(entries.count(), 2);
    EXPECT_TRUE(holdsPair(entries, 1, 10));
    EXPECT_TRUE(holdsPair(entries, 2, 20));
}

TEST_F(HashTableTests, RehashKeepsEveryKey)
{
    for (int key = 1; key <= 20; key++)
    {
        this->values[Number<int>(key)] = Number<int>(key * 10);
    }

    EXPECT_EQ(this->values.count(), 20);

    for (int key = 1; key <= 20; key++)
    {
        EXPECT_EQ(this->values[Number<int>(key)].value(), key * 10);
    }
}

TEST_F(HashTableTests, CollisionKeysStillLookupReplaceAndRemove)
{
    for (int key = 0; key < 12; key++)
    {
        this->values[Number<int>(key)] = Number<int>(key);
    }

    this->values[Number<int>(3)] = Number<int>(30);
    EXPECT_EQ(this->values.remove(Number<int>(7)).value(), 7);
    EXPECT_EQ(this->values[Number<int>(3)].value(), 30);
    EXPECT_FALSE(this->values.contains(Number<int>(7)));
    EXPECT_EQ(this->values.count(), 11);
}

TEST_F(HashTableTests, CopyMatchesAndIsSeparate)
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

TEST_F(HashTableTests, MoveLeavesTheSourceEmpty)
{
    this->values[Number<int>(1)] = Number<int>(10);
    auto taken = static_cast<HashTable<Number<int>, Number<int>>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_EQ(taken[Number<int>(1)].value(), 10);
}

TEST_F(HashTableTests, AssignReplacesEntries)
{
    this->values[Number<int>(1)] = Number<int>(10);
    HashTable<Number<int>, Number<int>> other;
    other[Number<int>(9)] = Number<int>(90);

    other = this->values;

    EXPECT_EQ(other[Number<int>(1)].value(), 10);
    EXPECT_FALSE(other.contains(Number<int>(9)));
}

TEST_F(HashTableTests, AssignToSelfKeepsEntries)
{
    this->values[Number<int>(1)] = Number<int>(10);

    this->values = this->values;

    EXPECT_EQ(this->values[Number<int>(1)].value(), 10);
}

TEST_F(HashTableTests, MoveAssignLeavesTheSourceEmpty)
{
    this->values[Number<int>(1)] = Number<int>(10);
    HashTable<Number<int>, Number<int>> other;
    other[Number<int>(9)] = Number<int>(90);

    other = static_cast<HashTable<Number<int>, Number<int>>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_EQ(other[Number<int>(1)].value(), 10);
}

TEST_F(HashTableTests, MoveAssignToSelfKeepsEntries)
{
    this->values[Number<int>(1)] = Number<int>(10);

    this->values = static_cast<HashTable<Number<int>, Number<int>>&&>(this->values);

    EXPECT_EQ(this->values[Number<int>(1)].value(), 10);
}

TEST_F(HashTableTests, IteratorAndRangeForVisitEveryPair)
{
    this->values[Number<int>(1)] = Number<int>(10);
    this->values[Number<int>(2)] = Number<int>(20);
    size_t seen = 0;

    for (auto& entry : this->values)
    {
        EXPECT_TRUE(entry.key.value() == 1 || entry.key.value() == 2);
        seen++;
    }

    EXPECT_EQ(seen, 2);

    const auto& frozen = this->values;
    seen = 0;

    for (const auto& entry : frozen)
    {
        EXPECT_TRUE(holdsPair(toList(this->values), entry.key.value(), entry.value.value()));
        seen++;
    }

    EXPECT_EQ(seen, 2);
}

TEST_F(HashTableTests, WorksThroughADictionaryReference)
{
    Dictionary<Number<int>, Number<int>>& dictionary = this->values;
    dictionary[Number<int>(1)] = Number<int>(10);

    EXPECT_EQ(dictionary[Number<int>(1)].value(), 10);
    EXPECT_TRUE(dictionary.contains(Number<int>(1)));
    EXPECT_EQ(dictionary.remove(Number<int>(1)).value(), 10);
    EXPECT_TRUE(dictionary.isEmpty());
}

TEST_F(HashTableTests, StringKeysAndValues)
{
    HashTable<String, String> words;
    words[String("oak")] = String("tree");

    EXPECT_STREQ(words[String("oak")].encode(), "tree");
    EXPECT_STREQ(words.remove(String("oak")).encode(), "tree");
}

TEST_F(HashTableTests, EqualsHashAndToString)
{
    this->values[Number<int>(1)] = Number<int>(10);
    this->values[Number<int>(2)] = Number<int>(20);

    HashTable<Number<int>, Number<int>> same;
    same[Number<int>(2)] = Number<int>(20);
    same[Number<int>(1)] = Number<int>(10);

    HashTable<Number<int>, Number<int>> different;
    different[Number<int>(1)] = Number<int>(10);
    different[Number<int>(2)] = Number<int>(99);

    HashTable<Number<int>, Number<int>> single;
    single[Number<int>(1)] = Number<int>(10);

    HashTable<Number<int>, Number<int>> empty;

    EXPECT_EQ(this->values, same);
    EXPECT_NE(this->values, different);
    EXPECT_EQ(this->values.hash(), same.hash());
    EXPECT_STREQ(single.toString().encode(), "{1: 10}");
    EXPECT_STREQ(empty.toString().encode(), "{}");
}
