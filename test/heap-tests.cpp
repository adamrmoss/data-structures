#include <gtest/gtest.h>

#include <moss/heap.hpp>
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

class HeapTests : public Test
{
protected:
    Heap<Number<int>> values;
};

TEST_F(HeapTests, EmptyHeapHasNoValues)
{
    EXPECT_EQ(this->values.count(), 0);
    EXPECT_TRUE(this->values.isEmpty());
}

TEST_F(HeapTests, PeekReadsTheLowestValue)
{
    this->values.add(Number<int>(4));
    this->values.add(Number<int>(1));
    this->values.add(Number<int>(3));

    EXPECT_EQ(this->values.peek().value(), 1);
    EXPECT_EQ(this->values.count(), 3);
}

TEST_F(HeapTests, RemoveTakesValuesFromLowestToHighest)
{
    this->values.add(Number<int>(4));
    this->values.add(Number<int>(1));
    this->values.add(Number<int>(3));
    this->values.add(Number<int>(2));

    EXPECT_EQ(this->values.remove().value(), 1);
    EXPECT_EQ(this->values.remove().value(), 2);
    EXPECT_EQ(this->values.remove().value(), 3);
    EXPECT_EQ(this->values.remove().value(), 4);
    EXPECT_TRUE(this->values.isEmpty());
}

TEST_F(HeapTests, DuplicateValuesStayInTheHeap)
{
    this->values.add(Number<int>(2));
    this->values.add(Number<int>(2));
    this->values.add(Number<int>(1));

    EXPECT_EQ(this->values.count(), 3);
    EXPECT_EQ(this->values.remove().value(), 1);
    EXPECT_EQ(this->values.remove().value(), 2);
    EXPECT_EQ(this->values.remove().value(), 2);
}

TEST_F(HeapTests, RemoveOnEmptyThrows)
{
    expectException(
        [&]()
        {
            this->values.remove();
        },
        "empty"
    );
}

TEST_F(HeapTests, PeekOnEmptyThrows)
{
    expectException(
        [&]()
        {
            this->values.peek();
        },
        "empty"
    );
}

TEST_F(HeapTests, GrowthKeepsTheLowestValueFirst)
{
    for (int value = 20; value >= 1; value--)
    {
        this->values.add(Number<int>(value));
    }

    EXPECT_EQ(this->values.count(), 20);

    for (int value = 1; value <= 20; value++)
    {
        EXPECT_EQ(this->values.remove().value(), value);
    }
}

TEST_F(HeapTests, CopyMatchesAndIsSeparate)
{
    this->values.add(Number<int>(2));
    this->values.add(Number<int>(1));
    auto copy = this->values;

    copy.add(Number<int>(0));

    EXPECT_EQ(this->values.count(), 2);
    EXPECT_EQ(this->values.peek().value(), 1);
    EXPECT_EQ(copy.peek().value(), 0);
}

TEST_F(HeapTests, MoveLeavesTheSourceEmpty)
{
    this->values.add(Number<int>(1));
    auto taken = static_cast<Heap<Number<int>>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_EQ(taken.peek().value(), 1);
}

TEST_F(HeapTests, AssignReplacesValues)
{
    Heap<Number<int>> other;
    this->values.add(Number<int>(1));
    other.add(Number<int>(9));

    other = this->values;

    EXPECT_EQ(other.peek().value(), 1);
    EXPECT_EQ(other.count(), 1);
}

TEST_F(HeapTests, AssignToSelfKeepsValues)
{
    this->values.add(Number<int>(1));

    this->values = this->values;

    EXPECT_EQ(this->values.peek().value(), 1);
}

TEST_F(HeapTests, MoveAssignLeavesTheSourceEmpty)
{
    Heap<Number<int>> other;
    this->values.add(Number<int>(1));
    other.add(Number<int>(9));

    other = static_cast<Heap<Number<int>>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_EQ(other.peek().value(), 1);
}

TEST_F(HeapTests, MoveAssignToSelfKeepsValues)
{
    this->values.add(Number<int>(1));

    this->values = static_cast<Heap<Number<int>>&&>(this->values);

    EXPECT_EQ(this->values.peek().value(), 1);
}

TEST_F(HeapTests, StringValuesLeaveInOrder)
{
    Heap<String> words;
    words.add(String("oak"));
    words.add(String("ash"));
    words.add(String("elm"));

    EXPECT_STREQ(words.remove().encode(), "ash");
    EXPECT_STREQ(words.remove().encode(), "elm");
    EXPECT_STREQ(words.remove().encode(), "oak");
}

TEST_F(HeapTests, EqualsHashAndToString)
{
    this->values.add(Number<int>(3));
    this->values.add(Number<int>(1));
    this->values.add(Number<int>(2));

    Heap<Number<int>> same;
    same.add(Number<int>(3));
    same.add(Number<int>(1));
    same.add(Number<int>(2));

    Heap<Number<int>> empty;

    EXPECT_EQ(this->values, same);
    EXPECT_NE(this->values, empty);
    EXPECT_EQ(this->values.hash(), same.hash());
    EXPECT_STREQ(this->values.toString().encode(), "[1, 3, 2]");
    EXPECT_STREQ(empty.toString().encode(), "[]");
}
