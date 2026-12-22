#include <gtest/gtest.h>

#include <moss/linked-list.hpp>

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

class LinkedListTests : public Test
{
protected:
    LinkedList<int> values;
};

TEST_F(LinkedListTests, OfPreservesOrder)
{
    this->values = LinkedList<int>::of(1, 2, 3);

    int expected[] = {1, 2, 3};
    expectElements(this->values, expected);
    EXPECT_FALSE(this->values.isEmpty());
}

TEST_F(LinkedListTests, OfWithNoArgumentsIsEmpty)
{
    this->values = LinkedList<int>::of();

    EXPECT_EQ(this->values.count(), 0);
    EXPECT_TRUE(this->values.isEmpty());
}

TEST_F(LinkedListTests, PushAppends)
{
    this->values.push(1);
    this->values.push(2);

    int expected[] = {1, 2};
    expectElements(this->values, expected);
}

TEST_F(LinkedListTests, UnshiftPrepends)
{
    this->values.unshift(1);
    this->values.unshift(0);

    int expected[] = {0, 1};
    expectElements(this->values, expected);
}

TEST_F(LinkedListTests, InterleavesBothEnds)
{
    this->values.push(1);
    this->values.unshift(0);
    this->values.push(2);

    int expected[] = {0, 1, 2};
    expectElements(this->values, expected);
}

TEST_F(LinkedListTests, PopRemovesTheBack)
{
    this->values = LinkedList<int>::of(1, 2, 3);

    EXPECT_EQ(this->values.pop(), 3);
    EXPECT_EQ(this->values.pop(), 2);
    EXPECT_EQ(this->values.pop(), 1);
    EXPECT_TRUE(this->values.isEmpty());
}

TEST_F(LinkedListTests, ShiftRemovesTheFront)
{
    this->values = LinkedList<int>::of(1, 2, 3);

    EXPECT_EQ(this->values.shift(), 1);
    EXPECT_EQ(this->values.shift(), 2);
    EXPECT_EQ(this->values.shift(), 3);
    EXPECT_TRUE(this->values.isEmpty());
}

TEST_F(LinkedListTests, EditsFromBothEnds)
{
    List<int>& list = this->values;
    this->values = LinkedList<int>::of(1, 2, 3);

    list.push(4);
    list.unshift(0);
    list[0] = 8;

    int edited[] = {8, 1, 2, 3, 4};
    expectElements(list, edited);
    EXPECT_EQ(list[4], 4);
    EXPECT_EQ(list.pop(), 4);
    EXPECT_EQ(list.shift(), 8);
    int remaining[] = {1, 2, 3};
    expectElements(list, remaining);
}

TEST_F(LinkedListTests, SubscriptPastTheEndThrows)
{
    this->values = LinkedList<int>::of(1, 2, 3);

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
            auto empty = LinkedList<int>::of();
            empty[0];
        },
        "index"
    );
}

TEST_F(LinkedListTests, PopOnEmptyThrows)
{
    expectException(
        [&]()
        {
            this->values.pop();
        },
        "empty"
    );
}

TEST_F(LinkedListTests, ShiftOnEmptyThrows)
{
    expectException(
        [&]()
        {
            this->values.shift();
        },
        "empty"
    );
}

TEST_F(LinkedListTests, CopyMatchesAndIsSeparate)
{
    this->values = LinkedList<int>::of(1, 2, 3);
    auto copy = this->values;

    int copied[] = {1, 2, 3};
    expectElements(copy, copied);

    copy[0] = 9;

    EXPECT_EQ(this->values[0], 1);
    EXPECT_EQ(copy[0], 9);
}

TEST_F(LinkedListTests, MoveLeavesTheSourceEmpty)
{
    this->values = LinkedList<int>::of(1, 2, 3);
    auto copy = this->values;
    auto taken = static_cast<LinkedList<int>&&>(copy);

    EXPECT_TRUE(copy.isEmpty());
    EXPECT_EQ(copy.count(), 0);
    int takenExpected[] = {1, 2, 3};
    expectElements(taken, takenExpected);
    expectException(
        [&]()
        {
            copy.pop();
        },
        "empty"
    );
}

TEST_F(LinkedListTests, AssignReplacesElements)
{
    this->values = LinkedList<int>::of(1, 2, 3);
    auto other = LinkedList<int>::of(9, 8, 7, 6);

    other = this->values;

    int assigned[] = {1, 2, 3};
    expectElements(other, assigned);
    int expected[] = {1, 2, 3};
    expectElements(this->values, expected);
}

TEST_F(LinkedListTests, AssignToSelfKeepsElements)
{
    this->values = LinkedList<int>::of(1, 2, 3);

    this->values = this->values;

    int expected[] = {1, 2, 3};
    expectElements(this->values, expected);
}

TEST_F(LinkedListTests, MoveAssignLeavesTheSourceEmpty)
{
    this->values = LinkedList<int>::of(1, 2, 3);
    auto other = LinkedList<int>::of(9);

    other = static_cast<LinkedList<int>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    int assigned[] = {1, 2, 3};
    expectElements(other, assigned);
}

TEST_F(LinkedListTests, MoveAssignToSelfKeepsElements)
{
    this->values = LinkedList<int>::of(1, 2, 3);

    this->values = static_cast<LinkedList<int>&&>(this->values);

    int expected[] = {1, 2, 3};
    expectElements(this->values, expected);
}

TEST_F(LinkedListTests, IteratorWalksEveryElement)
{
    this->values = LinkedList<int>::of(1, 2, 3);
    auto cursor = this->values.begin();

    EXPECT_EQ(*cursor, 1);
    ++cursor;
    EXPECT_EQ(*cursor, 2);
    ++cursor;
    EXPECT_EQ(*cursor, 3);
    ++cursor;
    EXPECT_FALSE(cursor != this->values.end());
}

TEST_F(LinkedListTests, EmptyIteratorIsAtTheEnd)
{
    EXPECT_FALSE(this->values.begin() != this->values.end());
}

TEST_F(LinkedListTests, RangeForReadsEveryElement)
{
    this->values = LinkedList<int>::of(1, 2, 3);
    int expected[] = {1, 2, 3};
    size_t index = 0;

    for (auto value : this->values)
    {
        EXPECT_EQ(value, expected[index]);
        index++;
    }

    EXPECT_EQ(index, this->values.count());
}

TEST_F(LinkedListTests, MutableIteratorWritesThrough)
{
    this->values = LinkedList<int>::of(1, 2, 3);

    for (auto& value : this->values)
    {
        value = value + 10;
    }

    int expected[] = {11, 12, 13};
    expectElements(this->values, expected);
}

TEST_F(LinkedListTests, ConstIteratorWalksEveryElement)
{
    this->values = LinkedList<int>::of(1, 2, 3);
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

TEST_F(LinkedListTests, EqualsHashAndToString)
{
    this->values = LinkedList<int>::of(1, 2, 3);
    auto same = LinkedList<int>::of(1, 2, 3);
    auto different = LinkedList<int>::of(1, 2, 4);
    LinkedList<int> empty;

    EXPECT_EQ(this->values, same);
    EXPECT_NE(this->values, different);
    EXPECT_NE(this->values, empty);
    EXPECT_EQ(this->values.hash(), same.hash());
    EXPECT_STREQ(this->values.toString().encode(), "[1, 2, 3]");
    EXPECT_STREQ(empty.toString().encode(), "[]");
}
