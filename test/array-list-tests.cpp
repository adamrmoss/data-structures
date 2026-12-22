#include <gtest/gtest.h>

#include <moss/array-list.hpp>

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

template <size_t Count>
static void expectElements(const List<int>& values, const int (&expected)[Count])
{
    ASSERT_EQ(values.count(), Count);

    for (size_t index = 0; index < Count; index++)
    {
        EXPECT_EQ(values[index], expected[index]);
    }
}

class ArrayListTests : public Test
{
protected:
    ArrayList<int> values;
};

TEST_F(ArrayListTests, OfPreservesOrder)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);

    int expected[] = {1, 2, 3, 4, 5};
    expectElements(this->values, expected);
    EXPECT_FALSE(this->values.isEmpty());
}

TEST_F(ArrayListTests, OfWithNoArgumentsIsEmpty)
{
    this->values = ArrayList<int>::of();

    EXPECT_EQ(this->values.count(), 0);
    EXPECT_TRUE(this->values.isEmpty());
}

TEST_F(ArrayListTests, PushAppends)
{
    this->values.push(1);
    this->values.push(2);

    int expected[] = {1, 2};
    expectElements(this->values, expected);
}

TEST_F(ArrayListTests, UnshiftPrepends)
{
    this->values.unshift(1);
    this->values.unshift(0);

    int expected[] = {0, 1};
    expectElements(this->values, expected);
}

TEST_F(ArrayListTests, InterleavesBothEnds)
{
    this->values.push(1);
    this->values.unshift(0);
    this->values.push(2);

    int expected[] = {0, 1, 2};
    expectElements(this->values, expected);
}

TEST_F(ArrayListTests, PopRemovesTheBack)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);

    EXPECT_EQ(this->values.pop(), 5);
    int expected[] = {1, 2, 3, 4};
    expectElements(this->values, expected);
}

TEST_F(ArrayListTests, ShiftSlidesTheRestForward)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);

    EXPECT_EQ(this->values.shift(), 1);
    int expected[] = {2, 3, 4, 5};
    expectElements(this->values, expected);
}

TEST_F(ArrayListTests, PopAndShiftEmptyOneElement)
{
    this->values.push(1);
    EXPECT_EQ(this->values.pop(), 1);
    EXPECT_TRUE(this->values.isEmpty());

    this->values.unshift(2);
    EXPECT_EQ(this->values.shift(), 2);
    EXPECT_TRUE(this->values.isEmpty());
}

TEST_F(ArrayListTests, EditsFromBothEnds)
{
    List<int>& list = this->values;
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);

    list.push(6);
    list.unshift(0);
    list[0] = 8;

    int edited[] = {8, 1, 2, 3, 4, 5, 6};
    expectElements(list, edited);
    EXPECT_EQ(list.pop(), 6);
    EXPECT_EQ(list.shift(), 8);
    int remaining[] = {1, 2, 3, 4, 5};
    expectElements(list, remaining);
}

TEST_F(ArrayListTests, PushPastTheInitialSlotsKeepsEveryElement)
{
    for (int number = 1; number <= 9; number++)
    {
        this->values.push(number);
    }

    ASSERT_EQ(this->values.count(), 9);

    for (int number = 1; number <= 9; number++)
    {
        EXPECT_EQ(this->values[static_cast<size_t>(number - 1)], number);
    }
}

TEST_F(ArrayListTests, UnshiftOnAFullBufferKeepsEveryElement)
{
    this->values.push(1);
    this->values.push(2);
    this->values.push(3);
    this->values.push(4);
    this->values.unshift(0);

    int expected[] = {0, 1, 2, 3, 4};
    expectElements(this->values, expected);
}

TEST_F(ArrayListTests, SubscriptPastTheEndThrows)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);

    expectException(
        [&]()
        {
            this->values[this->values.count()];
        },
        "index"
    );
    expectException(
        [&]()
        {
            auto empty = ArrayList<int>::of();
            empty[0];
        },
        "index"
    );
}

TEST_F(ArrayListTests, PopOnEmptyThrows)
{
    expectException(
        [&]()
        {
            this->values.pop();
        },
        "empty"
    );
}

TEST_F(ArrayListTests, ShiftOnEmptyThrows)
{
    expectException(
        [&]()
        {
            this->values.shift();
        },
        "empty"
    );
}

