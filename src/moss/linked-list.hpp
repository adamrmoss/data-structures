#pragma once

#include <stddef.h>

#include <moss/exception.hpp>
#include <moss/list.hpp>
#include <moss/object.hpp>
#include <moss/string-builder.hpp>
#include <moss/string.hpp>

namespace moss
{

/// Doubly-linked list. Insertion and removal at either end relinks one node.
/// @tparam E Element type. Copied in and moved out.
template <typename E>
class LinkedList : public List<E>, public Object<LinkedList<E>>
{
private:
    // One element and its neighbors. previous and next are null at an end.
    struct Node
    {
        E value;
        Node* previous;
        Node* next;
    };

    Node* head;
    Node* tail;
    size_t elementCount;

    void leaveEmpty()
    {
        // Drop the nodes without releasing them.
        this->head = nullptr;
        this->tail = nullptr;
        this->elementCount = 0;
    }

    void clear()
    {
        // Release every node the list owns.
        Node* current = this->head;

        while (current != nullptr)
        {
            Node* next = current->next;
            delete current;
            current = next;
        }

        this->leaveEmpty();
    }

    const Node* nodeAt(size_t index) const
    {
        // Reject an index past the last element.
        if (index >= this->elementCount)
        {
            throw Exception("index");
        }

        // Walk from the nearer end.
        if (index < this->elementCount / 2)
        {
            const Node* current = this->head;

            for (size_t step = 0; step < index; step++)
            {
                current = current->next;
            }

            return current;
        }

        const Node* current = this->tail;

        for (size_t step = this->elementCount - 1; step > index; step--)
        {
            current = current->previous;
        }

        return current;
    }

    Node* nodeAt(size_t index)
    {
        // Reuse the const walk. The list is not const here.
        return const_cast<Node*>(static_cast<const LinkedList<E>*>(this)->nodeAt(index));
    }

public:
    /// Construct an empty list.
    LinkedList()
        : head(nullptr),
          tail(nullptr),
          elementCount(0)
    {
    }

    /// Release every node.
    ~LinkedList() override
    {
        this->clear();
    }

    /// Copy the elements from other, front to back.
    /// @param other List to copy.
    LinkedList(const LinkedList& other)
        : head(nullptr),
          tail(nullptr),
          elementCount(0)
    {
        // Append each element from front to back.
        const Node* current = other.head;

        while (current != nullptr)
        {
            this->push(current->value);
            current = current->next;
        }
    }

    /// Replace these elements with a copy of other.
    /// @param other List to copy.
    /// @return This list.
    LinkedList& operator=(const LinkedList& other)
    {
        // Keep the current nodes when other is this list.
        if (this == &other)
        {
            return *this;
        }

        // Copy before releasing the current nodes.
        auto copy = LinkedList<E>(other);
        this->clear();
        this->head = copy.head;
        this->tail = copy.tail;
        this->elementCount = copy.elementCount;
        copy.leaveEmpty();
        return *this;
    }

    /// Take the nodes from other and leave other empty.
    /// @param other List to take.
    LinkedList(LinkedList&& other)
        : head(other.head),
          tail(other.tail),
          elementCount(other.elementCount)
    {
        // Leave the source holding no nodes.
        other.leaveEmpty();
    }

    /// Take the nodes from other and leave other empty.
    /// @param other List to take.
    /// @return This list.
    LinkedList& operator=(LinkedList&& other)
    {
        // Keep the current nodes when other is this list.
        if (this == &other)
        {
            return *this;
        }

        // Take the source nodes, then leave the source empty, before releasing ours.
        Node* takenHead = other.head;
        Node* takenTail = other.tail;
        size_t takenCount = other.elementCount;
        other.leaveEmpty();

        this->clear();
        this->head = takenHead;
        this->tail = takenTail;
        this->elementCount = takenCount;
        return *this;
    }

    /// Build a list from the arguments, in order.
    /// @param values Elements to copy, front to back.
    /// @return A list holding those elements.
    template <typename... A>
    static LinkedList<E> of(const A&... values)
    {
        // Append each argument in order.
        LinkedList<E> list;
        (list.push(values), ...);
        return list;
    }

    /// Insert value at the back of the list.
    /// @param value Value to insert.
    void push(const E& value) override
    {
        // Link a node after the current tail.
        auto node = new Node{value, this->tail, nullptr};

        // Point both ends at the first node.
        if (this->tail == nullptr)
        {
            this->head = node;
        }
        else
        {
            this->tail->next = node;
        }

        this->tail = node;
        this->elementCount++;
    }

