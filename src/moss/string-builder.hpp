#pragma once

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <moss/character.hpp>
#include <moss/exception.hpp>
#include <moss/object.hpp>
#include <moss/pair.hpp>
#include <moss/string.hpp>

namespace moss
{

/// Accumulates String parts and concatenates them in one allocation when `toString()` is called.
class StringBuilder : public Object<StringBuilder>
{
private:
    static constexpr size_t INITIAL_CAPACITY = 16;

    String* parts;
    size_t partCount;
    size_t capacity;
    size_t characterCount;

    void leaveEmpty()
    {
        // Drop ownership without releasing the buffer.
        this->parts = nullptr;
        this->partCount = 0;
        this->capacity = 0;
        this->characterCount = 0;
    }

    void release()
    {
        // Release the owned part array and reset counters.
        delete[] this->parts;
        this->leaveEmpty();
    }

    void grow()
    {
        size_t nextCapacity = StringBuilder::INITIAL_CAPACITY;

        // Double the existing capacity and reject wraparound.
        if (this->capacity > 0)
        {
            if (this->capacity > SIZE_MAX / 2)
            {
                throw Exception("capacity");
            }

            nextCapacity = this->capacity * 2;
        }

        // Allocate the larger array before moving existing parts.
        auto nextParts = new String[nextCapacity]();

        for (size_t index = 0; index < this->partCount; index++)
        {
            nextParts[index] = static_cast<String&&>(this->parts[index]);
        }

        delete[] this->parts;
        this->parts = nextParts;
        this->capacity = nextCapacity;
    }

public:
    /// Construct an empty builder.
    StringBuilder()
        : parts(nullptr),
          partCount(0),
          capacity(0),
          characterCount(0)
    {
    }

    /// Construct a builder starting with initial text.
    /// @param initial Initial text to append.
    explicit StringBuilder(const String& initial)
        : parts(nullptr),
          partCount(0),
          capacity(0),
          characterCount(0)
    {
        this->append(initial);
    }

    /// Release the owned parts array.
    ~StringBuilder()
    {
        this->release();
    }

    /// Copy the accumulated parts from other.
    /// @param other Builder to copy.
    StringBuilder(const StringBuilder& other)
        : parts(nullptr),
          partCount(0),
          capacity(0),
          characterCount(0)
    {
        // Leave empty when the source has no parts.
        if (other.partCount == 0)
        {
            return;
        }

        // Own a new array sized to other's capacity and copy live parts.
        this->parts = new String[other.capacity]();
        this->capacity = other.capacity;

        for (size_t index = 0; index < other.partCount; index++)
        {
            this->parts[index] = other.parts[index];
        }

        this->partCount = other.partCount;
        this->characterCount = other.characterCount;
    }

    /// Replace these parts with a copy of other.
    /// @param other Builder to copy.
    /// @return This builder.
    StringBuilder& operator=(const StringBuilder& other)
    {
        // Keep the current parts when other is this builder.
        if (this == &other)
        {
            return *this;
        }

        // Copy before releasing the current array.
        auto copy = StringBuilder(other);
        this->release();
        this->parts = copy.parts;
        this->partCount = copy.partCount;
        this->capacity = copy.capacity;
        this->characterCount = copy.characterCount;
        copy.leaveEmpty();
        return *this;
    }

    /// Take the parts from other and leave other empty.
    /// @param other Builder to take.
    StringBuilder(StringBuilder&& other)
        : parts(other.parts),
          partCount(other.partCount),
          capacity(other.capacity),
          characterCount(other.characterCount)
    {
        other.leaveEmpty();
    }

    /// Take the parts from other and leave other empty.
    /// @param other Builder to take.
    /// @return This builder.
    StringBuilder& operator=(StringBuilder&& other)
    {
        // Keep the current parts when other is this builder.
        if (this == &other)
        {
            return *this;
        }

        // Release current parts before taking ownership from other.
        this->release();
        this->parts = other.parts;
        this->partCount = other.partCount;
        this->capacity = other.capacity;
        this->characterCount = other.characterCount;
        other.leaveEmpty();
        return *this;
    }

    /// Append a String part without concatenating yet.
    /// @param value Text to append.
    /// @return This builder.
    StringBuilder& append(const String& value)
    {
        // Skip empty strings so they do not occupy part slots.
        if (value.isEmpty())
        {
            return *this;
        }

        // Reject a character count that would wrap.
        if (value.count() > SIZE_MAX - this->characterCount)
        {
            throw Exception("count");
        }

        // Grow the internal array when full, then store the part.
        if (this->partCount == this->capacity)
        {
            this->grow();
        }

        this->parts[this->partCount] = value;
        this->partCount++;
        this->characterCount += value.count();
        return *this;
    }

    /// Append a Character.
    /// @param value Character to append.
    /// @return This builder.
    StringBuilder& append(const Character& value)
    {
        return this->append(String::of(value));
    }

