#include <stddef.h>

#include <gtest/gtest.h>

#include <moss/grid.hpp>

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

class GridTests : public Test
{
protected:
    Grid<int> values = Grid<int>(3, 4);
};

TEST_F(GridTests, ConstructionStoresDimensionsAndDefaultCells)
{
    EXPECT_EQ(this->values.rows(), 3);
    EXPECT_EQ(this->values.columns(), 4);
    EXPECT_FALSE(this->values.isEmpty());

    for (size_t row = 0; row < this->values.rows(); row++)
    {
        for (size_t column = 0; column < this->values.columns(); column++)
        {
            EXPECT_EQ(this->values(row, column), 0);
        }
    }
}

TEST_F(GridTests, CallOperatorReadsAndWritesACell)
{
    this->values(1, 2) = 9;

    EXPECT_EQ(this->values(1, 2), 9);
    EXPECT_EQ(this->values(0, 0), 0);
    EXPECT_EQ(this->values(2, 3), 0);
}

TEST_F(GridTests, ConstCallOperatorReadsACell)
{
    this->values(1, 2) = 9;
    const auto& frozen = this->values;

    EXPECT_EQ(frozen(1, 2), 9);
}

TEST_F(GridTests, RowPastTheLastRowThrows)
{
    expectException(
        [&]()
        {
            this->values(3, 0) = 1;
        },
        "index"
    );
}

TEST_F(GridTests, ColumnPastTheLastColumnThrows)
{
    expectException(
        [&]()
        {
            this->values(0, 4) = 1;
        },
        "index"
    );
}

TEST_F(GridTests, ConstOutOfRangeIndexThrows)
{
    const auto& frozen = this->values;

    expectException(
        [&]()
        {
            frozen(3, 0);
        },
        "index"
    );
    expectException(
        [&]()
        {
            frozen(0, 4);
        },
        "index"
    );
}

TEST_F(GridTests, ZeroRowsIsEmpty)
{
    auto empty = Grid<int>(0, 4);

    EXPECT_EQ(empty.rows(), 0);
    EXPECT_EQ(empty.columns(), 4);
    EXPECT_TRUE(empty.isEmpty());
    expectException(
        [&]()
        {
            empty(0, 0);
        },
        "index"
    );
}

TEST_F(GridTests, ZeroColumnsIsEmpty)
{
    auto empty = Grid<int>(3, 0);

    EXPECT_EQ(empty.rows(), 3);
    EXPECT_EQ(empty.columns(), 0);
    EXPECT_TRUE(empty.isEmpty());
    expectException(
        [&]()
        {
            empty(0, 0);
        },
        "index"
    );
}

TEST_F(GridTests, CopyMatchesAndIsSeparate)
{
    this->values(1, 2) = 9;
    auto copy = this->values;

    EXPECT_EQ(copy.rows(), 3);
    EXPECT_EQ(copy.columns(), 4);
    EXPECT_EQ(copy(1, 2), 9);

    copy(1, 2) = 4;
    copy(0, 0) = 7;

    EXPECT_EQ(this->values(1, 2), 9);
    EXPECT_EQ(this->values(0, 0), 0);
    EXPECT_EQ(copy(1, 2), 4);
    EXPECT_EQ(copy(0, 0), 7);
}

TEST_F(GridTests, MoveLeavesTheSourceEmpty)
{
    this->values(1, 2) = 9;
    auto taken = static_cast<Grid<int>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_EQ(this->values.rows(), 0);
    EXPECT_EQ(this->values.columns(), 0);
    EXPECT_EQ(taken.rows(), 3);
    EXPECT_EQ(taken.columns(), 4);
    EXPECT_EQ(taken(1, 2), 9);
}

TEST_F(GridTests, AssignReplacesCells)
{
    auto other = Grid<int>(1, 1);
    this->values(1, 2) = 9;
    other(0, 0) = 4;

    other = this->values;

    EXPECT_EQ(other.rows(), 3);
    EXPECT_EQ(other.columns(), 4);
    EXPECT_EQ(other(1, 2), 9);
    EXPECT_EQ(this->values(1, 2), 9);
}