    /// Remove the value at the back of the list.
    /// @return The removed value.
    E pop() override
    {
        // Reject an empty list.
        if (this->tail == nullptr)
        {
            throw Exception("empty");
        }

        // Move the back value out, then unlink that node.
        Node* node = this->tail;
        auto taken = static_cast<E&&>(node->value);
        this->tail = node->previous;

        // Clear the head when no tail remains.
        if (this->tail == nullptr)
        {
            this->head = nullptr;
        }
        else
        {
            this->tail->next = nullptr;
        }

        delete node;
        this->elementCount--;
        return taken;
    }

    /// Insert value at the front of the list.
    /// @param value Value to insert.
    void unshift(const E& value) override
    {
        // Link a node before the current head.
        auto node = new Node{value, nullptr, this->head};

        // Point both ends at the first node.
        if (this->head == nullptr)
        {
            this->tail = node;
        }
        else
        {
            this->head->previous = node;
        }

        this->head = node;
        this->elementCount++;
    }

    /// Remove the value at the front of the list.
    /// @return The removed value.
    E shift() override
    {
        // Reject an empty list.
        if (this->head == nullptr)
        {
            throw Exception("empty");
        }

        // Move the front value out, then unlink that node.
        Node* node = this->head;
        auto taken = static_cast<E&&>(node->value);
        this->head = node->next;

        // Clear the tail when no head remains.
        if (this->head == nullptr)
        {
            this->tail = nullptr;
        }
        else
        {
            this->head->previous = nullptr;
        }

        delete node;
        this->elementCount--;
        return taken;
    }

    /// Return the element at index.
    /// @param index Zero-based index.
    /// @return The element at that index.
    E& operator[](size_t index) override
    {
        return this->nodeAt(index)->value;
    }

    /// Return the element at index.
    /// @param index Zero-based index.
    /// @return The element at that index.
    const E& operator[](size_t index) const override
    {
        return this->nodeAt(index)->value;
    }

    /// Return how many elements the list holds.
    /// @return The element count.
    size_t count() const override
    {
        return this->elementCount;
    }

    /// A position in a LinkedList, used to walk elements.
    class Iterator
    {
    private:
        friend class LinkedList;

        Node* position;

        Iterator(Node* position)
            : position(position)
        {
        }

    public:
        /// Read the element at this position.
        /// @return The element.
        E& operator*() const
        {
            return this->position->value;
        }

        /// Advance to the next element.
        /// @return This iterator.
        Iterator& operator++()
        {
            // Advance to the next node.
            this->position = this->position->next;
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

    /// A position in a const LinkedList, used to walk elements.
    class ConstIterator
    {
    private:
        friend class LinkedList;

        const Node* position;

        ConstIterator(const Node* position)
            : position(position)
        {
        }

    public:
        /// Read the element at this position.
        /// @return The element.
        const E& operator*() const
        {
            return this->position->value;
        }

        /// Advance to the next element.
        /// @return This iterator.
        ConstIterator& operator++()
        {
            // Advance to the next node.
            this->position = this->position->next;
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
        return Iterator(this->head);
    }

    /// Return the position past the last element.
    /// @return The end of the walk.
    Iterator end()
    {
        return Iterator(nullptr);
    }

    /// Return the position of the first element.
    /// @return The start of the walk. Equal to end when the list is empty.
    ConstIterator begin() const
    {
        return ConstIterator(this->head);
    }

    /// Return the position past the last element.
    /// @return The end of the walk.
    ConstIterator end() const
    {
        return ConstIterator(nullptr);
    }

    /// Report whether both lists hold equal elements in the same order.
    /// @param other List to compare.
    /// @return True when both lists have the same count and equal elements at each position.
    bool equals(const LinkedList<E>& other) const
    {
        // Reject lists of different lengths.
        if (this->elementCount != other.elementCount)
        {
            return false;
        }

        // Walk both chains in lockstep and compare each element.
        Node* left = this->head;
        Node* right = other.head;

        while (left != nullptr)
        {
            if (!(left->value == right->value))
            {
                return false;
            }

            left = left->next;
            right = right->next;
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
            hashed = hashed * 31 + Object<LinkedList<E>>::hashOf(value);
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
