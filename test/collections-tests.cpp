#include <gtest/gtest.h>

#include <moss/array-list.hpp>
#include <moss/binary-search-tree.hpp>
#include <moss/collections.hpp>
#include <moss/finite-set.hpp>
#include <moss/grid.hpp>
#include <moss/hash-set.hpp>
#include <moss/hash-table.hpp>
#include <moss/heap.hpp>
#include <moss/linked-list.hpp>
#include <moss/number.hpp>
#include <moss/string.hpp>
#include <moss/tree-set.hpp>

using namespace moss;
using namespace testing;

class CollectionsTests : public Test
{
};

TEST_F(CollectionsTests, ToSetAndToHashSetConvertAnyList)
{
    auto array = ArrayList<Number<int>>::of(Number<int>(3), Number<int>(1), Number<int>(3), Number<int>(2));
    auto linked = LinkedList<Number<int>>::of(Number<int>(2), Number<int>(1), Number<int>(2));

    auto ordered = toSet(array);
    auto fromLinked = toSet(linked);
    auto hashed = toHashSet(array);

    EXPECT_STREQ(ordered.toString().encode(), "{1, 2, 3}");
    EXPECT_STREQ(fromLinked.toString().encode(), "{1, 2}");
    EXPECT_EQ(hashed.count(), 3);
    EXPECT_TRUE(hashed.contains(Number<int>(1)));
    EXPECT_TRUE(hashed.contains(Number<int>(2)));
    EXPECT_TRUE(hashed.contains(Number<int>(3)));
}

TEST_F(CollectionsTests, ToListFlattensGridAndDrainsHeapInOrder)
{
    auto grid = Grid<int>(2, 2);
    grid(0, 0) = 1;
    grid(0, 1) = 2;
    grid(1, 0) = 3;
    grid(1, 1) = 4;

    EXPECT_STREQ(toList(grid).toString().encode(), "[1, 2, 3, 4]");

    Heap<int> heap;
    heap.add(5);
    heap.add(1);
    heap.add(3);
    heap.add(2);

    EXPECT_STREQ(toList(heap).toString().encode(), "[1, 2, 3, 5]");
    EXPECT_EQ(heap.count(), 4);
}

TEST_F(CollectionsTests, KeysAndValuesExtractDictionaryParts)
{
    BinarySearchTree<String, Number<int>> tree;
    tree[String("Alan")] = Number<int>(41);
    tree[String("Ada")] = Number<int>(36);

    EXPECT_STREQ(keys(tree).toString().encode(), "[Ada, Alan]");
    EXPECT_STREQ(values(tree).toString().encode(), "[36, 41]");

    HashTable<String, Number<int>> table;
    table[String("Ada")] = Number<int>(36);

    EXPECT_STREQ(keys(table).toString().encode(), "[Ada]");
    EXPECT_STREQ(values(table).toString().encode(), "[36]");
}

TEST_F(CollectionsTests, SetOperatorsUnionIntersectionAndDifference)
{
    TreeSet<Number<int>> leftTree;
    leftTree.add(Number<int>(1));
    leftTree.add(Number<int>(2));

    TreeSet<Number<int>> rightTree;
    rightTree.add(Number<int>(2));
    rightTree.add(Number<int>(3));

    EXPECT_STREQ((leftTree | rightTree).toString().encode(), "{1, 2, 3}");
    EXPECT_STREQ((leftTree & rightTree).toString().encode(), "{2}");
    EXPECT_STREQ((leftTree - rightTree).toString().encode(), "{1}");

    HashSet<Number<int>> leftHash;
    leftHash.add(Number<int>(1));
    leftHash.add(Number<int>(2));

    HashSet<Number<int>> rightHash;
    rightHash.add(Number<int>(2));
    rightHash.add(Number<int>(3));

    EXPECT_EQ((leftHash | rightHash).count(), 3);
    EXPECT_STREQ((leftHash & rightHash).toString().encode(), "{2}");
    EXPECT_STREQ((leftHash - rightHash).toString().encode(), "{1}");

    auto leftFinite = FiniteSet(5);
    leftFinite.add(1);
    leftFinite.add(2);

    auto rightFinite = FiniteSet(5);
    rightFinite.add(2);
    rightFinite.add(3);

    EXPECT_STREQ((leftFinite | rightFinite).toString().encode(), "{1, 2, 3}");
    EXPECT_STREQ((leftFinite & rightFinite).toString().encode(), "{2}");
    EXPECT_STREQ((leftFinite - rightFinite).toString().encode(), "{1}");
}

TEST_F(CollectionsTests, SubsetAndDisjointPredicates)
{
    TreeSet<Number<int>> small;
    small.add(Number<int>(1));

    TreeSet<Number<int>> large;
    large.add(Number<int>(1));
    large.add(Number<int>(2));

    TreeSet<Number<int>> other;
    other.add(Number<int>(3));

    EXPECT_TRUE(isSubset(small, large));
    EXPECT_FALSE(isSubset(large, small));
    EXPECT_TRUE(isDisjoint(small, other));
    EXPECT_FALSE(isDisjoint(small, large));

    auto fSmall = FiniteSet(4);
    fSmall.add(1);

    auto fLarge = FiniteSet(6);
    fLarge.add(1);
    fLarge.add(3);

    auto fOther = FiniteSet(4);
    fOther.add(2);

    EXPECT_TRUE(isSubset(fSmall, fLarge));
    EXPECT_FALSE(isSubset(fLarge, fSmall));
    EXPECT_TRUE(isDisjoint(fSmall, fOther));
    EXPECT_FALSE(isDisjoint(fSmall, fLarge));
}

TEST_F(CollectionsTests, ReverseConcatAndZipLists)
{
    auto left = ArrayList<int>::of(1, 2, 3);
    auto right = LinkedList<String>::of(String("a"), String("b"));

    EXPECT_STREQ(reverse(left).toString().encode(), "[3, 2, 1]");
    EXPECT_STREQ(concat(left, ArrayList<int>::of(4, 5)).toString().encode(), "[1, 2, 3, 4, 5]");
    EXPECT_STREQ(zip(left, right).toString().encode(), "[(1, a), (2, b)]");
    EXPECT_STREQ((left * right).toString().encode(), "[(1, a), (2, b)]");
}

TEST_F(CollectionsTests, CartesianProductOfSets)
{
    TreeSet<Number<int>> numbers;
    numbers.add(Number<int>(1));
    numbers.add(Number<int>(2));

    TreeSet<String> labels;
    labels.add(String("a"));
    labels.add(String("b"));

    EXPECT_STREQ((numbers * labels).toString().encode(), "[(1, a), (1, b), (2, a), (2, b)]");

    auto fLeft = FiniteSet(3);
    fLeft.add(0);
    fLeft.add(2);

    auto fRight = FiniteSet(3);
    fRight.add(1);

    EXPECT_STREQ((fLeft * fRight).toString().encode(), "[(0, 1), (2, 1)]");
}
