#pragma once

#include <new>
#include <stddef.h>
#include <stdint.h>

#include <moss/exception.hpp>
#include <moss/list.hpp>
#include <moss/object.hpp>
#include <moss/string-builder.hpp>
#include <moss/string.hpp>

namespace moss
{

/// Contiguous list. Capacity starts empty, grows to 4, then doubles.
/// @tparam E Element type. Copied in and moved out.
template <typename E>
class ArrayList : public List<E>, public Object<ArrayList<E>>
{
private:
    // Bytes for one element, aligned as E. Live slots are constructed. Spare slots are not.
    struct Slot
    {
        alignas(E) unsigned char bytes[sizeof(E)];
    };

    // First allocation. Later growth doubles this.
    static constexpr size_t INITIAL_CAPACITY = 4;

    Slot* slots;
    size_t elementCount;
    size_t capacity;

    void leaveEmpty()
    {
        // Drop the buffer without releasing it.
        this->slots = nullptr;
        this->elementCount = 0;
        this->capacity = 0;
    }

    E* elementAt(size_t index)
    {
        return reinterpret_cast<E*>(this->slots[index].bytes);
    }

    const E* elementAt(size_t index) const
    {
        return reinterpret_cast<const E*>(this->slots[index].bytes);
    }

    void clear()
    {
        // Destroy every live element, then release the buffer.
        for (size_t index = 0; index < this->elementCount; index++)
        {
            this->elementAt(index)->~E();
        }

        delete[] this->slots;
        this->leaveEmpty();
    }

    void grow()
    {
        size_t newCapacity = ArrayList::INITIAL_CAPACITY;

        // Double a buffer that already exists. Reject a double that would wrap.
        if (this->capacity > 0)
        {
            if (this->capacity > SIZE_MAX / 2)
            {
                throw Exception("capacity");
            }

            newCapacity = this->capacity * 2;
        }

        // Allocate the larger buffer before disturbing the live elements.
        auto nextSlots = new Slot[newCapacity]();

        // Move each live element into the new buffer.
        for (size_t index = 0; index < this->elementCount; index++)
        {
            new (nextSlots[index].bytes) E(static_cast<E&&>(*this->elementAt(index)));
        }

        // Destroy the old elements and keep the new buffer.
        for (size_t index = 0; index < this->elementCount; index++)
        {
            this->elementAt(index)->~E();
        }

        delete[] this->slots;
        this->slots = nextSlots;
        this->capacity = newCapacity;
    }

public:
    /// Construct an empty list.
    ArrayList()
        : slots(nullptr),
          elementCount(0),
          capacity(0)
    {
    }

    /// Release every element and the buffer.
    ~ArrayList() override
    {
        this->clear();
    }

    /// Copy the elements from other, including spare capacity.
    /// @param other List to copy.
    ArrayList(const ArrayList& other)
        : slots(nullptr),
          elementCount(0),
          capacity(0)
    {
        // Return when the source has no buffer.
        if (other.capacity == 0)
        {
            return;
        }

        // Own a buffer of the same capacity and copy the live elements.
        this->slots = new Slot[other.capacity]();
        this->capacity = other.capacity;

        for (size_t index = 0; index < other.elementCount; index++)
        {
            new (this->slots[index].bytes) E(*other.elementAt(index));
            this->elementCount++;
        }
    }

    /// Replace these elements with a copy of other.
    /// @param other List to copy.
    /// @return This list.
    ArrayList& operator=(const ArrayList& other)
    {
        // Keep the current buffer when other is this list.
        if (this == &other)
        {
            return *this;
        }

        // Copy before releasing the current buffer.
        auto copy = ArrayList<E>(other);
        this->clear();
        this->slots = copy.slots;
        this->elementCount = copy.elementCount;
        this->capacity = copy.capacity;
        copy.leaveEmpty();
        return *this;
    }

    /// Take the buffer from other and leave other empty.
    /// @param other List to take.
    ArrayList(ArrayList&& other)
        : slots(other.slots),
          elementCount(other.elementCount),
          capacity(other.capacity)
    {
        // Leave the source holding no buffer.
        other.leaveEmpty();
    }

