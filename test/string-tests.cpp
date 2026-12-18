#include <moss/string.hpp>

#include <gtest/gtest.h>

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

class StringTests : public Test
{
protected:
    String text = "A\xE2\x98\x83\xF0\x9F\x98\x80";
};

TEST_F(StringTests, ConstructorCountsCharacters)
{
    EXPECT_EQ(this->text.count(), 3);
    EXPECT_STREQ(this->text.encode(), "A\xE2\x98\x83\xF0\x9F\x98\x80");
}

TEST_F(StringTests, CharacterAtReadsByIndex)
{
    EXPECT_EQ(this->text.characterAt(0).codePoint(), 0x41);
    EXPECT_EQ(this->text.characterAt(1).codePoint(), 0x2603);
    EXPECT_EQ(this->text.characterAt(2).codePoint(), 0x1F600);
}

TEST_F(StringTests, IteratorWalksEveryCharacter)
{
    String::Iterator cursor = this->text.begin();

    for (size_t index = 0; index < this->text.count(); index++)
    {
        EXPECT_EQ((*cursor).codePoint(), this->text.characterAt(index).codePoint());
        ++cursor;
    }

    EXPECT_FALSE(cursor != this->text.end());
}

TEST_F(StringTests, EmptyStringHasNoCharacters)
{
    String empty = "";

    EXPECT_EQ(empty.count(), 0);
    EXPECT_STREQ(empty.encode(), "");
    EXPECT_FALSE(empty.begin() != empty.end());
}

TEST_F(StringTests, CopyMatchesAndIsSeparate)
{
    String copy = this->text;

    EXPECT_EQ(copy, this->text);
    EXPECT_EQ(copy.count(), this->text.count());
    EXPECT_STREQ(copy.encode(), this->text.encode());

    copy = String("app");

    EXPECT_STREQ(copy.encode(), "app");
    EXPECT_STREQ(this->text.encode(), "A\xE2\x98\x83\xF0\x9F\x98\x80");
}

TEST_F(StringTests, MoveLeavesTheSourceEmpty)
{
    String copy = this->text;
    String taken = static_cast<String&&>(copy);

    EXPECT_EQ(copy.count(), 0);
    EXPECT_STREQ(copy.encode(), "");
    EXPECT_EQ(taken, this->text);
    EXPECT_STREQ(taken.encode(), this->text.encode());
}

TEST_F(StringTests, AssignCopies)
{
    String other = "app";

    other = this->text;

    EXPECT_EQ(other, this->text);
    EXPECT_STREQ(this->text.encode(), "A\xE2\x98\x83\xF0\x9F\x98\x80");
}

TEST_F(StringTests, AssignToSelfKeepsTheText)
{
    this->text = this->text;

    EXPECT_EQ(this->text.count(), 3);
    EXPECT_STREQ(this->text.encode(), "A\xE2\x98\x83\xF0\x9F\x98\x80");
}

TEST_F(StringTests, MoveAssignLeavesTheSourceEmpty)
{
    String source = this->text;
    String other = "app";

    other = static_cast<String&&>(source);

    EXPECT_EQ(source.count(), 0);
    EXPECT_STREQ(source.encode(), "");
    EXPECT_EQ(other, this->text);
}

TEST_F(StringTests, MoveAssignToSelfKeepsTheText)
{
    this->text = static_cast<String&&>(this->text);

    EXPECT_EQ(this->text.count(), 3);
    EXPECT_STREQ(this->text.encode(), "A\xE2\x98\x83\xF0\x9F\x98\x80");
}

TEST_F(StringTests, CompareToSubtractsTheFirstDifferingByte)
{
    String early = "a";
    String later = "z";
    String prefix = "app";
    String longer = "apple";
    String snowman = "\xE2\x98\x83";
    String grin = "\xF0\x9F\x98\x80";

    EXPECT_EQ(early.compareTo(later), static_cast<int>('a') - static_cast<int>('z'));
    EXPECT_EQ(later.compareTo(early), static_cast<int>('z') - static_cast<int>('a'));
    EXPECT_EQ(prefix.compareTo(longer), 0 - static_cast<int>('l'));
    EXPECT_EQ(snowman.compareTo(grin), 0xE2 - 0xF0);
    EXPECT_EQ(prefix.compareTo(String("app")), 0);
}

TEST_F(StringTests, OrdersByBytes)
{
    String early = "app";
    String later = "apple";

    EXPECT_LT(early, later);
    EXPECT_GT(later, early);
    EXPECT_LE(early, later);
    EXPECT_LE(early, early);
    EXPECT_GE(later, early);
    EXPECT_GE(later, later);
    EXPECT_EQ(early, String("app"));
    EXPECT_NE(early, later);
}

TEST_F(StringTests, NullTextThrows)
{
    expectException(
        []()
        {
            String missing = nullptr;
        },
        "text"
    );
}

TEST_F(StringTests, IllFormedTextThrows)
{
    expectException(
        []()
        {
            String broken = "\x80";
        },
        "text"
    );
    expectException(
        []()
        {
            String broken = "\xE2\x98";
        },
        "text"
    );
}

TEST_F(StringTests, CharacterAtPastTheEndThrows)
{
    String empty = "";

    expectException(
        [&]()
        {
            empty.characterAt(0);
        },
        "index"
    );
    expectException(
        [&]()
        {
            this->text.characterAt(this->text.count());
        },
        "index"
    );
}
