#pragma once

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <moss/array-list.hpp>
#include <moss/dictionary.hpp>
#include <moss/exception.hpp>
#include <moss/object.hpp>
#include <moss/pair.hpp>
#include <moss/string.hpp>
#include <moss/text.hpp>

namespace moss
{

/// Hash table. Lookup uses the key hash, then equality. Collisions chain in one bucket.
/// @tparam K Key type. Supplies hash and equality.
/// @tparam V Value type. Default-constructed for a missing key.
template <typename K, typename V>
class HashTable : public Dictionary<K, V>, public Object<HashTable<K, V>>
{
private:
    // One entry and the next collision in the same bucket.
    struct Node
    {
        Pair<K, V> entry;
        Node* next;
    };

    // First allocation. Later growth doubles this.
    static constexpr size_t INITIAL_BUCKETS = 4;

    Node** buckets;
    size_t bucketCount;
    size_t elementCount;

    void leaveEmpty()
    {
        // Drop the buckets without releasing them.
        this->buckets = nullptr;
        this->bucketCount = 0;
        this->elementCount = 0;
    }

    void clear()
    {
        // Release every node, then the bucket array.
        if (this->buckets != nullptr)
        {
            for (size_t index = 0; index < this->bucketCount; index++)
            {
                Node* current = this->buckets[index];

                while (current != nullptr)
                {
                    Node* next = current->next;
                    delete current;
                    current = next;
                }
            }

            delete[] this->buckets;
        }

        this->leaveEmpty();
    }

    size_t bucketOf(const K& key, size_t count) const
    {
        return key.hash() % count;
    }

    Node* findNode(const K& key) const
    {
        // An empty table holds no node.
        if (this->bucketCount == 0)
        {
            return nullptr;
        }

        // Walk the chain for this hash.
        Node* current = this->buckets[this->bucketOf(key, this->bucketCount)];

        while (current != nullptr)
        {
            if (current->entry.key == key)
            {
                return current;
            }

            current = current->next;
        }

        return nullptr;
    }

    void grow()
    {
        size_t newCount = HashTable::INITIAL_BUCKETS;

        // Double a table that already exists. Reject a double that would wrap.
        if (this->bucketCount > 0)
        {
            if (this->bucketCount > SIZE_MAX / 2)
            {
                throw Exception("capacity");
            }

            newCount = this->bucketCount * 2;
        }

        // Allocate empty buckets, then relink every live node.
        auto nextBuckets = new Node*[newCount];
        memset(nextBuckets, 0, newCount * sizeof(Node*));

        if (this->buckets != nullptr)
        {
            for (size_t index = 0; index < this->bucketCount; index++)
            {
                Node* current = this->buckets[index];

                while (current != nullptr)
                {
                    Node* next = current->next;
                    size_t slot = this->bucketOf(current->entry.key, newCount);
                    current->next = nextBuckets[slot];
                    nextBuckets[slot] = current;
                    current = next;
                }
            }

            delete[] this->buckets;
        }

        this->buckets = nextBuckets;
        this->bucketCount = newCount;
    }

    Node* insertDefault(const K& key)
    {
        // Grow before the first insert, and again when the next insert would fill every bucket.
        if (this->bucketCount == 0 || this->elementCount >= this->bucketCount)
        {
            this->grow();
        }

        // Link a default value at the front of the bucket.
        size_t slot = this->bucketOf(key, this->bucketCount);
        auto node = new Node{Pair<K, V>{key, V()}, this->buckets[slot]};
        this->buckets[slot] = node;
        this->elementCount++;
        return node;
    }

public:
    /// Construct an empty table.
    HashTable()
        : buckets(nullptr),
          bucketCount(0),
          elementCount(0)
    {
    }

    /// Release every entry.
    ~HashTable() override
    {
        this->clear();
    }

    /// Copy the entries from other.
    /// @param other Table to copy.
    HashTable(const HashTable& other)
        : buckets(nullptr),
          bucketCount(0),
          elementCount(0)
    {
        // Insert a copy of every entry.
        for (const auto& entry : other)
        {
            (*this)[entry.key] = entry.value;
        }
    }