    /// Take the buffer from other and leave other empty.
    /// @param other List to take.
    /// @return This list.
    ArrayList& operator=(ArrayList&& other)
    {
        // Keep the current buffer when other is this list.
        if (this == &other)
        {
            return *this;
        }

        // Take the source buffer, then leave the source empty, before releasing ours.
        Slot* takenSlots = other.slots;
        size_t takenCount = other.elementCount;
        size_t takenCapacity = other.capacity;
        other.leaveEmpty();

        this->clear();
        this->slots = takenSlots;
        this->elementCount = takenCount;
        this->capacity = takenCapacity;
        return *this;
    }

    /// Build a list from the arguments, in order.
    /// @param values Elements to copy, front to back.
    /// @return A list holding those elements.
    template <typename... A>
    static ArrayList<E> of(const A&... values)
    {
        // Append each argument in order.
        ArrayList<E> list;
        (list.push(values), ...);
        return list;
    }

    /// Insert value at the back of the list.
    /// @param value Value to insert.
    void push(const E& value) override
    {
        // Grow when every slot holds an element.
        if (this->elementCount == this->capacity)
        {
            this->grow();
        }

        // Construct the new element in the first free slot.
        new (this->slots[this->elementCount].bytes) E(value);
        this->elementCount++;
    }

    /// Remove the value at the back of the list.
    /// @return The removed value.
    E pop() override
    {
        // Reject an empty list.
        if (this->elementCount == 0)
        {
            throw Exception("empty");
        }

        // Move the back value out, then destroy its slot.
        E* slot = this->elementAt(this->elementCount - 1);
        auto taken = static_cast<E&&>(*slot);
        slot->~E();
        this->elementCount--;
        return taken;
    }

    /// Insert value at the front of the list.
    /// @param value Value to insert.
    void unshift(const E& value) override
    {
        // Grow when every slot holds an element.
        if (this->elementCount == this->capacity)
        {
            this->grow();
        }

        // Construct the first element in the first slot.
        if (this->elementCount == 0)
        {
            new (this->slots[0].bytes) E(value);
            this->elementCount++;
            return;
        }

        // Open a constructed slot at the back by moving the last element there.
        E* last = this->elementAt(this->elementCount - 1);
        new (this->slots[this->elementCount].bytes) E(static_cast<E&&>(*last));

        // Slide the earlier elements one slot toward the back.
        for (size_t index = this->elementCount - 1; index > 0; index--)
        {
            *this->elementAt(index) = static_cast<E&&>(*this->elementAt(index - 1));
        }

        // Store the new value in the front slot.
        *this->elementAt(0) = value;
        this->elementCount++;
    }

    /// Remove the value at the front of the list.
    /// @return The removed value.
    E shift() override
    {
        // Reject an empty list.
        if (this->elementCount == 0)
        {
            throw Exception("empty");
        }

        // Move the front value out.
        auto taken = static_cast<E&&>(*this->elementAt(0));

        // Slide the later elements one slot toward the front.
        for (size_t index = 0; index + 1 < this->elementCount; index++)
        {
            *this->elementAt(index) = static_cast<E&&>(*this->elementAt(index + 1));
        }

        // Destroy the moved-from slot at the back.
        this->elementAt(this->elementCount - 1)->~E();
        this->elementCount--;
        return taken;
    }

    /// Return the element at index.
    /// @param index Zero-based index.
    /// @return The element at that index.
    E& operator[](size_t index) override
    {
        // Reject an index past the last element.
        if (index >= this->elementCount)
        {
            throw Exception("index");
        }

        return *this->elementAt(index);
    }

    /// Return the element at index.
    /// @param index Zero-based index.
    /// @return The element at that index.
    const E& operator[](size_t index) const override
    {
        // Reject an index past the last element.
        if (index >= this->elementCount)
        {
            throw Exception("index");
        }

        return *this->elementAt(index);
    }

