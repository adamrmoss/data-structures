#pragma once

#include <moss/comparable.hpp>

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
    /// @return This value minus other. Negative when this value is lower, zero when equal, positive when higher.
    N compareTo(const Number<N>& other) const
    {
        return this->numericValue - other.numericValue;
    }
};

}
