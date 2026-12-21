#include <gtest/gtest.h>

#include <moss/linked-list.hpp>
#include <moss/string.hpp>
#include <moss/text.hpp>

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
    auto cursor = this->text.begin();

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

TEST_F(StringTests, DefaultIsEmpty)
{
    String empty;

    EXPECT_EQ(empty.count(), 0);
    EXPECT_STREQ(empty.encode(), "");
    EXPECT_TRUE(empty.isEmpty());
}

TEST_F(StringTests, EqualTextSharesAHash)
{
    String left = "moss";
    String right = "moss";
    String other = "tree";

    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_NE(left.hash(), other.hash());
}

TEST_F(StringTests, RangeForWalksEveryCharacter)
{
    size_t index = 0;

    for (auto value : this->text)
    {
        EXPECT_EQ(value.codePoint(), this->text.characterAt(index).codePoint());
        index++;
    }

    EXPECT_EQ(index, this->text.count());
}

TEST_F(StringTests, CopyInitializationFromText)
{
    String hello = "hello";
    auto copy = hello;

    EXPECT_STREQ(hello.encode(), "hello");
    EXPECT_STREQ(copy.encode(), "hello");
}

TEST_F(StringTests, CopyMatchesAndIsSeparate)
{
    auto copy = this->text;

    EXPECT_EQ(copy, this->text);
    EXPECT_EQ(copy.count(), this->text.count());
    EXPECT_STREQ(copy.encode(), this->text.encode());

    copy = String("app");

    EXPECT_STREQ(copy.encode(), "app");
    EXPECT_STREQ(this->text.encode(), "A\xE2\x98\x83\xF0\x9F\x98\x80");
}