    /// Return how many elements the list holds.
    /// @return The element count.
    size_t count() const override
    {
        return this->elementCount;
    }

    /// A position in an ArrayList, used to walk elements.
    class Iterator
    {
    private:
        friend class ArrayList;

        E* position;

        Iterator(E* position)
            : position(position)
        {
        }

    public:
        /// Read the element at this position.
        /// @return The element.
        E& operator*() const
        {
            return *this->position;
        }

        /// Advance to the next element.
        /// @return This iterator.
        Iterator& operator++()
        {
            // Advance to the next stored element.
            this->position++;
            return *this;
        }

        /// Report whether two positions differ.
        /// @param other Position to compare.
        /// @return True when the positions differ.
        bool operator!=(const Iterator& other) const
        {
            return this->position != other.position;
        }
    };

    /// A position in a const ArrayList, used to walk elements.
    class ConstIterator
    {
    private:
        friend class ArrayList;

        const E* position;

        ConstIterator(const E* position)
            : position(position)
        {
        }

    public:
        /// Read the element at this position.
        /// @return The element.
        const E& operator*() const
        {
            return *this->position;
        }

        /// Advance to the next element.
        /// @return This iterator.
        ConstIterator& operator++()
        {
            // Advance to the next stored element.
            this->position++;
            return *this;
        }

        /// Report whether two positions differ.
        /// @param other Position to compare.
        /// @return True when the positions differ.
        bool operator!=(const ConstIterator& other) const
        {
            return this->position != other.position;
        }
    };

    /// Return the position of the first element.
    /// @return The start of the walk. Equal to end when the list is empty.
    Iterator begin()
    {
        // Return a null position when the list is empty.
        if (this->elementCount == 0)
        {
            return Iterator(nullptr);
        }

        return Iterator(this->elementAt(0));
    }

    /// Return the position past the last element.
    /// @return The end of the walk.
    Iterator end()
    {
        // Return a null position when the list is empty.
        if (this->elementCount == 0)
        {
            return Iterator(nullptr);
        }

        return Iterator(this->elementAt(0) + this->elementCount);
    }

    /// Return the position of the first element.
    /// @return The start of the walk. Equal to end when the list is empty.
    ConstIterator begin() const
    {
        // Return a null position when the list is empty.
        if (this->elementCount == 0)
        {
            return ConstIterator(nullptr);
        }

        return ConstIterator(this->elementAt(0));
    }

    /// Return the position past the last element.
    /// @return The end of the walk.
    ConstIterator end() const
    {
        // Return a null position when the list is empty.
        if (this->elementCount == 0)
        {
            return ConstIterator(nullptr);
        }

        return ConstIterator(this->elementAt(0) + this->elementCount);
    }

    /// Report whether both lists hold equal elements in the same order.
    /// @param other List to compare.
    /// @return True when both lists have the same count and equal elements at each index.
    bool equals(const ArrayList<E>& other) const
    {
        // Reject lists of different lengths.
        if (this->elementCount != other.elementCount)
        {
            return false;
        }

        // Compare each element in order.
        for (size_t index = 0; index < this->elementCount; index++)
        {
            if (!(*this->elementAt(index) == *other.elementAt(index)))
            {
                return false;
            }
        }

        return true;
    }

    /// Hash this list from its elements in order.
    /// @return The combined element hash.
    size_t hash() const
    {
        size_t hashed = 0;

        // Mix each element hash in order.
        for (const auto& value : *this)
        {
            hashed = hashed * 31 + Object<ArrayList<E>>::hashOf(value);
        }

        return hashed;
    }

    /// Format this list as "[a, b, c]".
    /// @return The formatted list text.
    String toString() const
    {
        // Format each element separated by ", " inside brackets.
        StringBuilder builder;
        builder.append("[");
        bool first = true;

        for (const auto& value : *this)
        {
            if (!first)
            {
                builder.append(", ");
            }

            builder.append(value);
            first = false;
        }

        builder.append("]");
        return builder.toString();
    }
};

}
