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
    String empty;
    Character letter = 'A';
    Character snowman = 0x2603;
    auto integer = Number<int>(42);
    auto negative = Number<int>(-9);
    auto fraction = Number<double>(1.5);
    auto error = Exception("index");

    EXPECT_STREQ(text.toString().encode(), "moss");
    EXPECT_STREQ(empty.toString().encode(), "");
    EXPECT_STREQ(letter.toString().encode(), "A");
    EXPECT_STREQ(snowman.toString().encode(), "\xE2\x98\x83");
    EXPECT_STREQ(integer.toString().encode(), "42");
    EXPECT_STREQ(negative.toString().encode(), "-9");
    EXPECT_STREQ(fraction.toString().encode(), "1.5");
    EXPECT_STREQ(error.toString().encode(), "index");
}

TEST_F(ObjectTests, ObjectBaseForwardsEqualityHashAndToString)
{
    auto left = Number<int>(7);
    auto right = Number<int>(7);
    auto other = Number<int>(8);
    const Object<Number<int>>& base = left;

    EXPECT_TRUE(base == right);
    EXPECT_TRUE(base != other);
    EXPECT_EQ(base.hash(), right.hash());
    EXPECT_STREQ(base.toString().encode(), "7");
}

TEST_F(ObjectTests, StringOfFormatsAllPrimitivesCharactersExceptionsAndPairs)
{
    Pair<String, int> entry = {String("Ada"), 36};
    auto error = Exception("empty");

    EXPECT_STREQ(String::of(String("hi")).encode(), "hi");
    EXPECT_STREQ(String::of(Character(0x1F600)).encode(), "\xF0\x9F\x98\x80");
    EXPECT_STREQ(String::of("raw").encode(), "raw");
    EXPECT_STREQ(String::of(true).encode(), "true");
    EXPECT_STREQ(String::of(false).encode(), "false");
    EXPECT_STREQ(String::of('Z').encode(), "Z");
    EXPECT_STREQ(String::of(-7).encode(), "-7");
    EXPECT_STREQ(String::of(-100000L).encode(), "-100000");
    EXPECT_STREQ(String::of(-200000LL).encode(), "-200000");
    EXPECT_STREQ(String::of(9U).encode(), "9");
    EXPECT_STREQ(String::of(100000UL).encode(), "100000");
    EXPECT_STREQ(String::of(200000ULL).encode(), "200000");
    EXPECT_STREQ(String::of(2.5f).encode(), "2.5");
    EXPECT_STREQ(String::of(3.25).encode(), "3.25");
    EXPECT_STREQ(String::of(error).encode(), "empty");
    EXPECT_STREQ(String::of(Number<int>(11)).encode(), "11");
    EXPECT_STREQ(String::of(entry).encode(), "(Ada, 36)");
}

TEST_F(ObjectTests, ArrayListEqualsHashAndToString)
{
    ArrayList<int> emptyLeft;
    ArrayList<int> emptyRight;
    auto left = ArrayList<int>::of(1, 2, 3);
    auto right = ArrayList<int>::of(1, 2, 3);
    auto reordered = ArrayList<int>::of(1, 3, 2);
    auto shorter = ArrayList<int>::of(1, 2);

    EXPECT_EQ(emptyLeft, emptyRight);
    EXPECT_EQ(emptyLeft.hash(), emptyRight.hash());
    EXPECT_STREQ(emptyLeft.toString().encode(), "[]");

    EXPECT_EQ(left, right);
    EXPECT_NE(left, reordered);
    EXPECT_NE(left, shorter);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "[1, 2, 3]");
}

TEST_F(ObjectTests, LinkedListEqualsHashAndToString)
{
    LinkedList<int> empty;
    auto left = LinkedList<int>::of(4, 5);
    auto right = LinkedList<int>::of(4, 5);
    auto differentElement = LinkedList<int>::of(4, 6);
    auto differentLength = LinkedList<int>::of(4);

    EXPECT_STREQ(empty.toString().encode(), "[]");
    EXPECT_EQ(left, right);
    EXPECT_NE(left, differentElement);
    EXPECT_NE(left, differentLength);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "[4, 5]");
}

TEST_F(ObjectTests, NestedArrayListToStringAndEquality)
{
    ArrayList<ArrayList<int>> left;
    left.push(ArrayList<int>::of(1, 2));
    left.push(ArrayList<int>::of(3));

    ArrayList<ArrayList<int>> right;
    right.push(ArrayList<int>::of(1, 2));
    right.push(ArrayList<int>::of(3));

    EXPECT_EQ(left, right);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "[[1, 2], [3]]");
}

TEST_F(ObjectTests, GridEqualsHashAndToString)
{
    auto empty = Grid<int>(0, 0);
    auto zeroCols = Grid<int>(2, 0);
    auto left = Grid<int>(2, 2);
    left(0, 0) = 1;
    left(0, 1) = 2;
    left(1, 0) = 3;
    left(1, 1) = 4;

    auto right = left;
    auto differentCell = left;
    differentCell(1, 1) = 9;
    auto differentShape = Grid<int>(1, 4);

    EXPECT_STREQ(empty.toString().encode(), "[]");
    EXPECT_STREQ(zeroCols.toString().encode(), "[[], []]");
    EXPECT_EQ(left, right);
    EXPECT_NE(left, differentCell);
    EXPECT_NE(left, differentShape);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "[[1, 2], [3, 4]]");
}

