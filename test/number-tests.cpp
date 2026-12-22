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
    auto copy = number;
    Number<double> fraction = 1.5;

    EXPECT_EQ(number.value(), 7);
    EXPECT_EQ(copy.value(), 7);
    EXPECT_DOUBLE_EQ(fraction.value(), 1.5);
}

TEST_F(NumberTests, ValueReturnsThePrimitive)
{
    auto number = Number<int>(7);
    auto fraction = Number<double>(1.5);

    EXPECT_EQ(number.value(), 7);
    EXPECT_DOUBLE_EQ(fraction.value(), 1.5);
}

TEST_F(NumberTests, EqualNumbersShareAHash)
{
    auto left = Number<int>(7);
    auto right = Number<int>(7);
    auto other = Number<int>(8);

    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_NE(left.hash(), other.hash());
}

TEST_F(NumberTests, CompareToOrdersIntegers)
{
    auto low = Number<int>(1);
    auto high = Number<int>(4);

    EXPECT_EQ(low.compareTo(high), -1);
    EXPECT_EQ(high.compareTo(low), 1);
    EXPECT_EQ(low.compareTo(low), 0);
}

TEST_F(NumberTests, CompareToOrdersDoubles)
{
    auto low = Number<double>(1.25);
    auto high = Number<double>(1.5);

    EXPECT_EQ(low.compareTo(high), -1);
    EXPECT_EQ(high.compareTo(low), 1);
    EXPECT_EQ(low.compareTo(low), 0);
}

TEST_F(NumberTests, CompareToOrdersUnsignedWithoutWrap)
{
    auto low = Number<size_t>(1);
    auto high = Number<size_t>(2);
    auto zero = Number<size_t>(0);
    auto wrapped = Number<size_t>(static_cast<size_t>(-1));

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
    auto low = Number<int>(1);
    auto high = Number<int>(4);
    auto justUnder = Number<double>(1.1);
    auto justOver = Number<double>(1.2);
    auto zero = Number<size_t>(0);
    auto one = Number<size_t>(1);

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

TEST_F(NumberTests, ToStringFormatsPrimitiveValue)
{
    EXPECT_STREQ(Number<int>(0).toString().encode(), "0");
    EXPECT_STREQ(Number<int>(-42).toString().encode(), "-42");
    EXPECT_STREQ(Number<size_t>(123).toString().encode(), "123");
    EXPECT_STREQ(Number<double>(1.5).toString().encode(), "1.5");
}
