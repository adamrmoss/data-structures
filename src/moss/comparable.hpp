#pragma once

#include <stddef.h>

namespace moss
{

/// Ordered value. The subclass supplies `compareTo` and `hash`, resolved while compiling.
/// @tparam C Concrete type being compared.
template <typename C>
class Comparable
{
private:
    const C* self() const
    {
        return static_cast<const C*>(this);
    }

protected:
    /// Construct a comparable value. Only a subclass can call this.
    Comparable() = default;

    /// Release a comparable value. Only a subclass can call this.
    ~Comparable() = default;

public:
    /// Report whether both values are equal.
    /// @param other Value to compare.
    /// @return True when the values are equal.
    bool operator==(const C& other) const
    {
        return this->self()->compareTo(other) == 0;
    }

    /// Report whether the values differ.
    /// @param other Value to compare.
    /// @return True when the values differ.
    bool operator!=(const C& other) const
    {
        return this->self()->compareTo(other) != 0;
    }

    /// Report whether this value is lower.
    /// @param other Value to compare.
    /// @return True when this value is lower.
    bool operator<(const C& other) const
    {
        return this->self()->compareTo(other) < 0;
    }

    /// Report whether this value is higher.
    /// @param other Value to compare.
    /// @return True when this value is higher.
    bool operator>(const C& other) const
    {
        return this->self()->compareTo(other) > 0;
    }

    /// Report whether this value is lower than or equal to other.
    /// @param other Value to compare.
    /// @return True when this value is lower or equal.
    bool operator<=(const C& other) const
    {
        return this->self()->compareTo(other) <= 0;
    }

    /// Report whether this value is higher than or equal to other.
    /// @param other Value to compare.
    /// @return True when this value is higher or equal.
    bool operator>=(const C& other) const
    {
        return this->self()->compareTo(other) >= 0;
    }

    /// Return the hash of this value.
    /// @return The hash supplied by the subclass.
    size_t hash() const
    {
        return this->self()->hash();
    }
};

}
