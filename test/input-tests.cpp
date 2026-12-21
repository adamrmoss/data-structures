#include <stdio.h>

#include <gtest/gtest.h>

#include <moss/input.hpp>
#include <moss/output.hpp>
#include <moss/string.hpp>

using namespace moss;
using namespace testing;

class InputTests : public Test
{
};

TEST_F(InputTests, MemoryReadsLinesAndReportsEnd)
{
    auto in = Input::memory(String("first\nsecond\r\nthird"));

    EXPECT_FALSE(in.isEnd());
    EXPECT_STREQ(in.readLine().encode(), "first");
    EXPECT_STREQ(in.readLine().encode(), "second");
    EXPECT_STREQ(in.readLine().encode(), "third");
    EXPECT_TRUE(in.isEnd());
}

TEST_F(InputTests, MemoryReadsBytes)
{
    auto in = Input::memory(String("abcdef"));
    char buffer[5];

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
}

TEST_F(InputTests, FileReadsLinesWrittenByOutput)
{
    String path = "/tmp/moss-input-test.txt";

    {
        auto out = Output::file(path);
        out << "alpha\nbeta\n";
    }

    auto in = Input::file(path);
    EXPECT_STREQ(in.readLine().encode(), "alpha");
    EXPECT_STREQ(in.readLine().encode(), "beta");
    EXPECT_STREQ(in.readLine().encode(), "");
    EXPECT_TRUE(in.isEnd());

    remove(path.encode());
}

TEST_F(InputTests, MissingFileThrowsException)
{
    try
    {
        auto in = Input::file(String("/tmp/moss-does-not-exist-999999.txt"));
        FAIL();
    }
    catch (const Exception& error)
    {
        EXPECT_STREQ(error.message(), "file");
    }
}
