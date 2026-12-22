#include <gtest/gtest.h>

#include <moss/array-list.hpp>
#include <moss/character.hpp>
#include <moss/exception.hpp>
#include <moss/number.hpp>
#include <moss/pair.hpp>
#include <moss/string-builder.hpp>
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

class StringBuilderTests : public Test
{
};

TEST_F(StringBuilderTests, DefaultAndEmptyInitialStartEmpty)
{
    StringBuilder builder;
    auto fromEmpty = StringBuilder(String());

    EXPECT_TRUE(builder.isEmpty());
    EXPECT_EQ(builder.count(), 0);
    EXPECT_STREQ(builder.toString().encode(), "");
    EXPECT_TRUE(fromEmpty.isEmpty());
    EXPECT_STREQ(fromEmpty.toString().encode(), "");
}

TEST_F(StringBuilderTests, InitialConstructorAndSinglePartFastPath)
{
    auto builder = StringBuilder(String("moss"));

    EXPECT_FALSE(builder.isEmpty());
    EXPECT_EQ(builder.count(), 4);
    EXPECT_STREQ(builder.toString().encode(), "moss");
    EXPECT_STREQ(builder.toString().encode(), "moss");
    EXPECT_EQ(builder.count(), 4);
}

TEST_F(StringBuilderTests, FluentAppendCoversAllPrimitivesAndTypes)
{
    StringBuilder builder;
    auto values = ArrayList<int>::of(1, 2);
    Pair<String, int> entry = {String("Ada"), 36};
    auto error = Exception("index");

    builder.append("b=")
        .append(true)
        .append('/')
        .append(false)
        .append(", i=")
        .append(-5)
        .append(", l=")
        .append(-100000L)
        .append(", ll=")
        .append(-200000LL)
        .append(", u=")
        .append(7U)
        .append(", ul=")
        .append(100000UL)
        .append(", ull=")
        .append(200000ULL)
        .append(", f=")
        .append(1.5f)
        .append(", d=")
        .append(2.25)
        .append(", c=")
        .append(Character('Z'))
        .append(", o=")
        .append(values)
        .append(", p=")
        .append(entry)
        .append(", e=")
        .append(error);

    EXPECT_STREQ(
        builder.toString().encode(),
        "b=true/false, i=-5, l=-100000, ll=-200000, u=7, ul=100000, ull=200000, f=1.5, d=2.25, c=Z, o=[1, 2], p=(Ada, 36), e=index"
    );
}

TEST_F(StringBuilderTests, SkipsEmptyPartsAndCountsUtf8Characters)
{
    StringBuilder builder;
    builder.append("").append("A").append(String()).append("\xE2\x98\x83").append("\xF0\x9F\x98\x80");

    EXPECT_EQ(builder.count(), 3);
    EXPECT_STREQ(builder.toString().encode(), "A\xE2\x98\x83\xF0\x9F\x98\x80");
}

TEST_F(StringBuilderTests, GrowsPastInitialCapacity)
{
    StringBuilder builder;

    for (int index = 0; index < 40; index++)
    {
        builder.append("x");
    }

    EXPECT_EQ(builder.count(), 40);
    EXPECT_EQ(builder.toString().count(), 40);
}

TEST_F(StringBuilderTests, ClearEmptiesBuilderForReuseAcrossGrowth)
{
    StringBuilder builder;

    for (int index = 0; index < 20; index++)
    {
        builder.append("a");
    }

    builder.clear();
    EXPECT_TRUE(builder.isEmpty());
    EXPECT_EQ(builder.count(), 0);
    EXPECT_STREQ(builder.toString().encode(), "");

    for (int index = 0; index < 25; index++)
    {
        builder.append("b");
    }

    EXPECT_EQ(builder.count(), 25);
    EXPECT_EQ(builder.toString().count(), 25);
}

TEST_F(StringBuilderTests, CopyCopyAssignMoveMoveAssignEqualsAndHash)
{
    StringBuilder left;
    left.append("ab").append("cd");

    auto copy = StringBuilder(left);
    copy.append("ef");
    EXPECT_STREQ(left.toString().encode(), "abcd");
    EXPECT_STREQ(copy.toString().encode(), "abcdef");
    EXPECT_NE(left, copy);

    StringBuilder assigned;
    assigned.append("old");
    assigned = left;
    EXPECT_EQ(assigned, left);
    assigned = assigned;
    EXPECT_STREQ(assigned.toString().encode(), "abcd");

    StringBuilder right;
    right.append("a").append("bcd");
    EXPECT_EQ(left, right);
    EXPECT_EQ(left.hash(), right.hash());

    auto moved = static_cast<StringBuilder&&>(assigned);
    EXPECT_TRUE(assigned.isEmpty());
    EXPECT_STREQ(moved.toString().encode(), "abcd");

    StringBuilder moveTarget;
    moveTarget.append("stale");
    moveTarget = static_cast<StringBuilder&&>(moved);
    EXPECT_TRUE(moved.isEmpty());
    EXPECT_STREQ(moveTarget.toString().encode(), "abcd");

    moveTarget = static_cast<StringBuilder&&>(moveTarget);
    EXPECT_STREQ(moveTarget.toString().encode(), "abcd");
}

TEST_F(StringBuilderTests, RejectsNullAndInvalidUtf8)
{
    StringBuilder builder;

    expectException([&]() { builder.append(static_cast<const char*>(nullptr)); }, "text");
    expectException([&]() { builder.append("\xFF"); }, "text");
    EXPECT_TRUE(builder.isEmpty());
}
