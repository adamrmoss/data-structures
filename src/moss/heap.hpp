#pragma once

#include <stddef.h>

#include <moss/array-list.hpp>
#include <moss/exception.hpp>
#include <moss/object.hpp>
#include <moss/string.hpp>

namespace moss
{

/// Min-heap. The lowest value sits at the root, and equal values stay in the heap.
/// @tparam E Element type. Supplies compareTo.
template <typename E>
class Heap : public Object<Heap<E>>
{
private:
    ArrayList<E> values;

    size_t parentOf(size_t index) const
    {
        return (index - 1) / 2;
    }

    size_t leftOf(size_t index) const
    {
        return index * 2 + 1;
    }

    size_t rightOf(size_t index) const
    {
        return index * 2 + 2;
    }

    void swapAt(size_t left, size_t right)
    {
        auto held = static_cast<E&&>(this->values[left]);
        this->values[left] = static_cast<E&&>(this->values[right]);
        this->values[right] = static_cast<E&&>(held);
    }

    void siftUp(size_t index)
    {
        // Lift a value while it is lower than its parent.
        while (index > 0)
        {
            size_t parent = this->parentOf(index);

            if (this->values[index] >= this->values[parent])
            {
                return;
            }

            this->swapAt(index, parent);
            index = parent;
        }
    }

    void siftDown(size_t index)
    {
        // Drop a value while a child is lower.
        while (this->leftOf(index) < this->values.count())
        {
            size_t lowest = this->leftOf(index);
            size_t right = this->rightOf(index);

            // Choose the lower child when a right child exists.
            if (right < this->values.count() && this->values[right] < this->values[lowest])
            {
                lowest = right;
            }

            if (this->values[lowest] >= this->values[index])
            {
                return;
            }

            this->swapAt(index, lowest);
            index = lowest;
        }
    }

public:
    /// Construct an empty heap.
    Heap() = default;

    /// Release every value.
    ~Heap() = default;

    /// Copy the values from other.
    /// @param other Heap to copy.
    Heap(const Heap& other)
        : values(other.values)
    {
    }

    /// Replace these values with a copy of other.
    /// @param other Heap to copy.
    /// @return This heap.
    Heap& operator=(const Heap& other)
    {
        this->values = other.values;
        return *this;
    }

    /// Take the values from other and leave other empty.
    /// @param other Heap to take.
    Heap(Heap&& other)
        : values(static_cast<ArrayList<E>&&>(other.values))
    {
    }

    /// Take the values from other and leave other empty.
    /// @param other Heap to take.
    /// @return This heap.
    Heap& operator=(Heap&& other)
    {
        this->values = static_cast<ArrayList<E>&&>(other.values);
        return *this;
    }

    /// Insert value and restore the heap order.
    /// @param value Value to insert.
    void add(const E& value)
    {
        // Place the value at the end, then lift it into order.
        this->values.push(value);
        this->siftUp(this->values.count() - 1);
    }

    /// Remove the lowest value.
    /// @return The removed value.
    E remove()
    {
        // Reject an empty heap.
        if (this->values.isEmpty())
        {
            throw Exception("empty");
        }

        auto taken = static_cast<E&&>(this->values[0]);

        // A single value leaves the heap empty.
        if (this->values.count() == 1)
        {
            this->values.pop();
            return taken;
        }

        // Move the last value to the root, drop the tail, then restore order.
        this->values[0] = static_cast<E&&>(this->values[this->values.count() - 1]);
        this->values.pop();
        this->siftDown(0);
        return taken;
    }

    /// Read the lowest value.
    /// @return The lowest value.
    const E& peek() const
    {
        // Reject an empty heap.
        if (this->values.isEmpty())
        {
            throw Exception("empty");
        }

        return this->values[0];
    }

    /// Return how many values the heap holds.
    /// @return The value count.
    size_t count() const
    {
        return this->values.count();
    }

    /// Report whether the heap holds no values.
    /// @return True when the heap is empty.
    bool isEmpty() const
    {
        return this->values.isEmpty();
    }

    /// Report whether both heaps hold equal values in the same internal array order.
    /// @param other Heap to compare.
    /// @return True when the underlying arrays are equal.
    bool equals(const Heap<E>& other) const
    {
        return this->values.equals(other.values);
    }

    /// Hash this heap from its internal array.
    /// @return The hash of the underlying array.
    size_t hash() const
    {
        return this->values.hash();
    }

    /// Format this heap in internal array order as "[a, b, c]".
    /// @return The formatted heap text.
    String toString() const
    {
        return this->values.toString();
    }
};

}
