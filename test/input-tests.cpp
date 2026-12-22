#include <stdio.h>

#include <gtest/gtest.h>

#include <moss/input.hpp>
#include <moss/output.hpp>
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

class InputTests : public Test
{
};

TEST_F(InputTests, EmptyMemoryStartsAtEnd)
{
    auto in = Input::memory(String());
    char buffer[4];

    EXPECT_TRUE(in.isEnd());
    EXPECT_EQ(in.read(buffer, 4), 0);
    EXPECT_STREQ(in.readLine().encode(), "");
    EXPECT_TRUE(in.isEnd());
}

TEST_F(InputTests, MemoryReadsLinesIncludingBlankCrlfAndUtf8)
{
    auto in = Input::memory(String("first\n\nsecond\r\n\r\nA\xE2\x98\x83\xF0\x9F\x98\x80"));

    EXPECT_FALSE(in.isEnd());
    EXPECT_STREQ(in.readLine().encode(), "first");
    EXPECT_STREQ(in.readLine().encode(), "");
    EXPECT_STREQ(in.readLine().encode(), "second");
    EXPECT_STREQ(in.readLine().encode(), "");
    EXPECT_STREQ(in.readLine().encode(), "A\xE2\x98\x83\xF0\x9F\x98\x80");
    EXPECT_TRUE(in.isEnd());
}

TEST_F(InputTests, ReadLineGrowsPastInitialLineCapacity)
{
    StringBuilder expected;

    for (int index = 0; index < 200; index++)
    {
        expected.append("z");
    }

    auto in = Input::memory(expected.toString() + String("\ntail"));

    EXPECT_EQ(in.readLine(), expected.toString());
    EXPECT_STREQ(in.readLine().encode(), "tail");
    EXPECT_TRUE(in.isEnd());
}

TEST_F(InputTests, MemoryReadsBytesAndValidatesBuffer)
{
    auto in = Input::memory(String("abcdef"));
    char buffer[5];

    EXPECT_EQ(in.read(nullptr, 0), 0);
    expectException([&]() { in.read(nullptr, 2); }, "data");

    size_t first = in.read(buffer, 4);
    buffer[first] = '\0';
    EXPECT_EQ(first, 4);
    EXPECT_STREQ(buffer, "abcd");
    EXPECT_FALSE(in.isEnd());

    size_t second = in.read(buffer, 4);
    buffer[second] = '\0';
    EXPECT_EQ(second, 2);
    EXPECT_STREQ(buffer, "ef");
    EXPECT_TRUE(in.isEnd());
    EXPECT_EQ(in.read(buffer, 4), 0);
}

TEST_F(InputTests, MoveTransfersOwnershipAndLeavesSourceAtEnd)
{
    auto source = Input::memory(String("one\ntwo"));
    EXPECT_STREQ(source.readLine().encode(), "one");

    auto moved = static_cast<Input&&>(source);
    EXPECT_TRUE(source.isEnd());
    char byte = 0;
    EXPECT_EQ(source.read(&byte, 1), 0);

    auto target = Input::memory(String("old"));
    target = static_cast<Input&&>(moved);
    EXPECT_TRUE(moved.isEnd());
    EXPECT_STREQ(target.readLine().encode(), "two");
    EXPECT_TRUE(target.isEnd());

    target = static_cast<Input&&>(target);
    EXPECT_TRUE(target.isEnd());
}

TEST_F(InputTests, StandardInputConstructsWithoutClosingStdin)
{
    auto in = Input::standard();
    EXPECT_EQ(in.read(nullptr, 0), 0);
}

TEST_F(InputTests, FileReadsLinesAndByteChunks)
{
    String path = "/tmp/moss-input-test.txt";

    {
        auto out = Output::file(path);
        out << "alpha\nbeta\n";
    }

    {
        auto in = Input::file(path);
        EXPECT_STREQ(in.readLine().encode(), "alpha");
        EXPECT_STREQ(in.readLine().encode(), "beta");
        EXPECT_STREQ(in.readLine().encode(), "");
        EXPECT_TRUE(in.isEnd());
    }

    {
        auto in = Input::file(path);
        char chunk[6];
        size_t first = in.read(chunk, 5);
        chunk[first] = '\0';
        EXPECT_EQ(first, 5);
        EXPECT_STREQ(chunk, "alpha");

        size_t second = in.read(chunk, 5);
        chunk[second] = '\0';
        EXPECT_EQ(second, 5);
        EXPECT_STREQ(chunk, "\nbeta");
    }

    remove(path.encode());
}

TEST_F(InputTests, MissingFileThrowsException)
{
    expectException(
        [&]() { auto in = Input::file(String("/tmp/moss-does-not-exist-999999.txt")); },
        "file"
    );
}
