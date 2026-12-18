#pragma once

#include <stddef.h>

namespace moss
{

/// Ordered elements with insertion and removal at both ends.
/// @tparam E Element type. Copied in and moved out.
template <typename E>
class List
{
protected:
    /// Construct the base. Only a concrete list can call this.
    List() = default;

public:
    /// Release a list. Deleting through List runs the concrete destructor.
    virtual ~List() = default;

    /// Copy a list through its concrete type.
    List(const List&) = delete;

    /// Assign a list through its concrete type.
    List& operator=(const List&) = delete;

    /// Move a list through its concrete type.
    List(List&&) = delete;

    /// Move-assign a list through its concrete type.
    List& operator=(List&&) = delete;

    /// Insert value at the back of the list.
    /// @param value Value to insert.
    virtual void push(const E& value) = 0;

    /// Remove the value at the back of the list.
    /// @return The removed value.
    virtual E pop() = 0;

    /// Insert value at the front of the list.
    /// @param value Value to insert.
    virtual void unshift(const E& value) = 0;

    /// Remove the value at the front of the list.
    /// @return The removed value.
    virtual E shift() = 0;

    /// Return the element at index.
    /// @param index Zero-based index.
    /// @return The element at that index.
    virtual E& operator[](size_t index) = 0;

    /// Return the element at index.
    /// @param index Zero-based index.
    /// @return The element at that index.
    virtual const E& operator[](size_t index) const = 0;

    /// Return how many elements the list holds.
    /// @return The element count.
    virtual size_t count() const = 0;

    /// Report whether the list holds no elements.
    /// @return True when the list is empty.
    bool isEmpty() const
    {
        return this->count() == 0;
    }
};

}
