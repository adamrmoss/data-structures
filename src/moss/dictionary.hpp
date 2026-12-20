#pragma once

#include <stddef.h>

#include <moss/array-list.hpp>
#include <moss/pair.hpp>

namespace moss
{

/// Keys mapped to values.
/// @tparam K Key type. Copied in.
/// @tparam V Value type. Default-constructed for a missing key, then copied in.
template <typename K, typename V>
class Dictionary
{
protected:
    /// Construct the base. Only a concrete dictionary can call this.
    Dictionary() = default;

public:
    /// Release a dictionary. Deleting through Dictionary runs the concrete destructor.
    virtual ~Dictionary() = default;

    /// Copy a dictionary through its concrete type.
    Dictionary(const Dictionary&) = delete;

    /// Assign a dictionary through its concrete type.
    Dictionary& operator=(const Dictionary&) = delete;

    /// Move a dictionary through its concrete type.
    Dictionary(Dictionary&&) = delete;

    /// Move-assign a dictionary through its concrete type.
    Dictionary& operator=(Dictionary&&) = delete;

    /// Return the value for key. Insert a default value when the key is absent.
    /// @param key Key to find or insert.
    /// @return The value stored for key.
    virtual V& operator[](const K& key) = 0;

    /// Return the value for key.
    /// @param key Key to find.
    /// @return The value stored for key.
    virtual const V& operator[](const K& key) const = 0;

    /// Remove key and return its value.
    /// @param key Key to remove.
    /// @return The removed value.
    virtual V remove(const K& key) = 0;

    /// Report whether key is present.
    /// @param key Key to find.
    /// @return True when the key is present.
    virtual bool contains(const K& key) const = 0;

    /// Return every entry as a list of pairs.
    /// @return A snapshot of the entries.
    virtual ArrayList<Pair<K, V>> toList() const = 0;

    /// Return how many entries the dictionary holds.
    /// @return The entry count.
    virtual size_t count() const = 0;

    /// Report whether the dictionary holds no entries.
    /// @return True when the dictionary is empty.
    bool isEmpty() const
    {
        return this->count() == 0;
    }
};

}
