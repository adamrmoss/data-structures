#include <moss/linked-list.hpp>

#include <gtest/gtest.h>

#include <vector>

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

static void expectElements(const List<int>& values, const std::vector<int>& expected)
{
    ASSERT_EQ(values.count(), expected.size());

    for (size_t index = 0; index < expected.size(); index++)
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

    expectElements(this->values, std::vector<int>{1, 2, 3});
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

    expectElements(this->values, std::vector<int>{1, 2});
}

TEST_F(LinkedListTests, UnshiftPrepends)
{
    this->values.unshift(1);
    this->values.unshift(0);

    expectElements(this->values, std::vector<int>{0, 1});
}

TEST_F(LinkedListTests, InterleavesBothEnds)
{
    this->values.push(1);
    this->values.unshift(0);
    this->values.push(2);

    expectElements(this->values, std::vector<int>{0, 1, 2});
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

    expectElements(list, std::vector<int>{8, 1, 2, 3, 4});
    EXPECT_EQ(list[4], 4);
    EXPECT_EQ(list.pop(), 4);
    EXPECT_EQ(list.shift(), 8);
    expectElements(list, std::vector<int>{1, 2, 3});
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
            LinkedList<int> empty = LinkedList<int>::of();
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
    LinkedList<int> copy = this->values;

    expectElements(copy, std::vector<int>{1, 2, 3});

    copy[0] = 9;

    EXPECT_EQ(this->values[0], 1);
    EXPECT_EQ(copy[0], 9);
}

TEST_F(LinkedListTests, MoveLeavesTheSourceEmpty)
{
    this->values = LinkedList<int>::of(1, 2, 3);
    LinkedList<int> copy = this->values;
    LinkedList<int> taken = static_cast<LinkedList<int>&&>(copy);

    EXPECT_TRUE(copy.isEmpty());
    EXPECT_EQ(copy.count(), 0);
    expectElements(taken, std::vector<int>{1, 2, 3});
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
    LinkedList<int> other = LinkedList<int>::of(9, 8, 7, 6);

    other = this->values;

    expectElements(other, std::vector<int>{1, 2, 3});
    expectElements(this->values, std::vector<int>{1, 2, 3});
}

TEST_F(LinkedListTests, AssignToSelfKeepsElements)
{
    this->values = LinkedList<int>::of(1, 2, 3);

    this->values = this->values;

    expectElements(this->values, std::vector<int>{1, 2, 3});
}

TEST_F(LinkedListTests, MoveAssignLeavesTheSourceEmpty)
{
    this->values = LinkedList<int>::of(1, 2, 3);
    LinkedList<int> other = LinkedList<int>::of(9);

    other = static_cast<LinkedList<int>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    expectElements(other, std::vector<int>{1, 2, 3});
}

TEST_F(LinkedListTests, MoveAssignToSelfKeepsElements)
{
    this->values = LinkedList<int>::of(1, 2, 3);

    this->values = static_cast<LinkedList<int>&&>(this->values);

    expectElements(this->values, std::vector<int>{1, 2, 3});
}
