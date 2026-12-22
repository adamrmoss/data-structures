#pragma once

#include <stddef.h>

#include <moss/exception.hpp>
#include <moss/hash-table.hpp>
#include <moss/number.hpp>
#include <moss/object.hpp>
#include <moss/set.hpp>
#include <moss/string-builder.hpp>
#include <moss/string.hpp>

namespace moss
{

/// Hash set. Membership uses a hash table keyed by the value.
/// @tparam E Element type. Supplies hash and equality.
template <typename E>
class HashSet : public Set<E>, public Object<HashSet<E>>
{
private:
    HashTable<E, Number<int>> entries;

public:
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

    /// Return how many values the set holds.
    /// @return The value count.
    size_t count() const override
    {
        return this->entries.count();
    }

    /// Return the union of this set and other.
    /// @param other Set to unite with this set.
    /// @return A set holding every value present in either set.
    HashSet<E> unite(const HashSet<E>& other) const
    {
        // Copy this set, then add every value from other.
        auto result = HashSet<E>(*this);

        for (const auto& value : other)
        {
            result.add(value);
        }

        return result;
    }

    /// Return the union of this set and other.
    /// @param other Set to unite with this set.
    /// @return A set holding every value present in either set.
    HashSet<E> operator|(const HashSet<E>& other) const
    {
        return this->unite(other);
    }

    /// Return the intersection of this set and other.
    /// @param other Set to intersect with this set.
    /// @return A set holding every value present in both sets.
    HashSet<E> intersect(const HashSet<E>& other) const
    {
        HashSet<E> result;

        // Keep every value present in both sets.
        for (const auto& value : *this)
        {
            if (other.contains(value))
            {
                result.add(value);
            }
        }

        return result;
    }

    /// Return the intersection of this set and other.
    /// @param other Set to intersect with this set.
    /// @return A set holding every value present in both sets.
    HashSet<E> operator&(const HashSet<E>& other) const
    {
        return this->intersect(other);
    }

    /// Return the values present here and absent from other.
    /// @param other Set to subtract from this set.
    /// @return A set holding every value present here and absent from other.
    HashSet<E> difference(const HashSet<E>& other) const
    {
        HashSet<E> result;

        // Keep every value present here that is absent from other.
        for (const auto& value : *this)
        {
            if (!other.contains(value))
            {
                result.add(value);
            }
        }

        return result;
    }

    /// Return the values present here and absent from other.
    /// @param other Set to subtract from this set.
    /// @return A set holding every value present here and absent from other.
    HashSet<E> operator-(const HashSet<E>& other) const
    {
        return this->difference(other);
    }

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

    /// Return the position of the first value.
    /// @return The start of the walk. Equal to end when the set is empty.
    Iterator begin()
    {
        const auto& table = this->entries;
        return Iterator(table.begin());
    }

    /// Return the position past the last value.
    /// @return The end of the walk.
    Iterator end()
    {
        const auto& table = this->entries;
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

    /// Report whether both sets hold the same values.
    /// @param other Set to compare.
    /// @return True when both sets have identical membership.
    bool equals(const HashSet<E>& other) const
    {
        return this->entries.equals(other.entries);
    }

    /// Hash this set from its values, independent of bucket order.
    /// @return The combined value hash.
    size_t hash() const
    {
        size_t hashed = 0;

        // Sum each value hash so the result depends only on membership.
        for (const auto& value : *this)
        {
            hashed += Object<HashSet<E>>::hashOf(value);
        }

        return hashed;
    }

    /// Format this set as "{a, b, c}".
    /// @return The formatted set text.
    String toString() const
    {
        // Format each value separated by ", " inside braces.
        StringBuilder builder;
        builder.append("{");
        bool first = true;

        for (const auto& value : *this)
        {
            if (!first)
            {
                builder.append(", ");
            }

            builder.append(value);
            first = false;
        }

        builder.append("}");
        return builder.toString();
    }
};

}
