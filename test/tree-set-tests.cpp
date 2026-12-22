#include <gtest/gtest.h>

#include <moss/collections.hpp>
#include <moss/number.hpp>
#include <moss/string.hpp>
#include <moss/tree-set.hpp>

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

static void expectValues(const TreeSet<Number<int>>& set, const int* expected, size_t count)
{
    auto listed = toList(set);

    ASSERT_EQ(listed.count(), count);
    ASSERT_EQ(set.count(), count);

    for (size_t index = 0; index < count; index++)
    {
        EXPECT_EQ(listed[index].value(), expected[index]);
        EXPECT_TRUE(set.contains(Number<int>(expected[index])));
    }
}

class TreeSetTests : public Test
{
protected:
    TreeSet<Number<int>> values;
};

TEST_F(TreeSetTests, EmptySetHasNoValues)
{
    EXPECT_EQ(this->values.count(), 0);
    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_EQ(toList(this->values).count(), 0);
    EXPECT_FALSE(this->values.begin() != this->values.end());
}

TEST_F(TreeSetTests, AddIncreasesCountAndDuplicateLeavesCount)
{
    this->values.add(Number<int>(1));
    EXPECT_EQ(this->values.count(), 1);

    this->values.add(Number<int>(1));
    EXPECT_EQ(this->values.count(), 1);
    EXPECT_TRUE(this->values.contains(Number<int>(1)));
}

TEST_F(TreeSetTests, ContainsFollowsAddAndRemove)
{
    EXPECT_FALSE(this->values.contains(Number<int>(1)));

    this->values.add(Number<int>(1));
    EXPECT_TRUE(this->values.contains(Number<int>(1)));

    this->values.remove(Number<int>(1));
    EXPECT_FALSE(this->values.contains(Number<int>(1)));
}

TEST_F(TreeSetTests, RemoveDropsTheValue)
{
    this->values.add(Number<int>(1));
    this->values.add(Number<int>(2));

    this->values.remove(Number<int>(1));

    EXPECT_EQ(this->values.count(), 1);
    EXPECT_FALSE(this->values.contains(Number<int>(1)));
    EXPECT_TRUE(this->values.contains(Number<int>(2)));
}

TEST_F(TreeSetTests, RemoveMissingValueThrows)
{
    expectException(
        [&]()
        {
            this->values.remove(Number<int>(1));
        },
        "value"
    );
}

TEST_F(TreeSetTests, ToListFollowsValueOrder)
{
    this->values.add(Number<int>(3));
    this->values.add(Number<int>(1));
    this->values.add(Number<int>(2));
    int expected[] = {1, 2, 3};

    expectValues(this->values, expected, 3);
}

TEST_F(TreeSetTests, GrowthKeepsEveryValueSorted)
{
    for (int value = 15; value >= 1; value--)
    {
        this->values.add(Number<int>(value));
    }

    int expected[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    expectValues(this->values, expected, 15);
}

TEST_F(TreeSetTests, CopyMatchesAndIsSeparate)
{
    this->values.add(Number<int>(1));
    auto copy = this->values;

    copy.add(Number<int>(2));

    EXPECT_EQ(this->values.count(), 1);
    EXPECT_EQ(copy.count(), 2);
    EXPECT_TRUE(copy.contains(Number<int>(1)));
}

TEST_F(TreeSetTests, MoveLeavesTheSourceEmpty)
{
    this->values.add(Number<int>(1));
    auto taken = static_cast<TreeSet<Number<int>>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_TRUE(taken.contains(Number<int>(1)));
}

TEST_F(TreeSetTests, AssignReplacesValues)
{
    this->values.add(Number<int>(1));
    TreeSet<Number<int>> other;
    other.add(Number<int>(9));

    other = this->values;

    EXPECT_TRUE(other.contains(Number<int>(1)));
    EXPECT_FALSE(other.contains(Number<int>(9)));
}

TEST_F(TreeSetTests, AssignToSelfKeepsValues)
{
    this->values.add(Number<int>(1));

    this->values = this->values;

    EXPECT_TRUE(this->values.contains(Number<int>(1)));
}

TEST_F(TreeSetTests, MoveAssignLeavesTheSourceEmpty)
{
    this->values.add(Number<int>(1));
    TreeSet<Number<int>> other;
    other.add(Number<int>(9));

    other = static_cast<TreeSet<Number<int>>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_TRUE(other.contains(Number<int>(1)));
}

TEST_F(TreeSetTests, MoveAssignToSelfKeepsValues)
{
    this->values.add(Number<int>(1));

    this->values = static_cast<TreeSet<Number<int>>&&>(this->values);

    EXPECT_TRUE(this->values.contains(Number<int>(1)));
}

TEST_F(TreeSetTests, IteratorAndRangeForFollowValueOrder)
{
    this->values.add(Number<int>(3));
    this->values.add(Number<int>(1));
    this->values.add(Number<int>(2));
    int expected[] = {1, 2, 3};
    size_t index = 0;

    for (const auto& value : this->values)
    {
        EXPECT_EQ(value.value(), expected[index]);
        index++;
    }

    EXPECT_EQ(index, 3);
}

TEST_F(TreeSetTests, WorksThroughASetReference)
{
    Set<Number<int>>& set = this->values;
    set.add(Number<int>(1));

    EXPECT_TRUE(set.contains(Number<int>(1)));
    set.remove(Number<int>(1));
    EXPECT_TRUE(set.isEmpty());
}

TEST_F(TreeSetTests, StringValuesStayOrdered)
{
    TreeSet<String> words;
    words.add(String("oak"));
    words.add(String("ash"));

    EXPECT_STREQ(toList(words)[0].encode(), "ash");
    EXPECT_STREQ(toList(words)[1].encode(), "oak");
}

TEST_F(TreeSetTests, AlgebraOperatorsEqualsHashAndToString)
{
    this->values.add(Number<int>(1));
    this->values.add(Number<int>(2));

    TreeSet<Number<int>> other;
    other.add(Number<int>(2));
    other.add(Number<int>(3));

    TreeSet<Number<int>> same;
    same.add(Number<int>(2));
    same.add(Number<int>(1));

    EXPECT_EQ(this->values, same);
    EXPECT_NE(this->values, other);
    EXPECT_EQ(this->values.hash(), same.hash());
    EXPECT_STREQ(this->values.toString().encode(), "{1, 2}");
    EXPECT_STREQ((this->values | other).toString().encode(), "{1, 2, 3}");
    EXPECT_STREQ((this->values & other).toString().encode(), "{2}");
    EXPECT_STREQ((this->values - other).toString().encode(), "{1}");
    EXPECT_STREQ(TreeSet<Number<int>>().toString().encode(), "{}");
}
