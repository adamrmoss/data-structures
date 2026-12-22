#pragma once

#include <stddef.h>

#include <moss/array-list.hpp>
#include <moss/binary-search-tree.hpp>
#include <moss/finite-set.hpp>
#include <moss/grid.hpp>
#include <moss/hash-set.hpp>
#include <moss/hash-table.hpp>
#include <moss/heap.hpp>
#include <moss/list.hpp>
#include <moss/number.hpp>
#include <moss/pair.hpp>
#include <moss/tree-set.hpp>

namespace moss
{

/// Return every entry of a HashTable as a list of pairs.
/// @tparam K Key type.
/// @tparam V Value type.
/// @param table Table to snapshot.
/// @return A list of entries.
template <typename K, typename V>
inline ArrayList<Pair<K, V>> toList(const HashTable<K, V>& table)
{
    ArrayList<Pair<K, V>> entries;

    // Copy every live entry.
    for (const auto& entry : table)
    {
        entries.push(entry);
    }

    return entries;
}

/// Return every entry of a BinarySearchTree as a list of pairs, in key order.
/// @tparam K Key type.
/// @tparam V Value type.
/// @param tree Tree to snapshot.
/// @return A list of entries in key order.
template <typename K, typename V>
inline ArrayList<Pair<K, V>> toList(const BinarySearchTree<K, V>& tree)
{
    ArrayList<Pair<K, V>> entries;

    // Copy every entry in key order.
    for (const auto& entry : tree)
    {
        entries.push(entry);
    }

    return entries;
}

/// Return every value of a HashSet as a list.
/// @tparam E Element type.
/// @param set Set to snapshot.
/// @return A list of values.
template <typename E>
inline ArrayList<E> toList(const HashSet<E>& set)
{
    ArrayList<E> values;

    // Copy every value.
    for (const auto& value : set)
    {
        values.push(value);
    }

    return values;
}

/// Return every value of a TreeSet as a list, in order.
/// @tparam E Element type.
/// @param set Set to snapshot.
/// @return A list of values in sorted order.
template <typename E>
inline ArrayList<E> toList(const TreeSet<E>& set)
{
    ArrayList<E> values;

    // Copy every value in sorted order.
    for (const auto& value : set)
    {
        values.push(value);
    }

    return values;
}

/// Return every present index of a FiniteSet as a list, in ascending order.
/// @param set Finite set to snapshot.
/// @return A list of present indices.
inline ArrayList<size_t> toList(const FiniteSet& set)
{
    ArrayList<size_t> values;

    // Copy every present index in ascending order.
    for (auto index : set)
    {
        values.push(index);
    }

    return values;
}

/// Return every cell of a Grid as a list, in row-major order.
/// @tparam E Cell type.
/// @param grid Grid to flatten.
/// @return A list of cells in row-major order.
template <typename E>
inline ArrayList<E> toList(const Grid<E>& grid)
{
    ArrayList<E> values;

    // Copy every cell in row-major order.
    for (const auto& cell : grid)
    {
        values.push(cell);
    }

    return values;
}

/// Return every value of a Heap in ascending order by draining a copy.
/// @tparam E Element type.
/// @param heap Heap to snapshot.
/// @return A list of values in ascending order.
template <typename E>
inline ArrayList<E> toList(const Heap<E>& heap)
{
    ArrayList<E> values;
    auto copy = Heap<E>(heap);

    // Drain the copy from lowest to highest.
    while (!copy.isEmpty())
    {
        values.push(copy.remove());
    }

    return values;
}

/// Return every present index of a FiniteSet as a TreeSet of boxed numbers.
/// @param set Finite set to convert.
/// @return An ordered set of boxed indices.
inline TreeSet<Number<size_t>> toSet(const FiniteSet& set)
{
    TreeSet<Number<size_t>> values;

    // Box each present index.
    for (auto index : set)
    {
        values.add(Number<size_t>(index));
    }

    return values;
}

/// Return the distinct elements of a List as a TreeSet.
/// @tparam E Element type. Supplies compareTo.
/// @param values List to convert.
/// @return An ordered set holding the distinct elements.
template <typename E>
inline TreeSet<E> toSet(const List<E>& values)
{
    TreeSet<E> set;

    // Insert every element from the list.
    for (size_t index = 0; index < values.count(); index++)
    {
        set.add(values[index]);
    }

    return set;
}

/// Return the distinct elements of a List as a HashSet.
/// @tparam E Element type. Supplies hash and equality.
/// @param values List to convert.
/// @return A hash set holding the distinct elements.
template <typename E>
inline HashSet<E> toHashSet(const List<E>& values)
{
    HashSet<E> set;

    // Insert every element from the list.
    for (size_t index = 0; index < values.count(); index++)
    {
        set.add(values[index]);
    }

    return set;
}

/// Return all keys of a HashTable as a list.
/// @tparam K Key type.
/// @tparam V Value type.
/// @param table Table to inspect.
/// @return A list of keys.
template <typename K, typename V>
inline ArrayList<K> keys(const HashTable<K, V>& table)
{
    ArrayList<K> result;

    // Collect the key from each entry.
    for (const auto& entry : table)
    {
        result.push(entry.key);
    }

    return result;
}

/// Return all keys of a BinarySearchTree as a list, in key order.
/// @tparam K Key type.
/// @tparam V Value type.
/// @param tree Tree to inspect.
/// @return A list of keys in sorted order.
template <typename K, typename V>
inline ArrayList<K> keys(const BinarySearchTree<K, V>& tree)
{
    ArrayList<K> result;

    // Collect the key from each entry in order.
    for (const auto& entry : tree)
    {
        result.push(entry.key);
    }

    return result;
}

/// Return all values of a HashTable as a list.
/// @tparam K Key type.
/// @tparam V Value type.
/// @param table Table to inspect.
/// @return A list of values.
template <typename K, typename V>
inline ArrayList<V> values(const HashTable<K, V>& table)
{
    ArrayList<V> result;

    // Collect the value from each entry.
    for (const auto& entry : table)
    {
        result.push(entry.value);
    }

    return result;
}

/// Return all values of a BinarySearchTree as a list, in key order.
/// @tparam K Key type.
/// @tparam V Value type.
/// @param tree Tree to inspect.
/// @return A list of values in key order.
template <typename K, typename V>
inline ArrayList<V> values(const BinarySearchTree<K, V>& tree)
{
    ArrayList<V> result;

    // Collect the value from each entry in key order.
    for (const auto& entry : tree)
    {
        result.push(entry.value);
    }

    return result;
}

/// Report whether every value in left is present in right.
/// @tparam E Element type.
/// @param left Candidate subset.
/// @param right Candidate superset.
/// @return True when left is a subset of right.
template <typename E>
inline bool isSubset(const HashSet<E>& left, const HashSet<E>& right)
{
    // A larger set cannot be a subset.
    if (left.count() > right.count())
    {
        return false;
    }

    // Verify every value in left exists in right.
    for (const auto& value : left)
    {
        if (!right.contains(value))
        {
            return false;
        }
    }

    return true;
}

/// Report whether every value in left is present in right.
/// @tparam E Element type.
/// @param left Candidate subset.
/// @param right Candidate superset.
/// @return True when left is a subset of right.
template <typename E>
inline bool isSubset(const TreeSet<E>& left, const TreeSet<E>& right)
{
    // A larger set cannot be a subset.
    if (left.count() > right.count())
    {
        return false;
    }

    // Verify every value in left exists in right.
    for (const auto& value : left)
    {
        if (!right.contains(value))
        {
            return false;
        }
    }

    return true;
}

/// Report whether every present index in left is present in right.
/// @param left Candidate subset.
/// @param right Candidate superset.
/// @return True when left is a subset of right.
inline bool isSubset(const FiniteSet& left, const FiniteSet& right)
{
    // A larger set cannot be a subset.
    if (left.count() > right.count())
    {
        return false;
    }

    // Verify every present index in left falls in right's universe and is present.
    for (auto index : left)
    {
        if (index >= right.universe() || !right.contains(index))
        {
            return false;
        }
    }

    return true;
}

/// Report whether left and right share no elements.
/// @tparam E Element type.
/// @param left First set.
/// @param right Second set.
/// @return True when the sets have no element in common.
template <typename E>
inline bool isDisjoint(const HashSet<E>& left, const HashSet<E>& right)
{
    // Check whether any value of left occurs in right.
    for (const auto& value : left)
    {
        if (right.contains(value))
        {
            return false;
        }
    }

    return true;
}

/// Report whether left and right share no elements.
/// @tparam E Element type.
/// @param left First set.
/// @param right Second set.
/// @return True when the sets have no element in common.
template <typename E>
inline bool isDisjoint(const TreeSet<E>& left, const TreeSet<E>& right)
{
    // Check whether any value of left occurs in right.
    for (const auto& value : left)
    {
        if (right.contains(value))
        {
            return false;
        }
    }

    return true;
}

/// Report whether left and right share no present indices.
/// @param left First finite set.
/// @param right Second finite set.
/// @return True when the sets have no index in common.
inline bool isDisjoint(const FiniteSet& left, const FiniteSet& right)
{
    // Check whether any present index of left occurs in right.
    for (auto index : left)
    {
        if (index < right.universe() && right.contains(index))
        {
            return false;
        }
    }

    return true;
}

/// Return a list with the elements of values in reverse order.
/// @tparam E Element type.
/// @param values List to reverse.
/// @return A new ArrayList in reverse order.
template <typename E>
inline ArrayList<E> reverse(const List<E>& values)
{
    ArrayList<E> result;
    size_t index = values.count();

    // Walk backward from the last element to the first.
    while (index > 0)
    {
        index--;
        result.push(values[index]);
    }

    return result;
}

/// Return a list holding all elements of left followed by all elements of right.
/// @tparam E Element type.
/// @param left First list.
/// @param right Second list.
/// @return A new combined ArrayList.
template <typename E>
inline ArrayList<E> concat(const List<E>& left, const List<E>& right)
{
    ArrayList<E> result;

    // Copy left, then right, in order.
    for (size_t index = 0; index < left.count(); index++)
    {
        result.push(left[index]);
    }

    for (size_t index = 0; index < right.count(); index++)
    {
        result.push(right[index]);
    }

    return result;
}

/// Pair corresponding elements from left and right up to the shorter length.
/// @tparam L Left element type.
/// @tparam R Right element type.
/// @param left First list.
/// @param right Second list.
/// @return A list of paired elements.
template <typename L, typename R>
inline ArrayList<Pair<L, R>> zip(const List<L>& left, const List<R>& right)
{
    ArrayList<Pair<L, R>> result;
    size_t count = left.count() < right.count() ? left.count() : right.count();

    // Pair elements at each shared index.
    for (size_t index = 0; index < count; index++)
    {
        result.push(Pair<L, R>{left[index], right[index]});
    }

    return result;
}

/// Zip two lists with `*`, pairing elements up to the shorter length.
/// @tparam L Left element type.
/// @tparam R Right element type.
/// @param left First list.
/// @param right Second list.
/// @return A list of paired elements.
template <typename L, typename R>
inline ArrayList<Pair<L, R>> operator*(const List<L>& left, const List<R>& right)
{
    return zip(left, right);
}

/// Return the Cartesian product of two TreeSets.
/// @tparam L Left element type.
/// @tparam R Right element type.
/// @param left First set.
/// @param right Second set.
/// @return A list of every pair `(l, r)`.
template <typename L, typename R>
inline ArrayList<Pair<L, R>> operator*(const TreeSet<L>& left, const TreeSet<R>& right)
{
    ArrayList<Pair<L, R>> result;

    // Pair every element of left with every element of right.
    for (const auto& leftValue : left)
    {
        for (const auto& rightValue : right)
        {
            result.push(Pair<L, R>{leftValue, rightValue});
        }
    }

    return result;
}

/// Return the Cartesian product of two HashSets.
/// @tparam L Left element type.
/// @tparam R Right element type.
/// @param left First set.
/// @param right Second set.
/// @return A list of every pair `(l, r)`.
template <typename L, typename R>
inline ArrayList<Pair<L, R>> operator*(const HashSet<L>& left, const HashSet<R>& right)
{
    ArrayList<Pair<L, R>> result;

    // Pair every element of left with every element of right.
    for (const auto& leftValue : left)
    {
        for (const auto& rightValue : right)
        {
            result.push(Pair<L, R>{leftValue, rightValue});
        }
    }

    return result;
}

/// Return the Cartesian product of two FiniteSets.
/// @param left First finite set.
/// @param right Second finite set.
/// @return A list of every pair `(l, r)`.
inline ArrayList<Pair<size_t, size_t>> operator*(const FiniteSet& left, const FiniteSet& right)
{
    ArrayList<Pair<size_t, size_t>> result;

    // Pair every present index of left with every present index of right.
    for (auto leftIndex : left)
    {
        for (auto rightIndex : right)
        {
            result.push(Pair<size_t, size_t>{leftIndex, rightIndex});
        }
    }

    return result;
}

}