TEST_F(GridTests, AssignToSelfKeepsCells)
{
    this->values(1, 2) = 9;

    this->values = this->values;

    EXPECT_EQ(this->values(1, 2), 9);
}

TEST_F(GridTests, MoveAssignLeavesTheSourceEmpty)
{
    auto other = Grid<int>(1, 1);
    this->values(1, 2) = 9;
    other(0, 0) = 4;

    other = static_cast<Grid<int>&&>(this->values);

    EXPECT_TRUE(this->values.isEmpty());
    EXPECT_EQ(other.rows(), 3);
    EXPECT_EQ(other.columns(), 4);
    EXPECT_EQ(other(1, 2), 9);
}

TEST_F(GridTests, MoveAssignToSelfKeepsCells)
{
    this->values(1, 2) = 9;

    this->values = static_cast<Grid<int>&&>(this->values);

    EXPECT_EQ(this->values(1, 2), 9);
}

TEST_F(GridTests, IteratorWalksEveryCellInRowMajorOrder)
{
    int next = 1;

    for (size_t row = 0; row < this->values.rows(); row++)
    {
        for (size_t column = 0; column < this->values.columns(); column++)
        {
            this->values(row, column) = next;
            next++;
        }
    }

    auto cursor = this->values.begin();
    int expected = 1;

    while (cursor != this->values.end())
    {
        EXPECT_EQ(*cursor, expected);
        ++cursor;
        expected++;
    }

    EXPECT_EQ(expected, 13);
}

TEST_F(GridTests, EmptyIteratorIsAtTheEnd)
{
    auto noRows = Grid<int>(0, 4);
    auto noColumns = Grid<int>(3, 0);

    EXPECT_FALSE(noRows.begin() != noRows.end());
    EXPECT_FALSE(noColumns.begin() != noColumns.end());
}

TEST_F(GridTests, RangeForReadsEveryCellInRowMajorOrder)
{
    int next = 1;

    for (size_t row = 0; row < this->values.rows(); row++)
    {
        for (size_t column = 0; column < this->values.columns(); column++)
        {
            this->values(row, column) = next;
            next++;
        }
    }

    int expected = 1;

    for (auto value : this->values)
    {
        EXPECT_EQ(value, expected);
        expected++;
    }

    EXPECT_EQ(expected, 13);
}

TEST_F(GridTests, MutableIteratorWritesThrough)
{
    for (auto& value : this->values)
    {
        value = 5;
    }

    for (size_t row = 0; row < this->values.rows(); row++)
    {
        for (size_t column = 0; column < this->values.columns(); column++)
        {
            EXPECT_EQ(this->values(row, column), 5);
        }
    }
}

TEST_F(GridTests, ConstIteratorWalksEveryCellInRowMajorOrder)
{
    int next = 1;

    for (size_t row = 0; row < this->values.rows(); row++)
    {
        for (size_t column = 0; column < this->values.columns(); column++)
        {
            this->values(row, column) = next;
            next++;
        }
    }

    const auto& frozen = this->values;
    auto cursor = frozen.begin();
    int expected = 1;

    while (cursor != frozen.end())
    {
        EXPECT_EQ(*cursor, expected);
        ++cursor;
        expected++;
    }

    EXPECT_EQ(expected, 13);
}

TEST_F(GridTests, EqualsHashAndToString)
{
    auto left = Grid<int>(2, 2);
    left(0, 0) = 1;
    left(0, 1) = 2;
    left(1, 0) = 3;
    left(1, 1) = 4;

    auto same = left;
    auto different = left;
    different(0, 1) = 9;

    EXPECT_EQ(left, same);
    EXPECT_NE(left, different);
    EXPECT_NE(left, this->values);
    EXPECT_EQ(left.hash(), same.hash());
    EXPECT_STREQ(left.toString().encode(), "[[1, 2], [3, 4]]");
    EXPECT_STREQ(Grid<int>(0, 0).toString().encode(), "[]");
}