    /// Append a null-terminated UTF-8 C string.
    /// @param value C string to append.
    /// @return This builder.
    StringBuilder& append(const char* value)
    {
        return this->append(String(value));
    }

    /// Append a boolean as "true" or "false".
    /// @param value Boolean to append.
    /// @return This builder.
    StringBuilder& append(bool value)
    {
        return this->append(String::of(value));
    }

    /// Append a single character byte.
    /// @param value Character to append.
    /// @return This builder.
    StringBuilder& append(char value)
    {
        return this->append(String::of(value));
    }

    /// Append a signed integer.
    /// @param value Integer to append.
    /// @return This builder.
    StringBuilder& append(int value)
    {
        return this->append(String::of(value));
    }

    /// Append a signed long integer.
    /// @param value Integer to append.
    /// @return This builder.
    StringBuilder& append(long value)
    {
        return this->append(String::of(value));
    }

    /// Append a signed long long integer.
    /// @param value Integer to append.
    /// @return This builder.
    StringBuilder& append(long long value)
    {
        return this->append(String::of(value));
    }

    /// Append an unsigned integer.
    /// @param value Integer to append.
    /// @return This builder.
    StringBuilder& append(unsigned int value)
    {
        return this->append(String::of(value));
    }

    /// Append an unsigned long integer.
    /// @param value Integer to append.
    /// @return This builder.
    StringBuilder& append(unsigned long value)
    {
        return this->append(String::of(value));
    }

    /// Append an unsigned long long integer.
    /// @param value Integer to append.
    /// @return This builder.
    StringBuilder& append(unsigned long long value)
    {
        return this->append(String::of(value));
    }

    /// Append a float.
    /// @param value Number to append.
    /// @return This builder.
    StringBuilder& append(float value)
    {
        return this->append(String::of(value));
    }

    /// Append a double.
    /// @param value Number to append.
    /// @return This builder.
    StringBuilder& append(double value)
    {
        return this->append(String::of(value));
    }

    /// Append an Exception's message.
    /// @param value Exception to append.
    /// @return This builder.
    StringBuilder& append(const Exception& value)
    {
        return this->append(value.toString());
    }

    /// Append a Pair as "(key, value)".
    /// @tparam K Key type.
    /// @tparam V Value type.
    /// @param value Pair to append.
    /// @return This builder.
    template <typename K, typename V>
    StringBuilder& append(const Pair<K, V>& value)
    {
        return this->append(String::of(value));
    }

    /// Append any Object via its toString method.
    /// @tparam O Concrete Object type.
    /// @param value Object to append.
    /// @return This builder.
    template <typename O>
    StringBuilder& append(const Object<O>& value)
    {
        return this->append(value.toString());
    }

    /// Remove all accumulated parts while keeping the allocated part array.
    void clear()
    {
        // Release each stored string's buffers while retaining array capacity.
        for (size_t index = 0; index < this->partCount; index++)
        {
            this->parts[index] = String();
        }

        this->partCount = 0;
        this->characterCount = 0;
    }

    /// Return the total character count across all appended parts.
    /// @return The character count.
    size_t count() const
    {
        return this->characterCount;
    }

    /// Report whether no characters have been appended.
    /// @return True when empty.
    bool isEmpty() const
    {
        return this->characterCount == 0;
    }

    /// Concatenate all parts into one String with a single buffer allocation.
    /// @return The concatenated String.
    String toString() const
    {
        // Fast paths for empty and single-part builders.
        if (this->partCount == 0)
        {
            return String();
        }

        if (this->partCount == 1)
        {
            return this->parts[0];
        }

        // Measure total byte length across all parts and reject wraparound.
        size_t totalBytes = 0;

        for (size_t index = 0; index < this->partCount; index++)
        {
            size_t partBytes = strlen(this->parts[index].encode());

            if (partBytes > SIZE_MAX - totalBytes - 1)
            {
                throw Exception("count");
            }

            totalBytes += partBytes;
        }

        // Allocate one buffer, copy each part once, then build the String.
        auto buffer = new char[totalBytes + 1]();

        try
        {
            size_t offset = 0;

            for (size_t index = 0; index < this->partCount; index++)
            {
                const char* bytes = this->parts[index].encode();
                size_t partBytes = strlen(bytes);
                memcpy(buffer + offset, bytes, partBytes);
                offset += partBytes;
            }

            buffer[totalBytes] = '\0';
            auto result = String(buffer);
            delete[] buffer;
            return result;
        }
        catch (...)
        {
            delete[] buffer;
            throw;
        }
    }

    /// Report whether two builders produce equal text.
    /// @param other Builder to compare.
    /// @return True when both build equal strings.
    bool equals(const StringBuilder& other) const
    {
        return this->toString() == other.toString();
    }

    /// Hash the concatenated text of this builder.
    /// @return The hash of the resulting string.
    size_t hash() const
    {
        return this->toString().hash();
    }
};

}