    /// Replace these entries with a copy of other.
    /// @param other Table to copy.
    /// @return This table.
    HashTable& operator=(const HashTable& other)
    {
        // Keep the current entries when other is this table.
        if (this == &other)
        {
            return *this;
        }

        // Copy before releasing the current entries.
        auto copy = HashTable<K, V>(other);
        this->clear();
        this->buckets = copy.buckets;
        this->bucketCount = copy.bucketCount;
        this->elementCount = copy.elementCount;
        copy.leaveEmpty();
        return *this;
    }

    /// Take the entries from other and leave other empty.
    /// @param other Table to take.
    HashTable(HashTable&& other)
        : buckets(other.buckets),
          bucketCount(other.bucketCount),
          elementCount(other.elementCount)
    {
        // Leave the source holding no buckets.
        other.leaveEmpty();
    }

    /// Take the entries from other and leave other empty.
    /// @param other Table to take.
    /// @return This table.
    HashTable& operator=(HashTable&& other)
    {
        // Keep the current entries when other is this table.
        if (this == &other)
        {
            return *this;
        }

        // Take the source buckets, then leave the source empty, before releasing ours.
        Node** takenBuckets = other.buckets;
        size_t takenBucketsCount = other.bucketCount;
        size_t takenCount = other.elementCount;
        other.leaveEmpty();

        this->clear();
        this->buckets = takenBuckets;
        this->bucketCount = takenBucketsCount;
        this->elementCount = takenCount;
        return *this;
    }

    /// Return the value for key. Insert a default value when the key is absent.
    /// @param key Key to find or insert.
    /// @return The value stored for key.
    V& operator[](const K& key) override
    {
        Node* node = this->findNode(key);

        // Insert a default value when the key is absent.
        if (node == nullptr)
        {
            node = this->insertDefault(key);
        }

        return node->entry.value;
    }

    /// Return the value for key.
    /// @param key Key to find.
    /// @return The value stored for key.
    const V& operator[](const K& key) const override
    {
        Node* node = this->findNode(key);

        // Reject a missing key.
        if (node == nullptr)
        {
            throw Exception("key");
        }

        return node->entry.value;
    }

    /// Remove key and return its value.
    /// @param key Key to remove.
    /// @return The removed value.
    V remove(const K& key) override
    {
        // Reject a missing key, including an empty table.
        if (this->bucketCount == 0)
        {
            throw Exception("key");
        }

        size_t slot = this->bucketOf(key, this->bucketCount);
        Node* current = this->buckets[slot];
        Node* previous = nullptr;

        // Walk the chain until the key appears.
        while (current != nullptr)
        {
            if (current->entry.key == key)
            {
                auto taken = static_cast<V&&>(current->entry.value);

                if (previous == nullptr)
                {
                    this->buckets[slot] = current->next;
                }
                else
                {
                    previous->next = current->next;
                }

                delete current;
                this->elementCount--;
                return taken;
            }

            previous = current;
            current = current->next;
        }

        throw Exception("key");
    }

    /// Report whether key is present.
    /// @param key Key to find.
    /// @return True when the key is present.
    bool contains(const K& key) const override
    {
        return this->findNode(key) != nullptr;
    }

    /// Return every entry as a list of pairs.
    /// @return A snapshot of the entries.
    ArrayList<Pair<K, V>> toList() const override
    {
        ArrayList<Pair<K, V>> entries;

        // Copy every live entry.
        for (const auto& entry : *this)
        {
            entries.push(entry);
        }

        return entries;
    }

    /// Return how many entries the table holds.
    /// @return The entry count.
    size_t count() const override
    {
        return this->elementCount;
    }

    /// A position in a HashTable, used to walk entries.
    class Iterator
    {
    private:
        friend class HashTable;

        HashTable* table;
        size_t bucket;
        Node* node;

        Iterator(HashTable* table, size_t bucket, Node* node)
            : table(table),
              bucket(bucket),
              node(node)
        {
            this->settle();
        }

        void settle()
        {
            // Walk forward to the next live node.
            while (this->table != nullptr && this->node == nullptr && this->bucket < this->table->bucketCount)
            {
                this->node = this->table->buckets[this->bucket];

                if (this->node == nullptr)
                {
                    this->bucket++;
                }
            }
        }

