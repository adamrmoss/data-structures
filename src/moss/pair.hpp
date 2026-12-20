#pragma once

namespace moss
{

/// Key and value stored together.
/// @tparam K Key type.
/// @tparam V Value type.
template <typename K, typename V>
struct Pair
{
    /// Key of this entry.
    K key;

    /// Value of this entry.
    V value;
};

}
