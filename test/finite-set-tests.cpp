#include <stddef.h>

#include <gtest/gtest.h>

#include <moss/collections.hpp>
#include <moss/finite-set.hpp>
#include <moss/number.hpp>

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

static void expectIndices(const FiniteSet& set, const size_t* expected, size_t count)
{
    auto listed = toList(set);

    ASSERT_EQ(listed.count(), count);
    ASSERT_EQ(set.count(), count);

    for (size_t index = 0; index < count; index++)
    {
        EXPECT_EQ(listed[index], expected[index]);
        EXPECT_TRUE(set.contains(expected[index]));
    }
}

class FiniteSetTests : public Test
{
protected:
    FiniteSet values;

    FiniteSetTests()
        : values(8)
    {
    }
};

TEST_F(FiniteSetTests, EmptySetHasNoValues)
{
    EXPECT_EQ(this->values.count(), 0);
    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_EQ(this->values.universe(), 8);
    EXPECT_EQ(toList(this->values).count(), 0);
    EXPECT_FALSE(this->values.begin() != this->values.end());
}

TEST_F(FiniteSetTests, EmptyUniverseHoldsNoIndices)
{
    auto empty = FiniteSet(0);

    EXPECT_EQ(empty.universe(), 0);
    EXPECT_TRUE(empty.isEmpty());
    expectException(
        [&]()
        {
            empty.add(0);
        },
        "index"
    );
}

TEST_F(FiniteSetTests, AddIncreasesCountAndDuplicateLeavesCount)
{
    this->values.add(1);
    EXPECT_EQ(this->values.count(), 1);

    this->values.add(1);
    EXPECT_EQ(this->values.count(), 1);
    EXPECT_TRUE(this->values.contains(1));
}

TEST_F(FiniteSetTests, ContainsFollowsAddAndRemove)
{
    EXPECT_FALSE(this->values.contains(1));

    this->values.add(1);
    EXPECT_TRUE(this->values.contains(1));

    this->values.remove(1);
    EXPECT_FALSE(this->values.contains(1));
}

TEST_F(FiniteSetTests, RemoveDropsTheValue)
{
    this->values.add(1);
    this->values.add(2);

    this->values.remove(1);

    EXPECT_EQ(this->values.count(), 1);
    EXPECT_FALSE(this->values.contains(1));
    EXPECT_TRUE(this->values.contains(2));
}

TEST_F(FiniteSetTests, RemoveMissingValueThrows)
{
    expectException(
        [&]()
        {
            this->values.remove(1);
        },
        "value"
    );
}

TEST_F(FiniteSetTests, IndexPastTheUniverseThrows)
{
    expectException(
        [&]()
        {
            this->values.add(8);
        },
        "index"
    );
    expectException(
        [&]()
        {
            this->values.contains(8);
        },
        "index"
    );
    expectException(
        [&]()
        {
            this->values.remove(8);
        },
        "index"
    );
}

TEST_F(FiniteSetTests, ToListHoldsEveryIndexInOrder)
{
    this->values.add(5);
    this->values.add(1);
    this->values.add(3);
    size_t expected[] = {1, 3, 5};

    expectIndices(this->values, expected, 3);
}

TEST_F(FiniteSetTests, ToSetHoldsEveryIndexInOrder)
{
    this->values.add(5);
    this->values.add(1);
    this->values.add(3);
    auto boxed = toSet(this->values);
    auto listed = toList(boxed);

    ASSERT_EQ(listed.count(), 3);
    EXPECT_EQ(listed[0].value(), 1);
    EXPECT_EQ(listed[1].value(), 3);
    EXPECT_EQ(listed[2].value(), 5);
}

TEST_F(FiniteSetTests, IndicesCrossAWordBoundary)
{
    auto wide = FiniteSet(130);
    wide.add(0);
    wide.add(31);
    wide.add(32);
    wide.add(63);
    wide.add(64);
    wide.add(129);
    size_t expected[] = {0, 31, 32, 63, 64, 129};

    expectIndices(wide, expected, 6);
}

TEST_F(FiniteSetTests, UniteHoldsIndicesFromEitherSet)
{
    auto other = FiniteSet(8);
    this->values.add(1);
    this->values.add(3);
    other.add(3);
    other.add(4);
    auto united = this->values.unite(other);
    size_t expected[] = {1, 3, 4};

    expectIndices(united, expected, 3);
    EXPECT_TRUE(this->values.contains(1));
    EXPECT_FALSE(this->values.contains(4));
}

