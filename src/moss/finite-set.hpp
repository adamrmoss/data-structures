#pragma once

#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <moss/exception.hpp>
#include <moss/object.hpp>
#include <moss/string-builder.hpp>
#include <moss/string.hpp>

namespace moss
{

/// Finite subset of `{0, 1, …, n-1}`. Flags live in native `size_t` words.
class FiniteSet : public Object<FiniteSet>
{
private:
    // Bits in one native word.
    static constexpr size_t BITS_PER_WORD = sizeof(size_t) * CHAR_BIT;

    size_t* flags;
    size_t wordCount;
    size_t universeSize;
    size_t elementCount;

    void leaveEmpty()
    {
        // Drop the words without releasing them.
        this->flags = nullptr;
        this->wordCount = 0;
        this->universeSize = 0;
        this->elementCount = 0;
    }

    void clear()
    {
        // Release the words this set owns.
        delete[] this->flags;
        this->leaveEmpty();
    }

    size_t wordsFor(size_t universe) const
    {
        // An empty universe holds no words.
        if (universe == 0)
        {
            return 0;
        }

        // Reject a ceiling that would wrap.
        if (universe > SIZE_MAX - (FiniteSet::BITS_PER_WORD - 1))
        {
            throw Exception("universe");
        }

        return (universe + FiniteSet::BITS_PER_WORD - 1) / FiniteSet::BITS_PER_WORD;
    }

    size_t lastWordMask() const
    {
        // A universe that fills every word uses every bit of the last word.
        size_t used = this->universeSize % FiniteSet::BITS_PER_WORD;

        if (this->universeSize == 0 || used == 0)
        {
            return static_cast<size_t>(-1);
        }

        return (static_cast<size_t>(1) << used) - 1;
    }

    void maskLastWord()
    {
        // Clear unused high bits in the last word.
        if (this->wordCount == 0)
        {
            return;
        }

        this->flags[this->wordCount - 1] &= this->lastWordMask();
    }

    size_t countPresent() const
    {
        // Count set bits across every flag word.
        size_t total = 0;

        for (size_t word = 0; word < this->wordCount; word++)
        {
            size_t bits = this->flags[word];

            while (bits != 0)
            {
                bits &= bits - 1;
                total++;
            }
        }

        return total;
    }

    void allocate(size_t universe)
    {
        this->universeSize = universe;
        this->wordCount = this->wordsFor(universe);
        this->elementCount = 0;

        // Leave an empty universe holding no words.
        if (this->wordCount == 0)
        {
            this->flags = nullptr;
            return;
        }

        this->flags = new size_t[this->wordCount];
        memset(this->flags, 0, this->wordCount * sizeof(size_t));
    }

    void validateIndex(size_t index) const
    {
        // Reject an index outside the universe.
        if (index >= this->universeSize)
        {
            throw Exception("index");
        }
    }

    size_t wordOf(size_t index) const
    {
        return index / FiniteSet::BITS_PER_WORD;
    }

    size_t maskOf(size_t index) const
    {
        return static_cast<size_t>(1) << (index % FiniteSet::BITS_PER_WORD);
    }

    bool holds(size_t index) const
    {
        return (this->flags[this->wordOf(index)] & this->maskOf(index)) != 0;
    }

    void requireSameUniverse(const FiniteSet& other) const
    {
        // Algebra is defined only when both sets share a universe.
        if (this->universeSize != other.universeSize)
        {
            throw Exception("universe");
        }
    }

    size_t nextPresent(size_t index) const
    {
        // Walk upward until a present index appears or the universe ends.
        while (index < this->universeSize)
        {
            if (this->holds(index))
            {
                return index;
            }

            index++;
        }

        return this->universeSize;
    }

public:
    /// Construct an empty subset of `{0, 1, …, universe-1}`.
    /// @param universe Count of indices in the universe.
    explicit FiniteSet(size_t universe)
        : flags(nullptr),
          wordCount(0),
          universeSize(0),
          elementCount(0)
    {
        this->allocate(universe);
    }

    /// Release every flag word.
    ~FiniteSet()
    {
        this->clear();
    }

