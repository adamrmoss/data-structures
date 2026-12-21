#pragma once

#include <stddef.h>

#include <moss/comparable.hpp>
#include <moss/string.hpp>

namespace moss
{

/// A primitive number that can be ordered.
/// @tparam N Primitive numeric type, such as `int` or `double`.
template <typename N>
class Number : public Comparable<Number<N>>
{
private:
    N numericValue;

public:
    /// Store zero.
    Number()
        : numericValue(0)
    {
    }

    /// Store a primitive number.
    /// @param value Primitive to box.
    Number(N value)
        : numericValue(value)
    {
    }

    /// Return the stored primitive.
    /// @return The boxed number.
    N value() const
    {
        return this->numericValue;
    }

    /// Order this number against other by numeric value.
    /// @param other Number to compare.
    /// @return -1 when this value is lower, 0 when equal, 1 when higher.
    int compareTo(const Number<N>& other) const
    {
        // Report a lower value.
        if (this->numericValue < other.numericValue)
        {
            return -1;
        }

        // Report a higher value.
        if (this->numericValue > other.numericValue)
        {
            return 1;
        }

        // Equal values share an order of zero.
        return 0;
    }

    /// Hash this number.
    /// @return The stored primitive as a hash.
    size_t hash() const
    {
        return static_cast<size_t>(this->numericValue);
    }

    /// Return this number formatted as text.
    /// @return The formatted number.
    String toString() const
    {
        return String::of(this->numericValue);
    }
};

}
