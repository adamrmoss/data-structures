#pragma once

#include <stddef.h>
#include <string.h>

#include <moss/character.hpp>
#include <moss/comparable.hpp>
#include <moss/exception.hpp>

namespace moss
{

/// Owned UTF-8 text.
/// The constructor copies a C string. `encode` returns those bytes, and a walk yields one Character per code point.
class String : public Comparable<String>
{
private:
    char* bytes;
    size_t byteCount;
    size_t characterCount;

    void leaveEmpty()
    {
        // Own a new empty C string. The caller has already taken the previous buffer.
        auto emptied = new char[1];
        emptied[0] = '\0';
        this->bytes = emptied;
        this->byteCount = 0;
        this->characterCount = 0;
    }

public:
    /// A position in a String, used to walk Character values.
    class Iterator
    {
    private:
        friend class String;

        const char* position;

        Iterator(const char* position)
            : position(position)
        {
        }

    public:
        /// Read the character at this position.
        /// @return The character.
        Character operator*() const
        {
            // Decode the code point at this position.
            char32_t codePoint = 0;
            Character::decode(this->position, &codePoint);
            return Character(codePoint);
        }

        /// Advance to the next character.
        /// @return This iterator.
        Iterator& operator++()
        {
            // Step over the UTF-8 sequence at this position.
            char32_t codePoint = 0;
            size_t length = Character::decode(this->position, &codePoint);
            this->position += length;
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

    /// Copy a C string of well-formed UTF-8.
    /// @param text Null-terminated UTF-8 bytes to copy.
    String(const char* text)
        : bytes(nullptr),
          byteCount(0),
          characterCount(0)
    {
        // Reject a missing C string.
        if (text == nullptr)
        {
            throw Exception("text");
        }

        // Count bytes and characters, and reject ill-formed UTF-8.
        const char* cursor = text;
        size_t bytesSeen = 0;
        size_t charactersSeen = 0;

        while (*cursor != '\0')
        {
            char32_t codePoint = 0;
            size_t length = Character::decode(cursor, &codePoint);

            if (length == 0)
            {
                throw Exception("text");
            }

            cursor += length;
            bytesSeen += length;
            charactersSeen++;
        }

        // Own a copy of the validated C string.
        this->bytes = new char[bytesSeen + 1];
        memcpy(this->bytes, text, bytesSeen + 1);
        this->byteCount = bytesSeen;
        this->characterCount = charactersSeen;
    }

    /// Release the owned C string.
    ~String()
    {
        delete[] this->bytes;
    }

    /// Copy the owned C string.
    /// @param other String to copy.
    String(const String& other)
        : bytes(nullptr),
          byteCount(other.byteCount),
          characterCount(other.characterCount)
    {
        // Own a separate copy of the C string.
        this->bytes = new char[other.byteCount + 1];
        memcpy(this->bytes, other.bytes, other.byteCount + 1);
    }

    /// Replace this C string with a copy of other.
    /// @param other String to copy.
    /// @return This string.
    String& operator=(const String& other)
    {
        // Keep the current buffer when other is this string.
        if (this == &other)
        {
            return *this;
        }

        // Copy before releasing the current buffer.
        auto copy = new char[other.byteCount + 1];
        memcpy(copy, other.bytes, other.byteCount + 1);

        delete[] this->bytes;
        this->bytes = copy;
        this->byteCount = other.byteCount;
        this->characterCount = other.characterCount;
        return *this;
    }

    /// Take the C string from other and leave other empty.
    /// @param other String to take.
    String(String&& other)
        : bytes(other.bytes),
          byteCount(other.byteCount),
          characterCount(other.characterCount)
    {
        // Leave the source holding an empty C string.
        other.leaveEmpty();
    }

    /// Take the C string from other and leave other empty.
    /// @param other String to take.
    /// @return This string.
    String& operator=(String&& other)
    {
        // Keep the current buffer when other is this string.
        if (this == &other)
        {
            return *this;
        }

        // Take the source buffer, then leave the source empty, before releasing ours.
        char* taken = other.bytes;
        size_t takenByteCount = other.byteCount;
        size_t takenCharacterCount = other.characterCount;
        other.leaveEmpty();

        delete[] this->bytes;
        this->bytes = taken;
        this->byteCount = takenByteCount;
        this->characterCount = takenCharacterCount;
        return *this;
    }

    /// Return the C string this String owns.
    /// @return The bytes copied by the constructor. The terminator is included.
    const char* encode() const
    {
        return this->bytes;
    }

    /// Return how many characters the constructor accepted.
    /// @return The character count.
    size_t count() const
    {
        return this->characterCount;
    }

    /// Return the position of the first character.
    /// @return The start of the walk. Equal to end when the string is empty.
    Iterator begin() const
    {
        return Iterator(this->bytes);
    }

    /// Return the position past the last character.
    /// @return The end of the walk.
    Iterator end() const
    {
        return Iterator(this->bytes + this->byteCount);
    }

    /// Return the character at index.
    /// @param index Zero-based character index.
    /// @return The character at that index.
    Character characterAt(size_t index) const
    {
        // Reject an index past the last character.
        if (index >= this->characterCount)
        {
            throw Exception("index");
        }

        // Walk the iterator index steps, then read the character there.
        Iterator cursor = this->begin();

        for (size_t step = 0; step < index; step++)
        {
            ++cursor;
        }

        return *cursor;
    }

    /// Order this text against other by the C string bytes.
    /// @param other Text to compare.
    /// @return Negative when this value is lower, zero when equal, positive when higher.
    int compareTo(const String& other) const
    {
        return strcmp(this->bytes, other.bytes);
    }
};

}
