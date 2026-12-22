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

class CollectionsTests : public Test
{
};

TEST_F(CollectionsTests, ToSetAndToHashSetConvertEmptyAndNonEmptyLists)
{
    ArrayList<Number<int>> empty;
    EXPECT_TRUE(toSet(empty).isEmpty());
    EXPECT_TRUE(toHashSet(empty).isEmpty());

    auto array = ArrayList<Number<int>>::of(Number<int>(3), Number<int>(1), Number<int>(3), Number<int>(2));
    auto linked = LinkedList<Number<int>>::of(Number<int>(2), Number<int>(1), Number<int>(2));

    auto ordered = toSet(array);
    auto fromLinked = toSet(linked);
    auto hashedFromArray = toHashSet(array);
    auto hashedFromLinked = toHashSet(linked);

    EXPECT_STREQ(ordered.toString().encode(), "{1, 2, 3}");
    EXPECT_STREQ(fromLinked.toString().encode(), "{1, 2}");
    EXPECT_EQ(hashedFromArray.count(), 3);
    EXPECT_TRUE(hashedFromArray.contains(Number<int>(1)));
    EXPECT_TRUE(hashedFromArray.contains(Number<int>(2)));
    EXPECT_TRUE(hashedFromArray.contains(Number<int>(3)));
    EXPECT_EQ(hashedFromLinked.count(), 2);
    EXPECT_TRUE(hashedFromLinked.contains(Number<int>(1)));
    EXPECT_TRUE(hashedFromLinked.contains(Number<int>(2)));
}

