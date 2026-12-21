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
#include <moss/object.hpp>
#include <moss/pair.hpp>
#include <moss/string.hpp>
#include <moss/tree-set.hpp>

using namespace moss;
using namespace testing;

class ObjectTests : public Test
{
};

TEST_F(ObjectTests, ScalarToStringFormatsValues)
{
    String text = "moss";
    Character letter = 'A';
    auto integer = Number<int>(42);
    auto fraction = Number<double>(1.5);
    auto error = Exception("index");

    EXPECT_STREQ(text.toString().encode(), "moss");
    EXPECT_STREQ(letter.toString().encode(), "A");
    EXPECT_STREQ(integer.toString().encode(), "42");
    EXPECT_STREQ(fraction.toString().encode(), "1.5");
    EXPECT_STREQ(error.toString().encode(), "index");
}

TEST_F(ObjectTests, StringOfFormatsPrimitivesAndPairs)
{
    Pair<String, int> entry = {String("Ada"), 36};

    EXPECT_STREQ(String::of(true).encode(), "true");
    EXPECT_STREQ(String::of(false).encode(), "false");
    EXPECT_STREQ(String::of('Z').encode(), "Z");
    EXPECT_STREQ(String::of(-7).encode(), "-7");
    EXPECT_STREQ(String::of(entry).encode(), "(Ada, 36)");
}

TEST_F(ObjectTests, ArrayListEqualsHashAndToString)
{
    auto left = ArrayList<int>::of(1, 2, 3);
    auto right = ArrayList<int>::of(1, 2, 3);
    auto different = ArrayList<int>::of(1, 3, 2);

    EXPECT_EQ(left, right);
    EXPECT_NE(left, different);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "[1, 2, 3]");
}

TEST_F(ObjectTests, LinkedListEqualsHashAndToString)
{
    auto left = LinkedList<int>::of(4, 5);
    auto right = LinkedList<int>::of(4, 5);
    auto different = LinkedList<int>::of(4);

    EXPECT_EQ(left, right);
    EXPECT_NE(left, different);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "[4, 5]");
}

TEST_F(ObjectTests, NestedArrayListToString)
{
    ArrayList<ArrayList<int>> nested;
    nested.push(ArrayList<int>::of(1, 2));
    nested.push(ArrayList<int>::of(3));

    EXPECT_STREQ(nested.toString().encode(), "[[1, 2], [3]]");
}

TEST_F(ObjectTests, GridEqualsHashAndToString)
{
    auto left = Grid<int>(2, 2);
    left(0, 0) = 1;
    left(0, 1) = 2;
    left(1, 0) = 3;
    left(1, 1) = 4;

    auto right = left;
    auto different = left;
    different(1, 1) = 9;

    EXPECT_EQ(left, right);
    EXPECT_NE(left, different);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "[[1, 2], [3, 4]]");
}

TEST_F(ObjectTests, HeapEqualsHashAndToString)
{
    Heap<int> left;
    left.add(3);
    left.add(1);
    left.add(2);

    Heap<int> right;
    right.add(3);
    right.add(1);
    right.add(2);

    EXPECT_EQ(left, right);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "[1, 3, 2]");
}

TEST_F(ObjectTests, FiniteSetEqualsHashAndToString)
{
    auto left = FiniteSet(5);
    left.add(2);
    left.add(0);

    auto right = FiniteSet(8);
    right.add(0);
    right.add(2);

    EXPECT_EQ(left, right);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "{0, 2}");
}

TEST_F(ObjectTests, TreeSetEqualsHashAndToString)
{
    TreeSet<Number<int>> left;
    left.add(Number<int>(3));
    left.add(Number<int>(1));
    left.add(Number<int>(2));

    TreeSet<Number<int>> right;
    right.add(Number<int>(2));
    right.add(Number<int>(3));
    right.add(Number<int>(1));

    EXPECT_EQ(left, right);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "{1, 2, 3}");
}

TEST_F(ObjectTests, HashSetEqualsAndHash)
{
    HashSet<Number<int>> left;
    left.add(Number<int>(1));
    left.add(Number<int>(2));

    HashSet<Number<int>> right;
    right.add(Number<int>(2));
    right.add(Number<int>(1));

    HashSet<Number<int>> single;
    single.add(Number<int>(1));

    EXPECT_EQ(left, right);
    EXPECT_NE(left, single);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(single.toString().encode(), "{1}");
}

TEST_F(ObjectTests, BinarySearchTreeEqualsHashAndToString)
{
    BinarySearchTree<String, Number<int>> left;
    left[String("Alan")] = Number<int>(41);
    left[String("Ada")] = Number<int>(36);

    BinarySearchTree<String, Number<int>> right;
    right[String("Ada")] = Number<int>(36);
    right[String("Alan")] = Number<int>(41);

    EXPECT_EQ(left, right);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "{Ada: 36, Alan: 41}");
}

TEST_F(ObjectTests, HashTableEqualsHashAndToString)
{
    HashTable<String, Number<int>> left;
    left[String("Ada")] = Number<int>(36);

    HashTable<String, Number<int>> right;
    right[String("Ada")] = Number<int>(36);

    EXPECT_EQ(left, right);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "{Ada: 36}");
}