TEST_F(FiniteSetTests, IntersectHoldsIndicesFromBothSets)
{
    auto other = FiniteSet(8);
    this->values.add(1);
    this->values.add(3);
    other.add(3);
    other.add(4);
    auto shared = this->values.intersect(other);
    size_t expected[] = {3};

    expectIndices(shared, expected, 1);
}

TEST_F(FiniteSetTests, DifferenceDropsIndicesInOther)
{
    auto other = FiniteSet(8);
    this->values.add(1);
    this->values.add(3);
    other.add(3);
    other.add(4);
    auto remaining = this->values.difference(other);
    size_t expected[] = {1};

    expectIndices(remaining, expected, 1);
}

TEST_F(FiniteSetTests, ComplementHoldsAbsentIndices)
{
    this->values.add(0);
    this->values.add(2);
    auto flipped = this->values.complement();
    size_t expected[] = {1, 3, 4, 5, 6, 7};

    expectIndices(flipped, expected, 6);
    EXPECT_EQ(flipped.complement().count(), 2);
    EXPECT_TRUE(flipped.complement().contains(0));
    EXPECT_TRUE(flipped.complement().contains(2));
}

TEST_F(FiniteSetTests, ComplementOfAPartialLastWordKeepsCountInTheUniverse)
{
    auto wide = FiniteSet(5);
    auto flipped = wide.complement();
    size_t expected[] = {0, 1, 2, 3, 4};

    expectIndices(flipped, expected, 5);
    EXPECT_EQ(flipped.universe(), 5);
}

TEST_F(FiniteSetTests, AlgebraOnDifferentUniversesThrows)
{
    auto other = FiniteSet(4);

    expectException(
        [&]()
        {
            this->values.unite(other);
        },
        "universe"
    );
    expectException(
        [&]()
        {
            this->values.intersect(other);
        },
        "universe"
    );
    expectException(
        [&]()
        {
            this->values.difference(other);
        },
        "universe"
    );
}

TEST_F(FiniteSetTests, CopyMatchesAndIsSeparate)
{
    this->values.add(1);
    auto copy = this->values;

    copy.add(2);

    EXPECT_EQ(this->values.count(), 1);
    EXPECT_EQ(copy.count(), 2);
    EXPECT_TRUE(copy.contains(1));
}

TEST_F(FiniteSetTests, MoveLeavesTheSourceEmpty)
{
    this->values.add(1);
    auto taken = static_cast<FiniteSet&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_EQ(this->values.universe(), 0);
    EXPECT_TRUE(taken.contains(1));
}

TEST_F(FiniteSetTests, AssignReplacesValues)
{
    auto other = FiniteSet(8);
    this->values.add(1);
    other.add(7);

    other = this->values;

    EXPECT_TRUE(other.contains(1));
    EXPECT_FALSE(other.contains(7));
}

TEST_F(FiniteSetTests, AssignToSelfKeepsValues)
{
    this->values.add(1);

    this->values = this->values;

    EXPECT_TRUE(this->values.contains(1));
}

TEST_F(FiniteSetTests, MoveAssignLeavesTheSourceEmpty)
{
    auto other = FiniteSet(8);
    this->values.add(1);
    other.add(7);

    other = static_cast<FiniteSet&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_TRUE(other.contains(1));
}

TEST_F(FiniteSetTests, MoveAssignToSelfKeepsValues)
{
    this->values.add(1);

    this->values = static_cast<FiniteSet&&>(this->values);

    EXPECT_TRUE(this->values.contains(1));
}

TEST_F(FiniteSetTests, IteratorAndRangeForVisitEveryIndexInOrder)
{
    this->values.add(5);
    this->values.add(1);
    this->values.add(3);
    size_t expected[] = {1, 3, 5};
    size_t seen = 0;

    for (auto index : this->values)
    {
        EXPECT_EQ(index, expected[seen]);
        seen++;
    }

    EXPECT_EQ(seen, 3);
}

TEST_F(FiniteSetTests, OperatorsEqualsHashAndToString)
{
    this->values.add(1);
    this->values.add(3);

    auto other = FiniteSet(8);
    other.add(3);
    other.add(5);

    auto same = FiniteSet(12);
    same.add(3);
    same.add(1);

    EXPECT_EQ(this->values, same);
    EXPECT_NE(this->values, other);
    EXPECT_EQ(this->values.hash(), same.hash());
    EXPECT_STREQ(this->values.toString().encode(), "{1, 3}");
    EXPECT_STREQ((this->values | other).toString().encode(), "{1, 3, 5}");
    EXPECT_STREQ((this->values & other).toString().encode(), "{3}");
    EXPECT_STREQ((this->values - other).toString().encode(), "{1}");
}
