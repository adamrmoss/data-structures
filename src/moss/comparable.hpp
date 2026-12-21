#pragma once

#include <moss/object.hpp>

namespace moss
{

/// Ordered value. The subclass supplies `compareTo`, `hash`, and `toString`, resolved while compiling.
/// @tparam O Concrete type being compared.
template <typename O>
class Comparable : public Object<O>
{
protected:
    /// Construct a comparable value. Only a subclass can call this.
    Comparable() = default;

    /// Release a comparable value. Only a subclass can call this.
    ~Comparable() = default;

public:
    /// Report whether both values are equal by ordering.
    /// @param other Value to compare.
    /// @return True when compareTo returns zero.
    bool equals(const O& other) const
    {
        return this->self()->compareTo(other) == 0;
    }

    /// Report whether this value is lower.
    /// @param other Value to compare.
    /// @return True when this value is lower.
    bool operator<(const O& other) const
    {
        return this->self()->compareTo(other) < 0;
    }

    /// Report whether this value is higher.
    /// @param other Value to compare.
    /// @return True when this value is higher.
    bool operator>(const O& other) const
    {
        return this->self()->compareTo(other) > 0;
    }

    /// Report whether this value is lower than or equal to other.
    /// @param other Value to compare.
    /// @return True when this value is lower or equal.
    bool operator<=(const O& other) const
    {
        return this->self()->compareTo(other) <= 0;
    }

    /// Report whether this value is higher than or equal to other.
    /// @param other Value to compare.
    /// @return True when this value is higher or equal.
    bool operator>=(const O& other) const
    {
        return this->self()->compareTo(other) >= 0;
    }
};

}
