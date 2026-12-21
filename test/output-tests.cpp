#include <stdio.h>

#include <gtest/gtest.h>

#include <moss/array-list.hpp>
#include <moss/binary-search-tree.hpp>
#include <moss/character.hpp>
#include <moss/exception.hpp>
#include <moss/grid.hpp>
#include <moss/number.hpp>
#include <moss/output.hpp>
#include <moss/pair.hpp>
#include <moss/string.hpp>
#include <moss/tree-set.hpp>

using namespace moss;
using namespace testing;

class OutputTests : public Test
{
};

TEST_F(OutputTests, MemoryStartsEmpty)
{
    auto out = Output::memory();

    EXPECT_STREQ(out.text().encode(), "");
}

TEST_F(OutputTests, WritesPrimitivesAndCString)
{
    auto out = Output::memory();
    out << "count=" << 3 << ", ok=" << true << ", pi=" << 3.5 << '!';

    EXPECT_STREQ(out.text().encode(), "count=3, ok=true, pi=3.5!");
}

TEST_F(OutputTests, WritesObjectsViaToString)
{
    auto out = Output::memory();
    auto values = ArrayList<int>::of(1, 2, 3);
    String name = "moss";
    Character bang = '!';
    auto answer = Number<int>(42);

    out << name << " " << answer << " " << values << bang;

    EXPECT_STREQ(out.text().encode(), "moss 42 [1, 2, 3]!");
}

TEST_F(OutputTests, WritesPairsAndExceptions)
{
    auto out = Output::memory();
    Pair<String, int> entry = {String("Ada"), 36};
    auto error = Exception("index");

    out << entry << " " << error;

    EXPECT_STREQ(out.text().encode(), "(Ada, 36) index");
}

TEST_F(OutputTests, WritesPolymorphicCollectionInterfaces)
{
    auto out = Output::memory();
    auto listValues = ArrayList<int>::of(7, 8);
    const List<int>& listRef = listValues;

    TreeSet<Number<int>> setValues;
    setValues.add(Number<int>(2));
    setValues.add(Number<int>(1));
    const Set<Number<int>>& setRef = setValues;

    BinarySearchTree<String, Number<int>> dictValues;
    dictValues[String("Ada")] = Number<int>(36);
    const Dictionary<String, Number<int>>& dictRef = dictValues;

    out << listRef << " " << setRef << " " << dictRef;

    EXPECT_STREQ(out.text().encode(), "[7, 8] {1, 2} {Ada: 36}");
}

TEST_F(OutputTests, WritesGrid)
{
    auto out = Output::memory();
    auto grid = Grid<int>(2, 2);
    grid(0, 0) = 1;
    grid(0, 1) = 2;
    grid(1, 0) = 3;
    grid(1, 1) = 4;

    out << grid;

    EXPECT_STREQ(out.text().encode(), "[[1, 2], [3, 4]]");
}

TEST_F(OutputTests, FileWritesAndCloses)
{
    String path = "/tmp/moss-output-test.txt";

    {
        auto out = Output::file(path);
        out << "hello " << 123;
        out.flush();
    }

    FILE* file = fopen(path.encode(), "rb");
    ASSERT_NE(file, nullptr);

    char buffer[32];
    size_t readCount = fread(buffer, 1, sizeof(buffer) - 1, file);
    buffer[readCount] = '\0';
    fclose(file);
    remove(path.encode());

    EXPECT_STREQ(buffer, "hello 123");
}
