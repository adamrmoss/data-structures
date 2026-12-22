#include <gtest/gtest.h>

#include <moss/character.hpp>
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

static void expectEncoded(const Character& character, const char* bytes, size_t length)
{
    auto encoded = character.encode();

    EXPECT_STREQ(encoded.bytes, bytes);
    EXPECT_EQ(encoded.length, length);
}

class CharacterTests : public Test
{
};

TEST_F(CharacterTests, DefaultStoresTheLowestCodePoint)
{
    Character value;

    EXPECT_EQ(value.codePoint(), 0);
}

TEST_F(CharacterTests, CopyInitializationStoresTheCodePoint)
{
    Character letter = 'A';
    auto copy = letter;

    EXPECT_EQ(letter.codePoint(), 0x41);
    EXPECT_EQ(copy.codePoint(), 0x41);
}

TEST_F(CharacterTests, StoresTheCodePoint)
{
    auto letter = Character('A');
    auto snowman = Character(0x2603);
    auto grin = Character(0x1F600);

    EXPECT_EQ(letter.codePoint(), 0x41);
    EXPECT_EQ(snowman.codePoint(), 0x2603);
    EXPECT_EQ(grin.codePoint(), 0x1F600);
}

TEST_F(CharacterTests, EqualCodePointsShareAHash)
{
    auto left = Character('A');
    auto right = Character('A');
    auto other = Character('Z');

    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_NE(left.hash(), other.hash());
}

TEST_F(CharacterTests, AcceptsTheEndsOfTheCodespace)
{
    auto lowest = Character(Character::MIN_CODE_POINT);
    auto highest = Character(Character::MAX_CODE_POINT);

    EXPECT_EQ(lowest.codePoint(), 0);
    EXPECT_EQ(highest.codePoint(), 0x10FFFF);
    EXPECT_TRUE(Character::isCodePoint(Character::MIN_CODE_POINT));
    EXPECT_TRUE(Character::isCodePoint(Character::MAX_CODE_POINT));
}

TEST_F(CharacterTests, RejectsAValuePastTheCodespace)
{
    EXPECT_FALSE(Character::isCodePoint(Character::MAX_CODE_POINT + 1));
    expectException(
        []()
        {
            auto past = Character(Character::MAX_CODE_POINT + 1);
        },
        "codePoint"
    );
}

TEST_F(CharacterTests, EncodesEachWidth)
{
    expectEncoded(Character(0x00), "", 1);
    expectEncoded(Character(0x7F), "\x7F", 1);
    expectEncoded(Character(0x80), "\xC2\x80", 2);
    expectEncoded(Character(0x7FF), "\xDF\xBF", 2);
    expectEncoded(Character(0x800), "\xE0\xA0\x80", 3);
    expectEncoded(Character(0x2603), "\xE2\x98\x83", 3);
    expectEncoded(Character(0xFFFF), "\xEF\xBF\xBF", 3);
    expectEncoded(Character(0x10000), "\xF0\x90\x80\x80", 4);
    expectEncoded(Character(0x1F600), "\xF0\x9F\x98\x80", 4);
    expectEncoded(Character(0x10FFFF), "\xF4\x8F\xBF\xBF", 4);
}

TEST_F(CharacterTests, EncodesASurrogateAsTheReplacement)
{
    expectEncoded(Character(0xD800), "\xEF\xBF\xBD", 3);
    expectEncoded(Character(0xDFFF), "\xEF\xBF\xBD", 3);
}

