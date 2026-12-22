#include <gtest/gtest.h>

#include <moss/data-structures.hpp>

using namespace moss;
using namespace testing;

class DataStructuresTests : public Test
{
};

TEST_F(DataStructuresTests, BarrelHeaderExposesEveryPublicType)
{
    ArrayList<int> values;
    values.push(1);

    LinkedList<int> linked;
    linked.push(2);

    List<int>& list = values;

    HashTable<String, Number<int>> table;
    table[String("Ada")] = Number<int>(36);

    BinarySearchTree<String, Number<int>> tree;
    tree[String("Ada")] = Number<int>(36);

    Dictionary<String, Number<int>>& dictionary = table;

    HashSet<Number<int>> hashSet;
    hashSet.add(Number<int>(1));

    TreeSet<Number<int>> treeSet;
    treeSet.add(Number<int>(1));

    Set<Number<int>>& set = hashSet;

    auto finite = FiniteSet(4);
    finite.add(1);

    auto grid = Grid<int>(2, 2);
    grid(0, 1) = 9;

    Heap<Number<int>> heap;
    heap.add(Number<int>(3));

    String text = "moss";
    Character letter = 'A';
    Number<int> number = 7;
    Pair<String, int> entry = {String("Ada"), 36};
    auto error = Exception("index");

    StringBuilder builder;
    builder.append(text);

    auto in = Input::memory(text);
    auto out = Output::memory();
    out << text;

    const Object<Number<int>>& identity = number;
    const Comparable<String>& order = text;

    ArrayList<String> parts;
    parts.push(String("a"));
    parts.push(String("b"));

    EXPECT_EQ(list.count(), 1);
    EXPECT_EQ(linked.count(), 1);
    EXPECT_TRUE(dictionary.contains(String("Ada")));
    EXPECT_TRUE(tree.contains(String("Ada")));
    EXPECT_TRUE(set.contains(Number<int>(1)));
    EXPECT_TRUE(treeSet.contains(Number<int>(1)));
    EXPECT_TRUE(finite.contains(1));
    EXPECT_EQ(grid(0, 1), 9);
    EXPECT_EQ(heap.peek().value(), 3);
    EXPECT_EQ(letter.codePoint(), static_cast<char32_t>('A'));
    EXPECT_EQ(number.value(), 7);
    EXPECT_STREQ(entry.key.encode(), "Ada");
    EXPECT_STREQ(error.message(), "index");
    EXPECT_STREQ(builder.toString().encode(), "moss");
    EXPECT_STREQ(in.readLine().encode(), "moss");
    EXPECT_STREQ(out.text().encode(), "moss");
    EXPECT_TRUE(identity == number);
    EXPECT_TRUE(order == text);
    EXPECT_STREQ(joinStrings(parts, String(",")).encode(), "a,b");
    EXPECT_EQ(toList(table).count(), 1);
}
