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

class StringBuilderTests : public Test
{
};

TEST_F(StringBuilderTests, DefaultStartsEmpty)
{
    StringBuilder builder;

    EXPECT_TRUE(builder.isEmpty());
    EXPECT_EQ(builder.count(), 0);
    EXPECT_STREQ(builder.toString().encode(), "");
}

TEST_F(StringBuilderTests, InitialConstructorAppendsText)
{
    auto builder = StringBuilder(String("moss"));

    EXPECT_FALSE(builder.isEmpty());
    EXPECT_EQ(builder.count(), 4);
    EXPECT_STREQ(builder.toString().encode(), "moss");
}

TEST_F(StringBuilderTests, FluentAppendCombinesStringsPrimitivesAndObjects)
{
    StringBuilder builder;
    auto values = ArrayList<int>::of(1, 2);
    Pair<String, int> entry = {String("Ada"), 36};
    auto error = Exception("index");

    builder.append("a=")
        .append(1)
        .append(", b=")
        .append(true)
        .append(", c=")
        .append(Character('Z'))
        .append(", d=")
        .append(values)
        .append(", e=")
        .append(entry)
        .append(", f=")
        .append(error);

    EXPECT_STREQ(builder.toString().encode(), "a=1, b=true, c=Z, d=[1, 2], e=(Ada, 36), f=index");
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

TEST_F(StringBuilderTests, ClearEmptiesBuilderForReuse)
{
    StringBuilder builder;
    builder.append("first").append("second");
    builder.clear();

    EXPECT_TRUE(builder.isEmpty());
    EXPECT_EQ(builder.count(), 0);
    EXPECT_STREQ(builder.toString().encode(), "");

    builder.append("again");
    EXPECT_STREQ(builder.toString().encode(), "again");
}

TEST_F(StringBuilderTests, CopyMoveEqualsAndHash)
{
    StringBuilder left;
    left.append("ab").append("cd");

    auto copy = StringBuilder(left);
    StringBuilder right;
    right.append("a").append("bcd");

    EXPECT_EQ(left, copy);
    EXPECT_EQ(left, right);
    EXPECT_EQ(left.hash(), right.hash());

    auto moved = static_cast<StringBuilder&&>(copy);
    EXPECT_TRUE(copy.isEmpty());
    EXPECT_STREQ(moved.toString().encode(), "abcd");
}

TEST_F(StringBuilderTests, RejectsNullAndInvalidUtf8)
{
    StringBuilder builder;

    try
    {
        builder.append(static_cast<const char*>(nullptr));
        FAIL();
    }
    catch (const Exception& error)
    {
        EXPECT_STREQ(error.message(), "text");
    }

    try
    {
        builder.append("\xFF");
        FAIL();
    }
    catch (const Exception& error)
    {
        EXPECT_STREQ(error.message(), "text");
    }
}
