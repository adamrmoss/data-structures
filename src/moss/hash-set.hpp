#pragma once

#include <stddef.h>

#include <moss/array-list.hpp>
#include <moss/exception.hpp>
#include <moss/hash-table.hpp>
#include <moss/number.hpp>
#include <moss/pair.hpp>
#include <moss/set.hpp>

namespace moss
{

/// Hash set. Membership uses a hash table keyed by the value.
/// @tparam E Element type. Supplies hash and equality.
template <typename E>
class HashSet : public Set<E>
{
private:
    HashTable<E, Number<int>> entries;

public:
    /// A position in a HashSet, used to walk values.
    class Iterator
    {
    private:
        friend class HashSet;

        typename HashTable<E, Number<int>>::ConstIterator cursor;

        Iterator(typename HashTable<E, Number<int>>::ConstIterator cursor)
            : cursor(cursor)
        {
        }

    public:
        /// Read the value at this position.
        /// @return The value.
        const E& operator*() const
        {
            return (*this->cursor).key;
        }

        /// Advance to the next value.
        /// @return This iterator.
        Iterator& operator++()
        {
            // Advance the table walk.
            ++this->cursor;
            return *this;
        }

        /// Report whether two positions differ.
        /// @param other Position to compare.
        /// @return True when the positions differ.
        bool operator!=(const Iterator& other) const
        {
            return this->cursor != other.cursor;
        }
    };

    /// Construct an empty set.
    HashSet() = default;

    /// Release every value.
    ~HashSet() override = default;

    /// Copy the values from other.
    /// @param other Set to copy.
    HashSet(const HashSet& other)
        : entries(other.entries)
    {
    }

    /// Replace these values with a copy of other.
    /// @param other Set to copy.
    /// @return This set.
    HashSet& operator=(const HashSet& other)
    {
        this->entries = other.entries;
        return *this;
    }

    /// Take the values from other and leave other empty.
    /// @param other Set to take.
    HashSet(HashSet&& other)
        : entries(static_cast<HashTable<E, Number<int>>&&>(other.entries))
    {
    }

    /// Take the values from other and leave other empty.
    /// @param other Set to take.
    /// @return This set.
    HashSet& operator=(HashSet&& other)
    {
        this->entries = static_cast<HashTable<E, Number<int>>&&>(other.entries);
        return *this;
    }

    /// Insert value when it is absent.
    /// @param value Value to insert.
    void add(const E& value) override
    {
        // Store a dummy value beside the key. A second add leaves the entry in place.
        this->entries[value] = Number<int>(1);
    }

    /// Remove value.
    /// @param value Value to remove.
    void remove(const E& value) override
    {
        // Translate a missing dictionary key into a missing set value.
        if (!this->entries.contains(value))
        {
            throw Exception("value");
        }

        this->entries.remove(value);
    }

    /// Report whether value is present.
    /// @param value Value to find.
    /// @return True when the value is present.
    bool contains(const E& value) const override
    {
        return this->entries.contains(value);
    }

    /// Return every value as a list.
    /// @return A snapshot of the values.
    ArrayList<E> toList() const override
    {
        ArrayList<E> values;
        ArrayList<Pair<E, Number<int>>> entries = this->entries.toList();

        // Copy each key out of the table snapshot.
        for (size_t index = 0; index < entries.count(); index++)
        {
            values.push(entries[index].key);
        }

        return values;
    }

    /// Return how many values the set holds.
    /// @return The value count.
    size_t count() const override
    {
        return this->entries.count();
    }

    /// Return the position of the first value.
    /// @return The start of the walk. Equal to end when the set is empty.
    Iterator begin()
    {
        const HashTable<E, Number<int>>& table = this->entries;
        return Iterator(table.begin());
    }

    /// Return the position past the last value.
    /// @return The end of the walk.
    Iterator end()
    {
        const HashTable<E, Number<int>>& table = this->entries;
        return Iterator(table.end());
    }

    /// Return the position of the first value.
    /// @return The start of the walk. Equal to end when the set is empty.
    Iterator begin() const
    {
        return Iterator(this->entries.begin());
    }

    /// Return the position past the last value.
    /// @return The end of the walk.
    Iterator end() const
    {
        return Iterator(this->entries.end());
    }
};

}