TEST_F(StringTests, MoveLeavesTheSourceEmpty)
{
    auto copy = this->text;
    auto taken = static_cast<String&&>(copy);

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
    auto source = this->text;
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

TEST_F(StringTests, IsEmptyFollowsTheCharacterCount)
{
    EXPECT_FALSE(this->text.isEmpty());
    EXPECT_TRUE(String("").isEmpty());
}

TEST_F(StringTests, CopyKeepsEachCharacterSeparate)
{
    auto copy = this->text;

    EXPECT_EQ(copy.characterAt(0).codePoint(), 0x41);
    EXPECT_EQ(copy.characterAt(1).codePoint(), 0x2603);
    EXPECT_EQ(copy.characterAt(2).codePoint(), 0x1F600);

    copy = String("Z");

    EXPECT_EQ(copy.characterAt(0).codePoint(), static_cast<char32_t>('Z'));
    EXPECT_EQ(this->text.characterAt(1).codePoint(), 0x2603);
}

TEST_F(StringTests, MoveKeepsCharactersAndClearsTheSource)
{
    auto copy = this->text;
    auto taken = static_cast<String&&>(copy);

    EXPECT_EQ(taken.characterAt(1).codePoint(), 0x2603);
    EXPECT_TRUE(copy.isEmpty());
    expectException(
        [&]()
        {
            copy.characterAt(0);
        },
        "index"
    );
}

TEST_F(StringTests, MoveAssignKeepsCharactersAndClearsTheSource)
{
    auto source = this->text;
    String other = "app";

    other = static_cast<String&&>(source);

    EXPECT_EQ(other.characterAt(2).codePoint(), 0x1F600);
    EXPECT_TRUE(source.isEmpty());
    EXPECT_EQ(this->text.characterAt(1).codePoint(), 0x2603);
}

TEST_F(StringTests, StartsWithMatchesAPrefix)
{
    String snowman = "\xE2\x98\x83";

    EXPECT_TRUE(String("apple").startsWith(String("app")));
    EXPECT_TRUE(String("apple").startsWith(String("apple")));
    EXPECT_TRUE(String("apple").startsWith(String("")));
    EXPECT_TRUE(String("").startsWith(String("")));
    EXPECT_FALSE(String("apple").startsWith(String("apple!")));
    EXPECT_FALSE(String("").startsWith(String("a")));
    EXPECT_TRUE(String("apple").startsWith(Character('a')));
    EXPECT_FALSE(String("apple").startsWith(Character('z')));
    EXPECT_FALSE(String("").startsWith(Character('a')));
    EXPECT_TRUE(this->text.startsWith(String("A\xE2\x98\x83")));
    EXPECT_TRUE(snowman.startsWith(Character(0x2603)));
    EXPECT_FALSE(snowman.startsWith(Character(0xE2)));
    EXPECT_FALSE(this->text.startsWith(Character(0xD800)));
}

TEST_F(StringTests, EndsWithMatchesASuffix)
{
    EXPECT_TRUE(String("apple").endsWith(String("ple")));
    EXPECT_TRUE(String("apple").endsWith(String("apple")));
    EXPECT_TRUE(String("apple").endsWith(String("")));
    EXPECT_TRUE(String("").endsWith(String("")));
    EXPECT_FALSE(String("apple").endsWith(String("apple!")));
    EXPECT_FALSE(String("").endsWith(String("e")));
    EXPECT_TRUE(String("apple").endsWith(Character('e')));
    EXPECT_FALSE(String("apple").endsWith(Character('a')));
    EXPECT_FALSE(String("").endsWith(Character('e')));
    EXPECT_TRUE(this->text.endsWith(String("\xF0\x9F\x98\x80")));
    EXPECT_TRUE(this->text.endsWith(Character(0x1F600)));
    EXPECT_FALSE(this->text.endsWith(Character(0xDFFF)));
}

TEST_F(StringTests, IndexOfFindsTheFirstMatch)
{
    String word = "ababa";

    EXPECT_EQ(word.indexOf(String("ba")), 1);
    EXPECT_EQ(word.indexOf(String("ababa")), 0);
    EXPECT_EQ(word.indexOf(String("")), 0);
    EXPECT_EQ(String("").indexOf(String("")), 0);
    EXPECT_EQ(word.indexOf(String("z")), -1);
    EXPECT_EQ(word.indexOf(String("ababa!")), -1);
    EXPECT_EQ(word.indexOf(String("aa")), -1);
    EXPECT_EQ(String("aaa").indexOf(String("aa")), 0);
    EXPECT_EQ(word.indexOf(Character('a')), 0);
    EXPECT_EQ(word.indexOf(Character('b')), 1);
    EXPECT_EQ(word.indexOf(Character('z')), -1);
    EXPECT_EQ(String("").indexOf(Character('a')), -1);
    EXPECT_EQ(this->text.indexOf(String("\xE2\x98\x83")), 1);
    EXPECT_EQ(this->text.indexOf(Character(0x2603)), 1);
    EXPECT_EQ(this->text.indexOf(Character(0xD800)), -1);
}

TEST_F(StringTests, LastIndexOfFindsTheLastMatch)
{
    String word = "aaa";

    EXPECT_EQ(word.lastIndexOf(String("aa")), 1);
    EXPECT_EQ(word.lastIndexOf(String("aaa")), 0);
    EXPECT_EQ(word.lastIndexOf(String("")), 3);
    EXPECT_EQ(String("").lastIndexOf(String("")), 0);
    EXPECT_EQ(word.lastIndexOf(String("z")), -1);
    EXPECT_EQ(word.lastIndexOf(String("aaaa")), -1);
    EXPECT_EQ(String("ababa").lastIndexOf(Character('a')), 4);
    EXPECT_EQ(word.lastIndexOf(Character('a')), 2);
    EXPECT_EQ(word.lastIndexOf(Character('z')), -1);
    EXPECT_EQ(String("").lastIndexOf(Character('a')), -1);
    EXPECT_EQ(this->text.lastIndexOf(String("\xE2\x98\x83")), 1);
    EXPECT_EQ(this->text.lastIndexOf(Character(0x1F600)), 2);
}

TEST_F(StringTests, ContainsReportsAMatch)
{
    String word = "ababa";

    EXPECT_TRUE(word.contains(String("bab")));
    EXPECT_TRUE(word.contains(String("")));
    EXPECT_TRUE(word.contains(Character('b')));
    EXPECT_FALSE(word.contains(String("z")));
    EXPECT_FALSE(word.contains(Character('z')));
    EXPECT_TRUE(this->text.contains(Character(0x2603)));
    EXPECT_FALSE(this->text.contains(Character(0xD800)));
}

TEST_F(StringTests, SubstringReturnsACharacterRange)
{
    String word = "abcd";
    auto slice = this->text.substring(1, 2);

    expectText(word.substring(1, 3), "bc");
    expectText(word.substring(2), "cd");
    expectText(word.substring(0, 4), "abcd");
    EXPECT_TRUE(word.substring(4).isEmpty());
    EXPECT_TRUE(word.substring(1, 1).isEmpty());
    EXPECT_TRUE(word.substring(0, 0).isEmpty());
    expectText(slice, "\xE2\x98\x83");
    EXPECT_EQ(slice.characterAt(0).codePoint(), 0x2603);
    expectText(this->text, "A\xE2\x98\x83\xF0\x9F\x98\x80");
}

TEST_F(StringTests, SubstringRejectsARangeOutsideTheText)
{
    String word = "ab";

    expectException(
        [&]()
        {
            word.substring(1, 0);
        },
        "index"
    );
    expectException(
        [&]()
        {
            word.substring(0, 3);
        },
        "index"
    );
    expectException(
        [&]()
        {
            word.substring(3);
        },
        "index"
    );
}

TEST_F(StringTests, TrimDropsAsciiWhitespaceAtTheEnds)
{
    expectText(String("  a b  ").trim(), "a b");
    expectText(String("\t\n\v\f\r").trim(), "");
    expectText(String("\t\n\v\f\r x \t").trim(), "x");
    expectText(String("a").trim(), "a");
    expectText(String("").trim(), "");
    expectText(String("\xC2\xA0" "a" "\xC2\xA0").trim(), "\xC2\xA0" "a" "\xC2\xA0");

    String padded = "  hi  ";
    expectText(padded.trim(), "hi");
    expectText(padded, "  hi  ");
}

TEST_F(StringTests, ConcatenatesText)
{
    String hello = "hello";
    String snowman = "\xE2\x98\x83";

    expectText(hello + String(" world"), "hello world");
    expectText(String("") + hello, "hello");
    expectText(hello + String(""), "hello");
    expectText(hello + hello, "hellohello");
    expectText(hello, "hello");
    expectText(hello + "!", "hello!");
    expectText("!" + hello, "!hello");
    expectText(hello + Character('!'), "hello!");
    expectText(Character('!') + hello, "!hello");
    expectText(String("") + Character('A'), "A");
    expectText(Character('A') + String(""), "A");
    expectText(snowman + Character(0x1F600), "\xE2\x98\x83\xF0\x9F\x98\x80");
    expectText(Character(0xD800) + hello, "\xEF\xBF\xBD" "hello");
    expectText(hello + Character(0xDFFF), "hello" "\xEF\xBF\xBD");
    EXPECT_EQ((hello + Character(0xD800)).characterAt(5).codePoint(), 0xFFFD);
}

TEST_F(StringTests, AppendsToThisText)
{
    String value = "";

    value += String("ab");
    expectText(value, "ab");

    value += String("");
    expectText(value, "ab");

    value += Character('c');
    expectText(value, "abc");

    value += value;
    expectText(value, "abcabc");

    value += Character(0x2603);
    expectText(value, "abcabc\xE2\x98\x83");
    EXPECT_EQ(value.characterAt(value.count() - 1).codePoint(), 0x2603);
}

TEST_F(StringTests, RepeatsText)
{
    String word = "ab";
    String snowman = "\xE2\x98\x83";

    expectText(word * 3, "ababab");
    expectText(3 * word, "ababab");
    expectText(word * 1, "ab");
    expectText(1 * word, "ab");
    EXPECT_TRUE((word * 0).isEmpty());
    EXPECT_TRUE((0 * word).isEmpty());
    EXPECT_TRUE((String("") * 4).isEmpty());
    EXPECT_TRUE((4 * String("")).isEmpty());
    expectText(word, "ab");
    expectText(snowman * 2, "\xE2\x98\x83\xE2\x98\x83");
    EXPECT_EQ((snowman * 2).characterAt(1).codePoint(), 0x2603);
}

TEST_F(StringTests, JoinInsertsTheDelimiterBetweenParts)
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

TEST_F(StringTests, SplitBreaksOnADelimiter)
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

    String text = "a,b";
    splitString(text, String(","));
    expectText(text, "a,b");
}

TEST_F(StringTests, SplitOnAnEmptyDelimiterYieldsCharacters)
{
    auto pieces = splitString(this->text, String(""));

    ASSERT_EQ(pieces.count(), 3);
    EXPECT_EQ(pieces[0].characterAt(0).codePoint(), 0x41);
    EXPECT_EQ(pieces[1].characterAt(0).codePoint(), 0x2603);
    EXPECT_EQ(pieces[2].characterAt(0).codePoint(), 0x1F600);
    EXPECT_EQ(splitString(String(""), String("")).count(), 0);
}

TEST_F(StringTests, JoinOfSplitRebuildsTheText)
{
    String csv = "a,b,";
    String words = "A\xE2\x98\x83" "B";

    expectText(joinStrings(splitString(csv, String(",")), String(",")), "a,b,");
    expectText(joinStrings(splitString(words, String("\xE2\x98\x83")), String("\xE2\x98\x83")), "A\xE2\x98\x83" "B");
    expectText(joinStrings(splitString(this->text, String("")), String("")), "A\xE2\x98\x83\xF0\x9F\x98\x80");
    expectText(joinStrings(splitString(String(""), String(",")), String(",")), "");
}