TEST_F(CollectionsTests, ToListCoversGridHeapSetsAndEmptyCollections)
{
    auto emptyGrid = Grid<int>(0, 0);
    Heap<int> emptyHeap;
    auto emptyFinite = FiniteSet(4);
    HashSet<Number<int>> emptyHashSet;
    TreeSet<Number<int>> emptyTreeSet;

    EXPECT_TRUE(toList(emptyGrid).isEmpty());
    EXPECT_TRUE(toList(emptyHeap).isEmpty());
    EXPECT_TRUE(toList(emptyFinite).isEmpty());
    EXPECT_TRUE(toSet(emptyFinite).isEmpty());
    EXPECT_TRUE(toList(emptyHashSet).isEmpty());
    EXPECT_TRUE(toList(emptyTreeSet).isEmpty());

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

TEST_F(CollectionsTests, KeysAndValuesHandleEmptyAndPopulatedDictionaries)
{
    BinarySearchTree<String, Number<int>> emptyTree;
    HashTable<String, Number<int>> emptyTable;

    EXPECT_TRUE(keys(emptyTree).isEmpty());
    EXPECT_TRUE(values(emptyTree).isEmpty());
    EXPECT_TRUE(keys(emptyTable).isEmpty());
    EXPECT_TRUE(values(emptyTable).isEmpty());

    BinarySearchTree<String, Number<int>> tree;
    tree[String("Alan")] = Number<int>(41);
    tree[String("Ada")] = Number<int>(36);

    EXPECT_STREQ(keys(tree).toString().encode(), "[Ada, Alan]");
    EXPECT_STREQ(values(tree).toString().encode(), "[36, 41]");

    HashTable<String, Number<int>> table;
    table[String("Ada")] = Number<int>(36);
    table[String("Alan")] = Number<int>(41);

    EXPECT_EQ(keys(table).count(), 2);
    EXPECT_EQ(values(table).count(), 2);
}

TEST_F(CollectionsTests, TreeSetAlgebraOperatorsAndEdgeCases)
{
    TreeSet<Number<int>> empty;
    TreeSet<Number<int>> left;
    left.add(Number<int>(1));
    left.add(Number<int>(2));

    TreeSet<Number<int>> right;
    right.add(Number<int>(2));
    right.add(Number<int>(3));

    TreeSet<Number<int>> disjoint;
    disjoint.add(Number<int>(9));

    EXPECT_STREQ((left | right).toString().encode(), "{1, 2, 3}");
    EXPECT_STREQ((left & right).toString().encode(), "{2}");
    EXPECT_STREQ((left - right).toString().encode(), "{1}");
    EXPECT_EQ(left | empty, left);
    EXPECT_TRUE((left & empty).isEmpty());
    EXPECT_TRUE((left & disjoint).isEmpty());
    EXPECT_EQ(left - empty, left);
    EXPECT_TRUE((left - left).isEmpty());
    EXPECT_STREQ(left.toString().encode(), "{1, 2}");
    EXPECT_STREQ(right.toString().encode(), "{2, 3}");
}

TEST_F(CollectionsTests, HashSetAlgebraOperatorsAndEdgeCases)
{
    HashSet<Number<int>> empty;
    HashSet<Number<int>> left;
    left.add(Number<int>(1));
    left.add(Number<int>(2));

    HashSet<Number<int>> right;
    right.add(Number<int>(2));
    right.add(Number<int>(3));

    HashSet<Number<int>> disjoint;
    disjoint.add(Number<int>(9));

    auto united = left | right;
    EXPECT_EQ(united.count(), 3);
    EXPECT_TRUE(united.contains(Number<int>(1)));
    EXPECT_TRUE(united.contains(Number<int>(2)));
    EXPECT_TRUE(united.contains(Number<int>(3)));
    EXPECT_STREQ((left & right).toString().encode(), "{2}");
    EXPECT_STREQ((left - right).toString().encode(), "{1}");
    EXPECT_EQ(left | empty, left);
    EXPECT_TRUE((left & empty).isEmpty());
    EXPECT_TRUE((left & disjoint).isEmpty());
    EXPECT_EQ(left - empty, left);
    EXPECT_TRUE((left - left).isEmpty());
    EXPECT_EQ(left.count(), 2);
}

TEST_F(CollectionsTests, FiniteSetAlgebraOperatorsAndUniverseMismatch)
{
    auto left = FiniteSet(5);
    left.add(1);
    left.add(2);

    auto right = FiniteSet(5);
    right.add(2);
    right.add(3);

    auto otherUniverse = FiniteSet(6);

    EXPECT_STREQ((left | right).toString().encode(), "{1, 2, 3}");
    EXPECT_STREQ((left & right).toString().encode(), "{2}");
    EXPECT_STREQ((left - right).toString().encode(), "{1}");

    expectException([&]() { auto ignored = left | otherUniverse; }, "universe");
    expectException([&]() { auto ignored = left & otherUniverse; }, "universe");
    expectException([&]() { auto ignored = left - otherUniverse; }, "universe");
}

TEST_F(CollectionsTests, SubsetAndDisjointPredicatesAcrossAllSetTypes)
{
    TreeSet<Number<int>> emptyTree;
    TreeSet<Number<int>> smallTree;
    smallTree.add(Number<int>(1));
    TreeSet<Number<int>> largeTree;
    largeTree.add(Number<int>(1));
    largeTree.add(Number<int>(2));
    TreeSet<Number<int>> otherTree;
    otherTree.add(Number<int>(3));

    EXPECT_TRUE(isSubset(emptyTree, smallTree));
    EXPECT_TRUE(isSubset(smallTree, largeTree));
    EXPECT_FALSE(isSubset(largeTree, smallTree));
    EXPECT_FALSE(isSubset(otherTree, largeTree));
    EXPECT_TRUE(isDisjoint(emptyTree, largeTree));
    EXPECT_TRUE(isDisjoint(smallTree, otherTree));
    EXPECT_FALSE(isDisjoint(smallTree, largeTree));

    HashSet<Number<int>> emptyHash;
    HashSet<Number<int>> smallHash;
    smallHash.add(Number<int>(1));
    HashSet<Number<int>> largeHash;
    largeHash.add(Number<int>(1));
    largeHash.add(Number<int>(2));
    HashSet<Number<int>> otherHash;
    otherHash.add(Number<int>(3));

    EXPECT_TRUE(isSubset(emptyHash, smallHash));
    EXPECT_TRUE(isSubset(smallHash, largeHash));
    EXPECT_FALSE(isSubset(largeHash, smallHash));
    EXPECT_FALSE(isSubset(otherHash, largeHash));
    EXPECT_TRUE(isDisjoint(emptyHash, largeHash));
    EXPECT_TRUE(isDisjoint(smallHash, otherHash));
    EXPECT_FALSE(isDisjoint(smallHash, largeHash));

    auto fSmall = FiniteSet(4);
    fSmall.add(1);
    auto fLarge = FiniteSet(6);
    fLarge.add(1);
    fLarge.add(3);
    auto fHigh = FiniteSet(10);
    fHigh.add(8);
    auto fOther = FiniteSet(4);
    fOther.add(2);

    EXPECT_TRUE(isSubset(fSmall, fLarge));
    EXPECT_FALSE(isSubset(fLarge, fSmall));
    EXPECT_FALSE(isSubset(fHigh, fLarge));
    EXPECT_TRUE(isDisjoint(fSmall, fOther));
    EXPECT_TRUE(isDisjoint(fHigh, fLarge));
    EXPECT_FALSE(isDisjoint(fSmall, fLarge));
}

TEST_F(CollectionsTests, ReverseConcatAndZipAcrossListImplementations)
{
    ArrayList<int> emptyInt;
    LinkedList<String> emptyStr;
    auto array = ArrayList<int>::of(1, 2, 3);
    auto linked = LinkedList<int>::of(4, 5);
    auto words = LinkedList<String>::of(String("a"), String("b"));

    EXPECT_TRUE(reverse(emptyInt).isEmpty());
    EXPECT_STREQ(reverse(array).toString().encode(), "[3, 2, 1]");
    EXPECT_STREQ(reverse(linked).toString().encode(), "[5, 4]");

    EXPECT_STREQ(concat(emptyInt, linked).toString().encode(), "[4, 5]");
    EXPECT_STREQ(concat(array, emptyInt).toString().encode(), "[1, 2, 3]");
    EXPECT_STREQ(concat(array, linked).toString().encode(), "[1, 2, 3, 4, 5]");

    EXPECT_TRUE(zip(emptyInt, words).isEmpty());
    EXPECT_TRUE((array * emptyStr).isEmpty());
    EXPECT_STREQ(zip(array, words).toString().encode(), "[(1, a), (2, b)]");
    EXPECT_STREQ((array * words).toString().encode(), "[(1, a), (2, b)]");
    EXPECT_STREQ((words * linked).toString().encode(), "[(a, 4), (b, 5)]");
}

TEST_F(CollectionsTests, CartesianProductOfAllSetTypesIncludingEmpty)
{
    TreeSet<Number<int>> emptyTree;
    TreeSet<Number<int>> numbers;
    numbers.add(Number<int>(1));
    numbers.add(Number<int>(2));

    TreeSet<String> labels;
    labels.add(String("a"));
    labels.add(String("b"));

    EXPECT_TRUE((emptyTree * labels).isEmpty());
    EXPECT_STREQ((numbers * labels).toString().encode(), "[(1, a), (1, b), (2, a), (2, b)]");

    HashSet<Number<int>> hashNumbers;
    hashNumbers.add(Number<int>(1));
    HashSet<String> hashLabels;
    hashLabels.add(String("x"));
    hashLabels.add(String("y"));
    HashSet<String> emptyHash;

    EXPECT_TRUE((hashNumbers * emptyHash).isEmpty());
    auto hashProduct = hashNumbers * hashLabels;
    EXPECT_EQ(hashProduct.count(), 2);

    auto fEmpty = FiniteSet(3);
    auto fLeft = FiniteSet(3);
    fLeft.add(0);
    fLeft.add(2);
    auto fRight = FiniteSet(3);
    fRight.add(1);

    EXPECT_TRUE((fEmpty * fRight).isEmpty());
    EXPECT_STREQ((fLeft * fRight).toString().encode(), "[(0, 1), (2, 1)]");
}