TEST_F(CharacterTests, DecodeReadsEachWidth)
{
    const char* texts[] = {
        "\x00",
        "\x7F",
        "\xC2\x80",
        "\xDF\xBF",
        "\xE0\xA0\x80",
        "\xE2\x98\x83",
        "\xED\x9F\xBF",
        "\xEE\x80\x80",
        "\xEF\xBF\xBF",
        "\xF0\x90\x80\x80",
        "\xF0\x9F\x98\x80",
        "\xF4\x8F\xBF\xBF"
    };
    char32_t codePoints[] = {
        0x00,
        0x7F,
        0x80,
        0x7FF,
        0x800,
        0x2603,
        0xD7FF,
        0xE000,
        0xFFFF,
        0x10000,
        0x1F600,
        0x10FFFF
    };

    for (size_t index = 0; index < sizeof codePoints / sizeof codePoints[0]; index++)
    {
        char32_t codePoint = 0;
        size_t length = Character::decode(texts[index], &codePoint);

        EXPECT_EQ(codePoint, codePoints[index]);
        EXPECT_EQ(length, Character(codePoints[index]).encode().length);
    }
}

TEST_F(CharacterTests, DecodeAgreesWithEncode)
{
    char32_t codePoints[] = {0x41, 0x80, 0x2603, 0x1F600, 0x10FFFF};

    for (auto expected : codePoints)
    {
        auto encoded = Character(expected).encode();
        char32_t codePoint = 0;
        size_t length = Character::decode(encoded.bytes, &codePoint);

        EXPECT_EQ(length, encoded.length);
        EXPECT_EQ(codePoint, expected);
    }
}

TEST_F(CharacterTests, DecodeRejectsIllFormedSequences)
{
    const char* texts[] = {
        "\x80",
        "\xC0\x80",
        "\xC1\xBF",
        "\xC2",
        "\xE0\x9F\x80",
        "\xED\xA0\x80",
        "\xE2\x98",
        "\xF0\x8F\xBF\xBF",
        "\xF4\x90\x80\x80",
        "\xF5\x80\x80\x80",
        "\xF0\x9F\x98"
    };

    for (auto text : texts)
    {
        char32_t codePoint = 99;

        EXPECT_EQ(Character::decode(text, &codePoint), 0);
        EXPECT_EQ(codePoint, 99);
    }
}

TEST_F(CharacterTests, CompareToSubtractsCodePoints)
{
    auto low = Character('A');
    auto high = Character('Z');
    auto grin = Character(0x1F600);

    EXPECT_EQ(low.compareTo(high), static_cast<int>('A') - static_cast<int>('Z'));
    EXPECT_EQ(high.compareTo(low), static_cast<int>('Z') - static_cast<int>('A'));
    EXPECT_EQ(low.compareTo(low), 0);
    EXPECT_EQ(low.compareTo(grin), 0x41 - 0x1F600);
}

TEST_F(CharacterTests, OrdersByCodePoint)
{
    auto low = Character('A');
    auto high = Character('Z');

    EXPECT_LT(low, high);
    EXPECT_GT(high, low);
    EXPECT_LE(low, high);
    EXPECT_LE(low, low);
    EXPECT_GE(high, low);
    EXPECT_GE(high, high);
    EXPECT_EQ(low, Character('A'));
    EXPECT_NE(low, high);
}

TEST_F(CharacterTests, RecognizesAsciiWhitespace)
{
    char32_t whitespace[] = {' ', '\t', '\n', '\v', '\f', '\r'};

    for (auto codePoint : whitespace)
    {
        EXPECT_TRUE(Character(codePoint).isAsciiWhitespace());
    }
}

TEST_F(CharacterTests, RejectsOtherCodePointsAsWhitespace)
{
    char32_t others[] = {0x00, 'A', '0', 0x00A0, 0x1680, 0x2028, 0x3000, 0x1F600};

    for (auto codePoint : others)
    {
        EXPECT_FALSE(Character(codePoint).isAsciiWhitespace());
    }
}

TEST_F(CharacterTests, ToStringEncodesCodePointsAndSurrogates)
{
    EXPECT_STREQ(Character('A').toString().encode(), "A");
    EXPECT_STREQ(Character(0x2603).toString().encode(), "\xE2\x98\x83");
    EXPECT_STREQ(Character(0x1F600).toString().encode(), "\xF0\x9F\x98\x80");
    EXPECT_STREQ(Character(0xD800).toString().encode(), "\xEF\xBF\xBD");
}
