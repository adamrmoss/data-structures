#include <stddef.h>

#include <gtest/gtest.h>

#include <moss/number.hpp>

using namespace moss;
using namespace testing;

class NumberTests : public Test
{
};

TEST_F(NumberTests, DefaultStoresZero)
{
    Number<int> integer;
    Number<double> fraction;

    EXPECT_EQ(integer.value(), 0);
    EXPECT_DOUBLE_EQ(fraction.value(), 0.0);
}

TEST_F(NumberTests, CopyInitializationStoresThePrimitive)
{
    Number<int> number = 7;
    Number<int> copy = number;
    Number<double> fraction = 1.5;

    EXPECT_EQ(number.value(), 7);
    EXPECT_EQ(copy.value(), 7);
    EXPECT_DOUBLE_EQ(fraction.value(), 1.5);
}

TEST_F(NumberTests, ValueReturnsThePrimitive)
{
    Number<int> number(7);
    Number<double> fraction(1.5);

    EXPECT_EQ(number.value(), 7);
    EXPECT_DOUBLE_EQ(fraction.value(), 1.5);
}

TEST_F(NumberTests, EqualNumbersShareAHash)
{
    Number<int> left(7);
    Number<int> right(7);
    Number<int> other(8);

    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_NE(left.hash(), other.hash());
}

TEST_F(NumberTests, CompareToOrdersIntegers)
{
    Number<int> low(1);
    Number<int> high(4);

    EXPECT_EQ(low.compareTo(high), -1);
    EXPECT_EQ(high.compareTo(low), 1);
    EXPECT_EQ(low.compareTo(low), 0);
}

TEST_F(NumberTests, CompareToOrdersDoubles)
{
    Number<double> low(1.25);
    Number<double> high(1.5);

    EXPECT_EQ(low.compareTo(high), -1);
    EXPECT_EQ(high.compareTo(low), 1);
    EXPECT_EQ(low.compareTo(low), 0);
}

TEST_F(NumberTests, CompareToOrdersUnsignedWithoutWrap)
{
    Number<size_t> low(1);
    Number<size_t> high(2);
    Number<size_t> zero(0);
    Number<size_t> wrapped(static_cast<size_t>(-1));

    EXPECT_EQ(low.compareTo(high), -1);
    EXPECT_EQ(high.compareTo(low), 1);
    EXPECT_EQ(low.compareTo(low), 0);
    EXPECT_LT(low, high);
    EXPECT_EQ(zero.compareTo(wrapped), -1);
    EXPECT_EQ(wrapped.compareTo(zero), 1);
    EXPECT_LT(zero, wrapped);
}

TEST_F(NumberTests, OrdersByValue)
{
    Number<int> low(1);
    Number<int> high(4);
    Number<double> justUnder(1.1);
    Number<double> justOver(1.2);
    Number<size_t> zero(0);
    Number<size_t> one(1);

    EXPECT_LT(low, high);
    EXPECT_GT(high, low);
    EXPECT_LE(low, high);
    EXPECT_LE(low, low);
    EXPECT_GE(high, low);
    EXPECT_GE(high, high);
    EXPECT_EQ(low, Number<int>(1));
    EXPECT_NE(low, high);
    EXPECT_LT(justUnder, justOver);
    EXPECT_NE(justUnder, justOver);
    EXPECT_EQ(Number<double>(1.5), Number<double>(1.5));
    EXPECT_LT(zero, one);
    EXPECT_GT(one, zero);
    EXPECT_EQ(zero, Number<size_t>(0));
}