TEST_F(ObjectTests, HeapEqualsHashAndToString)
{
    Heap<int> empty;
    Heap<int> left;
    left.add(3);
    left.add(1);
    left.add(2);

    Heap<int> right;
    right.add(3);
    right.add(1);
    right.add(2);

    Heap<int> different;
    different.add(1);
    different.add(4);

    EXPECT_STREQ(empty.toString().encode(), "[]");
    EXPECT_EQ(left, right);
    EXPECT_NE(left, different);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "[1, 3, 2]");
}

TEST_F(ObjectTests, FiniteSetEqualsHashAndToString)
{
    auto empty = FiniteSet(4);
    auto left = FiniteSet(5);
    left.add(2);
    left.add(0);

    auto right = FiniteSet(8);
    right.add(0);
    right.add(2);

    auto outOfRange = FiniteSet(10);
    outOfRange.add(0);
    outOfRange.add(9);

    auto differentCount = FiniteSet(5);
    differentCount.add(0);

    EXPECT_STREQ(empty.toString().encode(), "{}");
    EXPECT_EQ(left, right);
    EXPECT_NE(left, outOfRange);
    EXPECT_NE(outOfRange, left);
    EXPECT_NE(left, differentCount);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "{0, 2}");
}

TEST_F(ObjectTests, TreeSetEqualsHashAndToString)
{
    TreeSet<Number<int>> empty;
    TreeSet<Number<int>> left;
    left.add(Number<int>(3));
    left.add(Number<int>(1));
    left.add(Number<int>(2));

    TreeSet<Number<int>> right;
    right.add(Number<int>(2));
    right.add(Number<int>(3));
    right.add(Number<int>(1));

    TreeSet<Number<int>> sameCountDifferent;
    sameCountDifferent.add(Number<int>(1));
    sameCountDifferent.add(Number<int>(2));
    sameCountDifferent.add(Number<int>(9));

    TreeSet<Number<int>> shorter;
    shorter.add(Number<int>(1));

    EXPECT_STREQ(empty.toString().encode(), "{}");
    EXPECT_EQ(left, right);
    EXPECT_NE(left, sameCountDifferent);
    EXPECT_NE(left, shorter);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "{1, 2, 3}");
}

TEST_F(ObjectTests, HashSetEqualsHashAndToString)
{
    HashSet<Number<int>> empty;
    HashSet<Number<int>> left;
    left.add(Number<int>(1));
    left.add(Number<int>(2));

    HashSet<Number<int>> right;
    right.add(Number<int>(2));
    right.add(Number<int>(1));

    HashSet<Number<int>> sameCountDifferent;
    sameCountDifferent.add(Number<int>(1));
    sameCountDifferent.add(Number<int>(3));

    HashSet<Number<int>> single;
    single.add(Number<int>(1));

    EXPECT_STREQ(empty.toString().encode(), "{}");
    EXPECT_EQ(left, right);
    EXPECT_NE(left, sameCountDifferent);
    EXPECT_NE(left, single);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(single.toString().encode(), "{1}");
}

TEST_F(ObjectTests, BinarySearchTreeEqualsHashAndToString)
{
    BinarySearchTree<String, Number<int>> empty;
    BinarySearchTree<String, Number<int>> left;
    left[String("Alan")] = Number<int>(41);
    left[String("Ada")] = Number<int>(36);

    BinarySearchTree<String, Number<int>> right;
    right[String("Ada")] = Number<int>(36);
    right[String("Alan")] = Number<int>(41);

    BinarySearchTree<String, Number<int>> differentValue;
    differentValue[String("Ada")] = Number<int>(36);
    differentValue[String("Alan")] = Number<int>(99);

    BinarySearchTree<String, Number<int>> differentKey;
    differentKey[String("Ada")] = Number<int>(36);
    differentKey[String("Grace")] = Number<int>(41);

    EXPECT_STREQ(empty.toString().encode(), "{}");
    EXPECT_EQ(left, right);
    EXPECT_NE(left, differentValue);
    EXPECT_NE(left, differentKey);
    EXPECT_NE(left, empty);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(left.toString().encode(), "{Ada: 36, Alan: 41}");
}

TEST_F(ObjectTests, HashTableEqualsHashAndToString)
{
    HashTable<String, Number<int>> empty;
    HashTable<String, Number<int>> left;
    left[String("Ada")] = Number<int>(36);
    left[String("Alan")] = Number<int>(41);

    HashTable<String, Number<int>> right;
    right[String("Alan")] = Number<int>(41);
    right[String("Ada")] = Number<int>(36);

    HashTable<String, Number<int>> differentValue;
    differentValue[String("Ada")] = Number<int>(36);
    differentValue[String("Alan")] = Number<int>(99);

    HashTable<String, Number<int>> differentKey;
    differentKey[String("Ada")] = Number<int>(36);
    differentKey[String("Grace")] = Number<int>(41);

    HashTable<String, Number<int>> single;
    single[String("Ada")] = Number<int>(36);

    EXPECT_STREQ(empty.toString().encode(), "{}");
    EXPECT_EQ(left, right);
    EXPECT_NE(left, differentValue);
    EXPECT_NE(left, differentKey);
    EXPECT_NE(left, single);
    EXPECT_EQ(left.hash(), right.hash());
    EXPECT_STREQ(single.toString().encode(), "{Ada: 36}");
}
