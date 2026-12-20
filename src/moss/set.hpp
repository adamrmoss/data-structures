#pragma once

#include <stddef.h>

#include <moss/array-list.hpp>

namespace moss
{

/// Distinct values.
/// @tparam E Element type. Copied in.
template <typename E>
class Set
{
protected:
    /// Construct the base. Only a concrete set can call this.
    Set() = default;

public:
    /// Release a set. Deleting through Set runs the concrete destructor.
    virtual ~Set() = default;

    /// Copy a set through its concrete type.
    Set(const Set&) = delete;

    /// Assign a set through its concrete type.
    Set& operator=(const Set&) = delete;

    /// Move a set through its concrete type.
    Set(Set&&) = delete;

    /// Move-assign a set through its concrete type.
    Set& operator=(Set&&) = delete;

    /// Insert value when it is absent.
    /// @param value Value to insert.
    virtual void add(const E& value) = 0;

    /// Remove value.
    /// @param value Value to remove.
    virtual void remove(const E& value) = 0;

    /// Report whether value is present.
    /// @param value Value to find.
    /// @return True when the value is present.
    virtual bool contains(const E& value) const = 0;

    /// Return every value as a list.
    /// @return A snapshot of the values.
    virtual ArrayList<E> toList() const = 0;

    /// Return how many values the set holds.
    /// @return The value count.
    virtual size_t count() const = 0;

    /// Report whether the set holds no values.
    /// @return True when the set is empty.
    bool isEmpty() const
    {
        return this->count() == 0;
    }
};

}