    public:
        /// Read the entry at this position.
        /// @return The entry.
        Pair<K, V>& operator*() const
        {
            return this->node->entry;
        }

        /// Advance to the next entry.
        /// @return This iterator.
        Iterator& operator++()
        {
            // Step to the next node in this chain, then settle on a live entry.
            if (this->node != nullptr)
            {
                this->node = this->node->next;

                if (this->node == nullptr)
                {
                    this->bucket++;
                }
            }

            this->settle();
            return *this;
        }

        /// Report whether two positions differ.
        /// @param other Position to compare.
        /// @return True when the positions differ.
        bool operator!=(const Iterator& other) const
        {
            return this->node != other.node;
        }
    };

    /// A position in a const HashTable, used to walk entries.
    class ConstIterator
    {
    private:
        friend class HashTable;

        const HashTable* table;
        size_t bucket;
        const Node* node;

        ConstIterator(const HashTable* table, size_t bucket, const Node* node)
            : table(table),
              bucket(bucket),
              node(node)
        {
            this->settle();
        }

        void settle()
        {
            // Walk forward to the next live node.
            while (this->table != nullptr && this->node == nullptr && this->bucket < this->table->bucketCount)
            {
                this->node = this->table->buckets[this->bucket];

                if (this->node == nullptr)
                {
                    this->bucket++;
                }
            }
        }

    public:
        /// Read the entry at this position.
        /// @return The entry.
        const Pair<K, V>& operator*() const
        {
            return this->node->entry;
        }

        /// Advance to the next entry.
        /// @return This iterator.
        ConstIterator& operator++()
        {
            // Step to the next node in this chain, then settle on a live entry.
            if (this->node != nullptr)
            {
                this->node = this->node->next;

                if (this->node == nullptr)
                {
                    this->bucket++;
                }
            }

            this->settle();
            return *this;
        }

        /// Report whether two positions differ.
        /// @param other Position to compare.
        /// @return True when the positions differ.
        bool operator!=(const ConstIterator& other) const
        {
            return this->node != other.node;
        }
    };

    /// Return the position of the first entry.
    /// @return The start of the walk. Equal to end when the table is empty.
    Iterator begin()
    {
        return Iterator(this, 0, nullptr);
    }

    /// Return the position past the last entry.
    /// @return The end of the walk.
    Iterator end()
    {
        return Iterator(this, this->bucketCount, nullptr);
    }

    /// Return the position of the first entry.
    /// @return The start of the walk. Equal to end when the table is empty.
    ConstIterator begin() const
    {
        return ConstIterator(this, 0, nullptr);
    }

    /// Return the position past the last entry.
    /// @return The end of the walk.
    ConstIterator end() const
    {
        return ConstIterator(this, this->bucketCount, nullptr);
    }

    /// Report whether both tables hold the same key-value pairs.
    /// @param other Table to compare.
    /// @return True when both tables have the same count and identical entries.
    bool equals(const HashTable<K, V>& other) const
    {
        // Reject tables with different entry counts.
        if (this->elementCount != other.elementCount)
        {
            return false;
        }

        // Verify every key maps to an equal value in other.
        for (const auto& entry : *this)
        {
            if (!other.contains(entry.key) || !(other[entry.key] == entry.value))
            {
                return false;
            }
        }

        return true;
    }

    /// Hash this table from its entries, independent of bucket order.
    /// @return The combined entry hash.
    size_t hash() const
    {
        size_t hashed = 0;

        // Sum each entry hash so the result is independent of bucket layout.
        for (const auto& entry : *this)
        {
            hashed += Object<HashTable<K, V>>::hashOf(entry);
        }

        return hashed;
    }

    /// Format this table as "{key: value, ...}".
    /// @return The formatted dictionary text.
    String toString() const
    {
        // Format each entry as "key: value" and join with ", " inside braces.
        ArrayList<String> parts;

        for (const auto& entry : *this)
        {
            parts.push(String::of(entry.key) + String(": ") + String::of(entry.value));
        }

        return String("{") + joinStrings(parts, String(", ")) + String("}");
    }
};

}