    /// Copy the flags from other.
    /// @param other Set to copy.
    FiniteSet(const FiniteSet& other)
        : flags(nullptr),
          wordCount(0),
          universeSize(0),
          elementCount(0)
    {
        this->allocate(other.universeSize);
        this->elementCount = other.elementCount;

        // Copy each word when the source holds flags.
        if (other.wordCount > 0)
        {
            memcpy(this->flags, other.flags, other.wordCount * sizeof(size_t));
        }
    }

    /// Replace these flags with a copy of other.
    /// @param other Set to copy.
    /// @return This set.
    FiniteSet& operator=(const FiniteSet& other)
    {
        // Keep the current flags when other is this set.
        if (this == &other)
        {
            return *this;
        }

        // Copy before releasing the current flags.
        auto copy = FiniteSet(other);
        this->clear();
        this->flags = copy.flags;
        this->wordCount = copy.wordCount;
        this->universeSize = copy.universeSize;
        this->elementCount = copy.elementCount;
        copy.leaveEmpty();
        return *this;
    }

    /// Take the flags from other and leave other empty.
    /// @param other Set to take.
    FiniteSet(FiniteSet&& other)
        : flags(other.flags),
          wordCount(other.wordCount),
          universeSize(other.universeSize),
          elementCount(other.elementCount)
    {
        // Leave the source holding no words.
        other.leaveEmpty();
    }

    /// Take the flags from other and leave other empty.
    /// @param other Set to take.
    /// @return This set.
    FiniteSet& operator=(FiniteSet&& other)
    {
        // Keep the current flags when other is this set.
        if (this == &other)
        {
            return *this;
        }

        // Take the source flags, then leave the source empty, before releasing ours.
        size_t* takenFlags = other.flags;
        size_t takenWords = other.wordCount;
        size_t takenUniverse = other.universeSize;
        size_t takenCount = other.elementCount;
        other.leaveEmpty();

        this->clear();
        this->flags = takenFlags;
        this->wordCount = takenWords;
        this->universeSize = takenUniverse;
        this->elementCount = takenCount;
        return *this;
    }

    /// Insert index when it is absent.
    /// @param index Index to insert.
    void add(size_t index)
    {
        this->validateIndex(index);

        // Leave a present index in place.
        if (this->holds(index))
        {
            return;
        }

        this->flags[this->wordOf(index)] |= this->maskOf(index);
        this->elementCount++;
    }

    /// Remove index.
    /// @param index Index to remove.
    void remove(size_t index)
    {
        this->validateIndex(index);

        // Reject an index that is absent.
        if (!this->holds(index))
        {
            throw Exception("value");
        }

        this->flags[this->wordOf(index)] &= ~this->maskOf(index);
        this->elementCount--;
    }

    /// Report whether index is present.
    /// @param index Index to find.
    /// @return True when the index is present.
    bool contains(size_t index) const
    {
        this->validateIndex(index);
        return this->holds(index);
    }

    /// Return how many indices the set holds.
    /// @return The index count.
    size_t count() const
    {
        return this->elementCount;
    }

    /// Report whether the set holds no indices.
    /// @return True when the set is empty.
    bool isEmpty() const
    {
        return this->count() == 0;
    }

    /// Return the universe size.
    /// @return The count of indices in the universe.
    size_t universe() const
    {
        return this->universeSize;
    }

    /// Return the union of this set and other.
    /// @param other Set to unite with this set.
    /// @return A set holding every index present in either set.
    FiniteSet unite(const FiniteSet& other) const
    {
        this->requireSameUniverse(other);
        auto result = FiniteSet(this->universeSize);

        // Or each pair of words, then count the present indices.
        for (size_t word = 0; word < this->wordCount; word++)
        {
            result.flags[word] = this->flags[word] | other.flags[word];
        }

        result.maskLastWord();
        result.elementCount = result.countPresent();
        return result;
    }

    /// Return the union of this set and other.
    /// @param other Set to unite with this set.
    /// @return A set holding every index present in either set.
    FiniteSet operator|(const FiniteSet& other) const
    {
        return this->unite(other);
    }

