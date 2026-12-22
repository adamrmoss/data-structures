#include <stdio.h>

#include <gtest/gtest.h>

#include <moss/array-list.hpp>
#include <moss/binary-search-tree.hpp>
#include <moss/character.hpp>
#include <moss/exception.hpp>
#include <moss/finite-set.hpp>
#include <moss/grid.hpp>
#include <moss/hash-set.hpp>
#include <moss/hash-table.hpp>
#include <moss/heap.hpp>
#include <moss/linked-list.hpp>
#include <moss/number.hpp>
#include <moss/output.hpp>
#include <moss/pair.hpp>
#include <moss/string-builder.hpp>
#include <moss/string.hpp>
#include <moss/tree-set.hpp>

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

class OutputTests : public Test
{
};

TEST_F(OutputTests, MemoryStartsEmptyAndGrowsBeyondInitialCapacity)
{
    auto out = Output::memory();
    EXPECT_STREQ(out.text().encode(), "");

    for (int index = 0; index < 100; index++)
    {
        out << "abcd";
    }

    EXPECT_EQ(out.text().count(), 400);
}

TEST_F(OutputTests, WritesAllPrimitivesAndCString)
{
    auto out = Output::memory();
    out << "ok=" << true << '/' << false
        << ", i=" << -3
        << ", l=" << -100000L
        << ", ll=" << -200000LL
        << ", u=" << 4U
        << ", ul=" << 100000UL
        << ", ull=" << 200000ULL
        << ", f=" << 1.5f
        << ", d=" << 3.25
        << '!';

    EXPECT_STREQ(
        out.text().encode(),
        "ok=true/false, i=-3, l=-100000, ll=-200000, u=4, ul=100000, ull=200000, f=1.5, d=3.25!"
    );
}

TEST_F(OutputTests, WriteRawBytesAndValidation)
{
    auto out = Output::memory();
    out.write(nullptr, 0);
    out.write("abcdef", 3);
    out.write("xy");

    EXPECT_STREQ(out.text().encode(), "abcxy");

    expectException([&]() { out.write(nullptr, 2); }, "data");
    expectException([&]() { out.write(static_cast<const char*>(nullptr)); }, "text");
}

TEST_F(OutputTests, WritesScalarsPairsExceptionsAndAllConcreteCollections)
{
    auto out = Output::memory();
    auto array = ArrayList<int>::of(1, 2);
    auto linked = LinkedList<int>::of(3, 4);
    auto grid = Grid<int>(2, 2);
    grid(0, 0) = 1;
    grid(0, 1) = 2;
    grid(1, 0) = 3;
    grid(1, 1) = 4;

    Heap<int> heap;
    heap.add(2);
    heap.add(1);

    auto finite = FiniteSet(4);
    finite.add(0);
    finite.add(3);

    HashSet<Number<int>> hashSet;
    hashSet.add(Number<int>(9));

    HashTable<String, Number<int>> hashTable;
    hashTable[String("Ada")] = Number<int>(36);

    StringBuilder builder;
    builder.append("built");

    Pair<String, int> entry = {String("Ada"), 36};
    auto error = Exception("index");

    out << String("moss") << ' ' << Character('!') << ' ' << Number<int>(42)
        << ' ' << array << ' ' << linked << ' ' << grid << ' ' << heap
        << ' ' << finite << ' ' << hashSet << ' ' << hashTable
        << ' ' << builder << ' ' << entry << ' ' << error;

    EXPECT_STREQ(
        out.text().encode(),
        "moss ! 42 [1, 2] [3, 4] [[1, 2], [3, 4]] [1, 2] {0, 3} {9} {Ada: 36} built (Ada, 36) index"
    );
}

TEST_F(OutputTests, WritesPolymorphicListAndConcreteSetsAndTrees)
{
    auto out = Output::memory();
    auto listValues = ArrayList<int>::of(7, 8);
    const List<int>& listRef = listValues;

    TreeSet<Number<int>> setValues;
    setValues.add(Number<int>(2));
    setValues.add(Number<int>(1));

    BinarySearchTree<String, Number<int>> dictValues;
    dictValues[String("Ada")] = Number<int>(36);

    out << listRef << " " << setValues << " " << dictValues;

    EXPECT_STREQ(out.text().encode(), "[7, 8] {1, 2} {Ada: 36}");
}

TEST_F(OutputTests, MoveTransfersOwnershipAndMovedFromRejectsWrite)
{
    auto source = Output::memory();
    source << "one";

    auto moved = static_cast<Output&&>(source);
    moved << "two";
    EXPECT_STREQ(moved.text().encode(), "onetwo");
    expectException([&]() { source.write("x"); }, "write");

    auto target = Output::memory();
    target << "old";
    target = static_cast<Output&&>(moved);
    EXPECT_STREQ(target.text().encode(), "onetwo");

    target = static_cast<Output&&>(target);
    EXPECT_STREQ(target.text().encode(), "onetwo");
}

TEST_F(OutputTests, StandardErrorAndNonMemoryTextRejection)
{
    auto out = Output::standard();
    auto err = Output::error();
    out.flush();
    err.flush();

    expectException([&]() { out.text(); }, "memory");
    expectException([&]() { err.text(); }, "memory");
}

TEST_F(OutputTests, FileWritesClosesAndRejectsBadPath)
{
    String path = "/tmp/moss-output-test.txt";

    {
        auto out = Output::file(path);
        expectException([&]() { out.text(); }, "memory");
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

    expectException(
        [&]() { auto bad = Output::file(String("/tmp/moss-no-such-dir-999999/file.txt")); },
        "file"
    );
}
