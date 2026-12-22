#pragma once

#include <stddef.h>

namespace moss
{

class String;

/// Root value-identity contract for moss types, resolved while compiling.
/// Inherit `Object<O>` only from a concrete class (`Object<Concrete>`) or from a
/// CRTP base parameterized on that concrete class (`Comparable<O> : Object<O>`).
/// Polymorphic interfaces parameterized on element types (`List<E>`, `Set<E>`,
/// `Dictionary<K, V>`) stay independent of `Object<O>`.
/// @tparam O Concrete type supplying `equals`, `hash`, and `toString`.
template <typename O>
class Object
{
protected:
    /// Construct an object. Only a subclass can call this.
    Object() = default;

    /// Release an object. Only a subclass can call this.
    ~Object() = default;

    /// Return this instance typed as the concrete subclass.
    /// @return Pointer to this object as `const O*`.
    const O* self() const
    {
        return static_cast<const O*>(this);
    }

    /// Hash a value using its hash method when available, or by value for primitives and pairs.
    /// @tparam V Value type to hash.
    /// @param value Value to hash.
    /// @return The computed hash.
    template <typename V>
    static size_t hashOf(const V& value)
    {
        if constexpr (requires { value.hash(); })
        {
            return value.hash();
        }
        else if constexpr (requires { value.key; value.value; })
        {
            return Object::hashOf(value.key) * 31 + Object::hashOf(value.value);
        }
        else
        {
            return static_cast<size_t>(value);
        }
    }

public:
    /// Report whether both values are equal.
    /// @param other Value to compare.
    /// @return True when the values are equal.
    bool operator==(const O& other) const
    {
        return this->self()->equals(other);
    }

    /// Report whether the values differ.
    /// @param other Value to compare.
    /// @return True when the values differ.
    bool operator!=(const O& other) const
    {
        return !this->self()->equals(other);
    }

    /// Return the hash of this value.
    /// @return The hash supplied by the subclass.
    size_t hash() const
    {
        return this->self()->hash();
    }

    /// Return a textual form of this value.
    /// @return The text supplied by the subclass.
    String toString() const;
};

}
