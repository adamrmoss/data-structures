#include <moss/array-list.hpp>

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

class ArrayListTests : public Test
{
protected:
    ArrayList<int> values;
};

TEST_F(ArrayListTests, OfPreservesOrder)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);

    expectElements(this->values, std::vector<int>{1, 2, 3, 4, 5});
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

    expectElements(this->values, std::vector<int>{1, 2});
}

TEST_F(ArrayListTests, UnshiftPrepends)
{
    this->values.unshift(1);
    this->values.unshift(0);

    expectElements(this->values, std::vector<int>{0, 1});
}

TEST_F(ArrayListTests, InterleavesBothEnds)
{
    this->values.push(1);
    this->values.unshift(0);
    this->values.push(2);

    expectElements(this->values, std::vector<int>{0, 1, 2});
}

TEST_F(ArrayListTests, PopRemovesTheBack)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);

    EXPECT_EQ(this->values.pop(), 5);
    expectElements(this->values, std::vector<int>{1, 2, 3, 4});
}

TEST_F(ArrayListTests, ShiftSlidesTheRestForward)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);

    EXPECT_EQ(this->values.shift(), 1);
    expectElements(this->values, std::vector<int>{2, 3, 4, 5});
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

    expectElements(list, std::vector<int>{8, 1, 2, 3, 4, 5, 6});
    EXPECT_EQ(list.pop(), 6);
    EXPECT_EQ(list.shift(), 8);
    expectElements(list, std::vector<int>{1, 2, 3, 4, 5});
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

    expectElements(this->values, std::vector<int>{0, 1, 2, 3, 4});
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
            ArrayList<int> empty = ArrayList<int>::of();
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
    ArrayList<int> copy = this->values;

    expectElements(copy, std::vector<int>{1, 2, 3, 4, 5});

    copy[0] = 9;
    copy.push(6);

    expectElements(this->values, std::vector<int>{1, 2, 3, 4, 5});
    expectElements(copy, std::vector<int>{9, 2, 3, 4, 5, 6});
}

TEST_F(ArrayListTests, MoveLeavesTheSourceEmpty)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);
    ArrayList<int> copy = this->values;
    ArrayList<int> taken = static_cast<ArrayList<int>&&>(copy);

    EXPECT_TRUE(copy.isEmpty());
    EXPECT_EQ(copy.count(), 0);
    expectElements(taken, std::vector<int>{1, 2, 3, 4, 5});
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
    ArrayList<int> other = ArrayList<int>::of(9);

    other = this->values;

    expectElements(other, std::vector<int>{1, 2, 3, 4, 5});
    expectElements(this->values, std::vector<int>{1, 2, 3, 4, 5});

    this->values = ArrayList<int>::of(4);

    expectElements(this->values, std::vector<int>{4});
}

TEST_F(ArrayListTests, AssignToSelfKeepsElements)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);

    this->values = this->values;

    expectElements(this->values, std::vector<int>{1, 2, 3, 4, 5});
}

TEST_F(ArrayListTests, MoveAssignLeavesTheSourceEmpty)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);
    ArrayList<int> other = ArrayList<int>::of(9);

    other = static_cast<ArrayList<int>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    expectElements(other, std::vector<int>{1, 2, 3, 4, 5});
}

TEST_F(ArrayListTests, MoveAssignToSelfKeepsElements)
{
    this->values = ArrayList<int>::of(1, 2, 3, 4, 5);

    this->values = static_cast<ArrayList<int>&&>(this->values);

    expectElements(this->values, std::vector<int>{1, 2, 3, 4, 5});
}