    /// Return the intersection of this set and other.
    /// @param other Set to intersect with this set.
    /// @return A set holding every index present in both sets.
    FiniteSet intersect(const FiniteSet& other) const
    {
        this->requireSameUniverse(other);
        auto result = FiniteSet(this->universeSize);

        // And each pair of words, then count the present indices.
        for (size_t word = 0; word < this->wordCount; word++)
        {
            result.flags[word] = this->flags[word] & other.flags[word];
        }

        result.maskLastWord();
        result.elementCount = result.countPresent();
        return result;
    }

    /// Return the intersection of this set and other.
    /// @param other Set to intersect with this set.
    /// @return A set holding every index present in both sets.
    FiniteSet operator&(const FiniteSet& other) const
    {
        return this->intersect(other);
    }

    /// Return the indices present here and absent from other.
    /// @param other Set to subtract from this set.
    /// @return A set holding every index present here and absent from other.
    FiniteSet difference(const FiniteSet& other) const
    {
        this->requireSameUniverse(other);
        auto result = FiniteSet(this->universeSize);

        // Keep bits that are set here and clear in other.
        for (size_t word = 0; word < this->wordCount; word++)
        {
            result.flags[word] = this->flags[word] & ~other.flags[word];
        }

        result.maskLastWord();
        result.elementCount = result.countPresent();
        return result;
    }

    /// Return the indices present here and absent from other.
    /// @param other Set to subtract from this set.
    /// @return A set holding every index present here and absent from other.
    FiniteSet operator-(const FiniteSet& other) const
    {
        return this->difference(other);
    }

    /// Return the indices in the universe that this set does not hold.
    /// @return A set holding every absent index.
    FiniteSet complement() const
    {
        auto result = FiniteSet(this->universeSize);

        // Flip each word, then clear unused high bits in the last word.
        for (size_t word = 0; word < this->wordCount; word++)
        {
            result.flags[word] = ~this->flags[word];
        }

        result.maskLastWord();
        result.elementCount = this->universeSize - this->elementCount;
        return result;
    }

    /// A position in a FiniteSet, used to walk present indices in order.
    class Iterator
    {
    private:
        friend class FiniteSet;

        const FiniteSet* set;
        size_t index;

        Iterator(const FiniteSet* set, size_t index)
            : set(set),
              index(index)
        {
        }

    public:
        /// Read the index at this position.
        /// @return The index.
        size_t operator*() const
        {
            return this->index;
        }

        /// Advance to the next present index.
        /// @return This iterator.
        Iterator& operator++()
        {
            // Move to the next present index, or to the end of the universe.
            this->index = this->set->nextPresent(this->index + 1);
            return *this;
        }

        /// Report whether two positions differ.
        /// @param other Position to compare.
        /// @return True when the positions differ.
        bool operator!=(const Iterator& other) const
        {
            return this->index != other.index;
        }
    };

    /// Return the position of the first present index.
    /// @return The start of the walk. Equal to end when the set is empty.
    Iterator begin() const
    {
        return Iterator(this, this->nextPresent(0));
    }

    /// Return the position past the last present index.
    /// @return The end of the walk.
    Iterator end() const
    {
        return Iterator(this, this->universeSize);
    }

    /// Report whether both sets hold the same present indices.
    /// @param other Set to compare.
    /// @return True when both sets have the same count and identical membership.
    bool equals(const FiniteSet& other) const
    {
        // Reject sets with different element counts.
        if (this->elementCount != other.elementCount)
        {
            return false;
        }

        // Verify every present index exists in other.
        for (auto index : *this)
        {
            if (index >= other.universeSize || !other.holds(index))
            {
                return false;
            }
        }

        return true;
    }

    /// Hash this set from its present indices, independent of universe size.
    /// @return The combined index hash.
    size_t hash() const
    {
        size_t hashed = 0;

        // Sum each present index hash so the result depends only on membership.
        for (auto index : *this)
        {
            hashed += Object<FiniteSet>::hashOf(index);
        }

        return hashed;
    }

    /// Format this set as "{0, 2}".
    /// @return The formatted set text.
    String toString() const
    {
        // Format each present index separated by ", " inside braces.
        StringBuilder builder;
        builder.append("{");
        bool first = true;

        for (auto index : *this)
        {
            if (!first)
            {
                builder.append(", ");
            }

            builder.append(index);
            first = false;
        }

        builder.append("}");
        return builder.toString();
    }
};

}
