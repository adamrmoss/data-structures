#include <gtest/gtest.h>

#include <moss/array-list.hpp>
#include <moss/linked-list.hpp>
#include <moss/string.hpp>
#include <moss/text.hpp>

using namespace moss;
using namespace testing;

static void expectText(const String& text, const char* bytes)
{
    String expected = bytes;

    EXPECT_EQ(text, expected);
    ASSERT_EQ(text.count(), expected.count());

    for (size_t index = 0; index < expected.count(); index++)
    {
        EXPECT_EQ(text.characterAt(index).codePoint(), expected.characterAt(index).codePoint());
    }
}

static void expectParts(const List<String>& parts, const char* const* expected, size_t count)
{
    ASSERT_EQ(parts.count(), count);

    for (size_t index = 0; index < count; index++)
    {
        expectText(parts[index], expected[index]);
    }
}

class TextTests : public Test
{
protected:
    String text = "A\xE2\x98\x83\xF0\x9F\x98\x80";
};

TEST_F(TextTests, JoinInsertsTheDelimiterBetweenParts)
{
    ArrayList<String> parts;
    parts.push(String("a"));
    parts.push(String(""));
    parts.push(String("b"));

    expectText(joinStrings(parts, String(",")), "a,,b");

    ArrayList<String> none;
    EXPECT_TRUE(joinStrings(none, String(",")).isEmpty());

    ArrayList<String> one;
    one.push(String("only"));
    expectText(joinStrings(one, String(",")), "only");

    ArrayList<String> glued;
    glued.push(String("A"));
    glued.push(String("\xF0\x9F\x98\x80"));
    expectText(joinStrings(glued, String("")), "A\xF0\x9F\x98\x80");
    EXPECT_EQ(joinStrings(glued, String("\xE2\x98\x83")).characterAt(1).codePoint(), 0x2603);

    LinkedList<String> linked;
    linked.push(String("a"));
    linked.push(String("b"));
    expectText(joinStrings(linked, String("-")), "a-b");
}

TEST_F(TextTests, SplitBreaksOnADelimiter)
{
    const char* csv[] = {"a", "b", "c"};
    const char* trailing[] = {"a", "b", ""};
    const char* leading[] = {"", "a"};
    const char* gaps[] = {"a", "", "b"};
    const char* halves[] = {"", ""};
    const char* overlap[] = {"", "a"};
    const char* whole[] = {"abc"};
    const char* emptyPiece[] = {""};
    const char* aroundSnowman[] = {"A", "B"};

    expectParts(splitString(String("a,b,c"), String(",")), csv, 3);
    expectParts(splitString(String("a,b,"), String(",")), trailing, 3);
    expectParts(splitString(String(",a"), String(",")), leading, 2);
    expectParts(splitString(String("a,,b"), String(",")), gaps, 3);
    expectParts(splitString(String("a"), String("a")), halves, 2);
    expectParts(splitString(String("aaa"), String("aa")), overlap, 2);
    expectParts(splitString(String("abc"), String(",")), whole, 1);
    expectParts(splitString(String(""), String(",")), emptyPiece, 1);
    expectParts(splitString(String("A\xE2\x98\x83" "B"), String("\xE2\x98\x83")), aroundSnowman, 2);

    String source = "a,b";
    splitString(source, String(","));
    expectText(source, "a,b");
}

TEST_F(TextTests, SplitOnAnEmptyDelimiterYieldsCharacters)
{
    auto pieces = splitString(this->text, String(""));

    ASSERT_EQ(pieces.count(), 3);
    EXPECT_EQ(pieces[0].characterAt(0).codePoint(), 0x41);
    EXPECT_EQ(pieces[1].characterAt(0).codePoint(), 0x2603);
    EXPECT_EQ(pieces[2].characterAt(0).codePoint(), 0x1F600);
    EXPECT_EQ(splitString(String(""), String("")).count(), 0);
}

TEST_F(TextTests, JoinOfSplitRebuildsTheText)
{
    String csv = "a,b,";
    String words = "A\xE2\x98\x83" "B";

    expectText(joinStrings(splitString(csv, String(",")), String(",")), "a,b,");
    expectText(joinStrings(splitString(words, String("\xE2\x98\x83")), String("\xE2\x98\x83")), "A\xE2\x98\x83" "B");
    expectText(joinStrings(splitString(this->text, String("")), String("")), "A\xE2\x98\x83\xF0\x9F\x98\x80");
    expectText(joinStrings(splitString(String(""), String(",")), String(",")), "");
}
