#include <gtest/gtest.h>

#include <moss/collections.hpp>
#include <moss/hash-set.hpp>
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

static bool holdsValue(const ArrayList<Number<int>>& values, int expected)
{
    for (const auto& value : values)
    {
        if (value.value() == expected)
        {
            return true;
        }
    }

    return false;
}

class HashSetTests : public Test
{
protected:
    HashSet<Number<int>> values;
};

TEST_F(HashSetTests, EmptySetHasNoValues)
{
    EXPECT_EQ(this->values.count(), 0);
    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_EQ(toList(this->values).count(), 0);
    EXPECT_FALSE(this->values.begin() != this->values.end());
}

TEST_F(HashSetTests, AddIncreasesCountAndDuplicateLeavesCount)
{
    this->values.add(Number<int>(1));
    EXPECT_EQ(this->values.count(), 1);

    this->values.add(Number<int>(1));
    EXPECT_EQ(this->values.count(), 1);
    EXPECT_TRUE(this->values.contains(Number<int>(1)));
}

TEST_F(HashSetTests, ContainsFollowsAddAndRemove)
{
    EXPECT_FALSE(this->values.contains(Number<int>(1)));

    this->values.add(Number<int>(1));
    EXPECT_TRUE(this->values.contains(Number<int>(1)));

    this->values.remove(Number<int>(1));
    EXPECT_FALSE(this->values.contains(Number<int>(1)));
}

TEST_F(HashSetTests, RemoveDropsTheValue)
{
    this->values.add(Number<int>(1));
    this->values.add(Number<int>(2));

    this->values.remove(Number<int>(1));

    EXPECT_EQ(this->values.count(), 1);
    EXPECT_FALSE(this->values.contains(Number<int>(1)));
    EXPECT_TRUE(this->values.contains(Number<int>(2)));
}

TEST_F(HashSetTests, RemoveMissingValueThrows)
{
    expectException(
        [&]()
        {
            this->values.remove(Number<int>(1));
        },
        "value"
    );
}

TEST_F(HashSetTests, ToListHoldsEveryValue)
{
    this->values.add(Number<int>(1));
    this->values.add(Number<int>(2));
    auto listed = toList(this->values);

    EXPECT_EQ(listed.count(), 2);
    EXPECT_TRUE(holdsValue(listed, 1));
    EXPECT_TRUE(holdsValue(listed, 2));
}

TEST_F(HashSetTests, GrowthKeepsEveryValue)
{
    for (int value = 1; value <= 20; value++)
    {
        this->values.add(Number<int>(value));
    }

    EXPECT_EQ(this->values.count(), 20);

    for (int value = 1; value <= 20; value++)
    {
        EXPECT_TRUE(this->values.contains(Number<int>(value)));
    }
}

TEST_F(HashSetTests, CopyMatchesAndIsSeparate)
{
    this->values.add(Number<int>(1));
    auto copy = this->values;

    copy.add(Number<int>(2));

    EXPECT_EQ(this->values.count(), 1);
    EXPECT_EQ(copy.count(), 2);
    EXPECT_TRUE(copy.contains(Number<int>(1)));
}

TEST_F(HashSetTests, MoveLeavesTheSourceEmpty)
{
    this->values.add(Number<int>(1));
    auto taken = static_cast<HashSet<Number<int>>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_TRUE(taken.contains(Number<int>(1)));
}

TEST_F(HashSetTests, AssignReplacesValues)
{
    this->values.add(Number<int>(1));
    HashSet<Number<int>> other;
    other.add(Number<int>(9));

    other = this->values;

    EXPECT_TRUE(other.contains(Number<int>(1)));
    EXPECT_FALSE(other.contains(Number<int>(9)));
}

TEST_F(HashSetTests, AssignToSelfKeepsValues)
{
    this->values.add(Number<int>(1));

    this->values = this->values;

    EXPECT_TRUE(this->values.contains(Number<int>(1)));
}

TEST_F(HashSetTests, MoveAssignLeavesTheSourceEmpty)
{
    this->values.add(Number<int>(1));
    HashSet<Number<int>> other;
    other.add(Number<int>(9));

    other = static_cast<HashSet<Number<int>>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_TRUE(other.contains(Number<int>(1)));
}

TEST_F(HashSetTests, MoveAssignToSelfKeepsValues)
{
    this->values.add(Number<int>(1));

    this->values = static_cast<HashSet<Number<int>>&&>(this->values);

    EXPECT_TRUE(this->values.contains(Number<int>(1)));
}

TEST_F(HashSetTests, IteratorAndRangeForVisitEveryValue)
{
    this->values.add(Number<int>(1));
    this->values.add(Number<int>(2));
    size_t seen = 0;

    for (const auto& value : this->values)
    {
        EXPECT_TRUE(value.value() == 1 || value.value() == 2);
        seen++;
    }

    EXPECT_EQ(seen, 2);
}

TEST_F(HashSetTests, WorksThroughASetReference)
{
    Set<Number<int>>& set = this->values;
    set.add(Number<int>(1));

    EXPECT_TRUE(set.contains(Number<int>(1)));
    set.remove(Number<int>(1));
    EXPECT_TRUE(set.isEmpty());
}

TEST_F(HashSetTests, StringValues)
{
    HashSet<String> words;
    words.add(String("oak"));

    EXPECT_TRUE(words.contains(String("oak")));
    EXPECT_STREQ(toList(words)[0].encode(), "oak");
}

TEST_F(HashSetTests, AlgebraOperatorsEqualsHashAndToString)
{
    this->values.add(Number<int>(1));
    this->values.add(Number<int>(2));

    HashSet<Number<int>> other;
    other.add(Number<int>(2));
    other.add(Number<int>(3));

    HashSet<Number<int>> same;
    same.add(Number<int>(2));
    same.add(Number<int>(1));

    EXPECT_EQ(this->values, same);
    EXPECT_NE(this->values, other);
    EXPECT_EQ(this->values.hash(), same.hash());
    EXPECT_EQ((this->values | other).count(), 3);
    EXPECT_STREQ((this->values & other).toString().encode(), "{2}");
    EXPECT_STREQ((this->values - other).toString().encode(), "{1}");
    EXPECT_STREQ(HashSet<Number<int>>().toString().encode(), "{}");
}