TEST_F(ArrayListTests, CopyMatchesAndIsSeparate)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);
    auto copy = this->values;

    int copied[] = {1, 2, 3, 4, 5};
    expectElements(copy, copied);

    copy[0] = 9;
    copy.push(6);

    int expected[] = {1, 2, 3, 4, 5};
    expectElements(this->values, expected);
    int changed[] = {9, 2, 3, 4, 5, 6};
    expectElements(copy, changed);
}

TEST_F(ArrayListTests, MoveLeavesTheSourceEmpty)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);
    auto copy = this->values;
    auto taken = static_cast<ArrayList<int>&&>(copy);

    EXPECT_TRUE(copy.isEmpty());
    EXPECT_EQ(copy.count(), 0);
    int takenExpected[] = {1, 2, 3, 4, 5};
    expectElements(taken, takenExpected);
    expectException(
        [&]()
        {
            copy.pop();
        },
        "empty"
    );
}

TEST_F(ArrayListTests, AssignReplacesElements)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);
    auto other = ArrayList<int>::of(9);

    other = this->values;

    int assigned[] = {1, 2, 3, 4, 5};
    expectElements(other, assigned);
    int expected[] = {1, 2, 3, 4, 5};
    expectElements(this->values, expected);

    this->values = ArrayList<int>::of(4);

    int replaced[] = {4};
    expectElements(this->values, replaced);
}

TEST_F(ArrayListTests, AssignToSelfKeepsElements)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);

    this->values = this->values;

    int expected[] = {1, 2, 3, 4, 5};
    expectElements(this->values, expected);
}

TEST_F(ArrayListTests, MoveAssignLeavesTheSourceEmpty)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);
    auto other = ArrayList<int>::of(9);

    other = static_cast<ArrayList<int>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    int assigned[] = {1, 2, 3, 4, 5};
    expectElements(other, assigned);
}

TEST_F(ArrayListTests, MoveAssignToSelfKeepsElements)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);

    this->values = static_cast<ArrayList<int>&&>(this->values);

    int expected[] = {1, 2, 3, 4, 5};
    expectElements(this->values, expected);
}

TEST_F(ArrayListTests, IteratorWalksEveryElement)
{
    this->values = ArrayList<int>::of(1, 2, 3);
    auto cursor = this->values.begin();

    EXPECT_EQ(*cursor, 1);
    ++cursor;
    EXPECT_EQ(*cursor, 2);
    ++cursor;
    EXPECT_EQ(*cursor, 3);
    ++cursor;
    EXPECT_FALSE(cursor != this->values.end());
}

TEST_F(ArrayListTests, EmptyIteratorIsAtTheEnd)
{
    EXPECT_FALSE(this->values.begin() != this->values.end());
}

TEST_F(ArrayListTests, RangeForReadsEveryElement)
{
    this->values = ArrayList<int>::of(1, 2, 3);
    int expected[] = {1, 2, 3};
    size_t index = 0;

    for (auto value : this->values)
    {
        EXPECT_EQ(value, expected[index]);
        index++;
    }

    EXPECT_EQ(index, this->values.count());
}

TEST_F(ArrayListTests, MutableIteratorWritesThrough)
{
    this->values = ArrayList<int>::of(1, 2, 3);

    for (auto& value : this->values)
    {
        value = value + 10;
    }

    int expected[] = {11, 12, 13};
    expectElements(this->values, expected);
}

TEST_F(ArrayListTests, ConstIteratorWalksEveryElement)
{
    this->values = ArrayList<int>::of(1, 2, 3);
    const auto& frozen = this->values;
    auto cursor = frozen.begin();

    EXPECT_EQ(*cursor, 1);
    ++cursor;
    EXPECT_EQ(*cursor, 2);
    ++cursor;
    EXPECT_EQ(*cursor, 3);
    ++cursor;
    EXPECT_FALSE(cursor != frozen.end());
}

TEST_F(ArrayListTests, EqualsHashAndToString)
{
    this->values = ArrayList<int>::of(1, 2, 3);
    auto same = ArrayList<int>::of(1, 2, 3);
    auto reordered = ArrayList<int>::of(1, 3, 2);
    ArrayList<int> empty;

    EXPECT_EQ(this->values, same);
    EXPECT_NE(this->values, reordered);
    EXPECT_NE(this->values, empty);
    EXPECT_EQ(this->values.hash(), same.hash());
    EXPECT_STREQ(this->values.toString().encode(), "[1, 2, 3]");
    EXPECT_STREQ(empty.toString().encode(), "[]");
}
