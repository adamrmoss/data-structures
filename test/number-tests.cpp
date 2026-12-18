#include <moss/number.hpp>

#include <gtest/gtest.h>

using namespace moss;
using namespace testing;

class NumberTests : public Test
{
};

TEST_F(NumberTests, ValueReturnsThePrimitive)
{
    Number<int> number(7);
    Number<double> fraction(1.5);

    EXPECT_EQ(number.value(), 7);
    EXPECT_DOUBLE_EQ(fraction.value(), 1.5);
}

TEST_F(NumberTests, CompareToSubtracts)
{
    Number<int> low(1);
    Number<int> high(4);

    EXPECT_EQ(low.compareTo(high), -3);
    EXPECT_EQ(high.compareTo(low), 3);
    EXPECT_EQ(low.compareTo(low), 0);
}

TEST_F(NumberTests, CompareToSubtractsDoubles)
{
    Number<double> low(1.25);
    Number<double> high(1.5);

    EXPECT_DOUBLE_EQ(low.compareTo(high), -0.25);
    EXPECT_DOUBLE_EQ(high.compareTo(low), 0.25);
    EXPECT_DOUBLE_EQ(low.compareTo(low), 0.0);
}

TEST_F(NumberTests, OrdersByValue)
{
    Number<int> low(1);
    Number<int> high(4);
    Number<double> justUnder(1.1);
    Number<double> justOver(1.2);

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
}
