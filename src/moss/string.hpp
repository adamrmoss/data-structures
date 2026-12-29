#pragma once

#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <moss/character.hpp>
#include <moss/comparable.hpp>
#include <moss/exception.hpp>
#include <moss/pair.hpp>

namespace moss
{

/// Owned UTF-8 text.
/// The constructor copies a C string and stores one Character per code point. `encode` returns those bytes.
class String : public Comparable<String>
{
private:
    char* bytes;
    Character* characters;
    size_t byteCount;
    size_t characterCount;

    void leaveEmpty()
    {
        // Own a new empty C string. The caller has already taken the previous buffers.
        auto emptied = new char[1]();
        emptied[0] = '\0';
        this->bytes = emptied;
        this->characters = nullptr;
        this->byteCount = 0;
        this->characterCount = 0;
    }

    static size_t added(size_t total, size_t extra)
    {
        // Reject a sum that would wrap.
        if (total > SIZE_MAX - extra)
        {
            throw Exception("count");
        }

        return total + extra;
    }

    static size_t repeated(size_t total, size_t times)
    {
        // Reject a product that would wrap. Zero and one cannot wrap.
        if (times > 1 && total > SIZE_MAX / times)
        {
            throw Exception("count");
        }

        return total * times;
    }

    static Character storedCharacter(const Character& character)
    {
        // Store U+FFFD for a surrogate. It has no UTF-8 form.
        char32_t codePoint = character.codePoint();

        if (codePoint >= 0xD800 && codePoint <= 0xDFFF)
        {
            codePoint = 0xFFFD;
        }

        return Character(codePoint);
    }

    static char* copyBytes(const char* source, size_t count)
    {
        // Own a C string of count bytes plus a terminator.
        auto copied = new char[count + 1]();

        if (count > 0)
        {
            memcpy(copied, source, count);
        }

        copied[count] = '\0';
        return copied;
    }

    static Character* allocateCharacters(char* ownedBytes, size_t count)
    {
        // Return no array when the text is empty.
        if (count == 0)
        {
            return nullptr;
        }

        // Release the bytes when the character array cannot be allocated.
        try
        {
            return new Character[count]();
        }
        catch (...)
        {
            delete[] ownedBytes;
            throw;
        }
    }

    static Character* copyCharacters(char* ownedBytes, const Character* source, size_t count)
    {
        // Copy each stored character into a new array.
        Character* copied = String::allocateCharacters(ownedBytes, count);

        for (size_t index = 0; index < count; index++)
        {
            copied[index] = source[index];
        }

        return copied;
    }

    static Character* copyEncodedCharacters(char* ownedBytes, const Character* source, size_t count)
    {
        // Store the character each encoded byte sequence will represent.
        Character* copied = String::allocateCharacters(ownedBytes, count);

        for (size_t index = 0; index < count; index++)
        {
            copied[index] = String::storedCharacter(source[index]);
        }

        return copied;
    }

    static size_t encodedSize(const Character* source, size_t count)
    {
        // Sum the UTF-8 length of each stored character.
        size_t total = 0;

        for (size_t index = 0; index < count; index++)
        {
            total = String::added(total, String::storedCharacter(source[index]).encode().length);
        }

        return total;
    }

    static void writeEncoded(char* destination, const Character* source, size_t count)
    {
        // Write each character's UTF-8 bytes in order.
        size_t offset = 0;

        for (size_t index = 0; index < count; index++)
        {
            auto encoded = source[index].encode();
            memcpy(destination + offset, encoded.bytes, encoded.length);
            offset += encoded.length;
        }
    }

    static void place(char* destinationBytes, Character* destinationCharacters, size_t byteOffset, size_t characterOffset, const String& part)
    {
        // Copy one text into a combined buffer at the given offsets.
        memcpy(destinationBytes + byteOffset, part.bytes, part.byteCount);

        for (size_t index = 0; index < part.characterCount; index++)
        {
            destinationCharacters[characterOffset + index] = part.characters[index];
        }
    }

    static int indexAsInt(size_t index)
    {
        // Reject an index that does not fit in the return type.
        if (index > static_cast<size_t>(INT_MAX))
        {
            throw Exception("index");
        }

        return static_cast<int>(index);
    }

    bool matchesAt(size_t start, const String& value) const
    {
        // Compare the stored characters of value with this text at start.
        for (size_t index = 0; index < value.characterCount; index++)
        {
            if (this->characters[start + index] != value.characters[index])
            {
                return false;
            }
        }

        return true;
    }

    String slice(size_t characterStart, size_t characterEnd, size_t byteStart, size_t byteEnd) const
    {
        // Copy the byte slice and the character slice that describe one piece.
        size_t sliceCharacterCount = characterEnd - characterStart;
        size_t sliceByteCount = byteEnd - byteStart;
        const Character* source = nullptr;

        if (sliceCharacterCount > 0)
        {
            source = this->characters + characterStart;
        }

        return String(this->bytes + byteStart, sliceByteCount, source, sliceCharacterCount);
    }

    // Take ownership of buffers the caller allocated.
    String(char* ownedBytes, Character* ownedCharacters, size_t ownedByteCount, size_t ownedCharacterCount)
        : bytes(ownedBytes),
          characters(ownedCharacters),
          byteCount(ownedByteCount),
          characterCount(ownedCharacterCount)
    {
    }

    // Copy a byte slice and the characters that match it.
    String(const char* byteSource, size_t sourceByteCount, const Character* characterSource, size_t sourceCharacterCount)
        : bytes(nullptr),
          characters(nullptr),
          byteCount(0),
          characterCount(0)
    {
        char* copiedBytes = String::copyBytes(byteSource, sourceByteCount);
        Character* copiedCharacters = String::copyCharacters(copiedBytes, characterSource, sourceCharacterCount);
        this->bytes = copiedBytes;
        this->characters = copiedCharacters;
        this->byteCount = sourceByteCount;
        this->characterCount = sourceCharacterCount;
    }

    // Copy a character span and encode it into a new C string.
    String(const Character* characterSource, size_t sourceCharacterCount)
        : bytes(nullptr),
          characters(nullptr),
          byteCount(0),
          characterCount(0)
    {
        // Measure the UTF-8 form before allocating either buffer.
        size_t bytesSeen = String::encodedSize(characterSource, sourceCharacterCount);
        char* copiedBytes = new char[bytesSeen + 1]();
        Character* copiedCharacters = String::copyEncodedCharacters(copiedBytes, characterSource, sourceCharacterCount);
        String::writeEncoded(copiedBytes, copiedCharacters, sourceCharacterCount);
        copiedBytes[bytesSeen] = '\0';
        this->bytes = copiedBytes;
        this->characters = copiedCharacters;
        this->byteCount = bytesSeen;
        this->characterCount = sourceCharacterCount;
    }

    static String empty()
    {
        return String(static_cast<const Character*>(nullptr), static_cast<size_t>(0));
    }

public:
    /// Construct empty text.
    String()
        : String(static_cast<const Character*>(nullptr), static_cast<size_t>(0))
    {
    }

    /// Copy a C string of well-formed UTF-8 and store one Character per code point.
    /// @param text Null-terminated UTF-8 bytes to copy.
    String(const char* text)
        : bytes(nullptr),
          characters(nullptr),
          byteCount(0),
          characterCount(0)
    {
        // Reject a missing C string.
        if (text == nullptr)
        {
            throw Exception("text");
        }

        // Measure the C string, then validate and count its UTF-8 code points.
        size_t bytesSeen = strlen(text);
        size_t charactersSeen = 0;
        const char* cursor = text;

        while (*cursor != '\0')
        {
            char32_t codePoint = 0;
            size_t length = Character::decode(cursor, &codePoint);

            if (length == 0)
            {
                throw Exception("text");
            }

            charactersSeen++;
            cursor += length;
        }

        // Own a copy of the validated C string, then decode each code point into the character array.
        auto copiedBytes = new char[bytesSeen + 1]();
        strcpy(copiedBytes, text);
        Character* copiedCharacters = String::allocateCharacters(copiedBytes, charactersSeen);

        cursor = text;

        for (size_t index = 0; index < charactersSeen; index++)
        {
            char32_t codePoint = 0;
            size_t length = Character::decode(cursor, &codePoint);
            copiedCharacters[index] = Character(codePoint);
            cursor += length;
        }

        this->bytes = copiedBytes;
        this->characters = copiedCharacters;
        this->byteCount = bytesSeen;
        this->characterCount = charactersSeen;
    }

    /// Release the owned bytes and characters.
    ~String()
    {
        delete[] this->bytes;
        delete[] this->characters;
    }

    /// Copy the owned bytes and characters.
    /// @param other String to copy.
    String(const String& other)
        : String(other.bytes, other.byteCount, other.characters, other.characterCount)
    {
    }

    /// Replace this text with a copy of other.
    /// @param other String to copy.
    /// @return This string.
    String& operator=(const String& other)
    {
        // Keep the current buffers when other is this string.
        if (this == &other)
        {
            return *this;
        }

        // Copy before releasing the current buffers.
        auto copy = String(other);
        *this = static_cast<String&&>(copy);
        return *this;
    }

    /// Take the bytes and characters from other and leave other empty.
    /// @param other String to take.
    String(String&& other)
        : bytes(nullptr),
          characters(nullptr),
          byteCount(0),
          characterCount(0)
    {
        // Take the source buffers only after its empty C string exists.
        char* takenBytes = other.bytes;
        Character* takenCharacters = other.characters;
        size_t takenByteCount = other.byteCount;
        size_t takenCharacterCount = other.characterCount;
        other.leaveEmpty();

        this->bytes = takenBytes;
        this->characters = takenCharacters;
        this->byteCount = takenByteCount;
        this->characterCount = takenCharacterCount;
    }

    /// Take the bytes and characters from other and leave other empty.
    /// @param other String to take.
    /// @return This string.
    String& operator=(String&& other)
    {
        // Keep the current buffers when other is this string.
        if (this == &other)
        {
            return *this;
        }

        // Take the source buffers, then leave the source empty, before releasing ours.
        char* takenBytes = other.bytes;
        Character* takenCharacters = other.characters;
        size_t takenByteCount = other.byteCount;
        size_t takenCharacterCount = other.characterCount;
        other.leaveEmpty();

        delete[] this->bytes;
        delete[] this->characters;
        this->bytes = takenBytes;
        this->characters = takenCharacters;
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

    /// Report whether the text holds no characters.
    /// @return True when the text is empty.
    bool isEmpty() const
    {
        return this->characterCount == 0;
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

        return this->characters[index];
    }

    /// Order this text against other by the C string bytes.
    /// @param other Text to compare.
    /// @return Negative when this value is lower, zero when equal, positive when higher.
    int compareTo(const String& other) const
    {
        return strcmp(this->bytes, other.bytes);
    }

    /// Hash this text from its characters.
    /// @return The hash of the stored code points.
    size_t hash() const
    {
        size_t hashed = 0;

        // Mix each code point into the running hash.
        for (auto character : *this)
        {
            hashed = hashed * 31 + static_cast<size_t>(character.codePoint());
        }

        return hashed;
    }

    /// Return this text.
    /// @return A copy of this string.
    String toString() const
    {
        return *this;
    }

    /// Convert a string to text.
    /// @param value String to return.
    /// @return A copy of value.
    static String of(const String& value)
    {
        return value;
    }

    /// Convert a character to a one-character string.
    /// @param value Character to convert.
    /// @return A string holding value.
    static String of(const Character& value)
    {
        return String(&value, static_cast<size_t>(1));
    }

    /// Convert a C string to a String.
    /// @param value Null-terminated UTF-8 bytes.
    /// @return The constructed string.
    static String of(const char* value)
    {
        return String(value);
    }

    /// Convert a boolean to text.
    /// @param value Boolean to convert.
    /// @return "true" or "false".
    static String of(bool value)
    {
        return String(value ? "true" : "false");
    }

    /// Convert an ASCII character to text.
    /// @param value Character byte to convert.
    /// @return A one-character string.
    static String of(char value)
    {
        auto character = Character(static_cast<unsigned char>(value));
        return String(&character, static_cast<size_t>(1));
    }

    /// Convert a signed integer to decimal text.
    /// @param value Integer to format.
    /// @return The formatted text.
    static String of(int value)
    {
        // Format the integer into a stack buffer.
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "%d", value);
        return String(buffer);
    }

    /// Convert a signed long integer to decimal text.
    /// @param value Integer to format.
    /// @return The formatted text.
    static String of(long value)
    {
        // Format the integer into a stack buffer.
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "%ld", value);
        return String(buffer);
    }

    /// Convert a signed long long integer to decimal text.
    /// @param value Integer to format.
    /// @return The formatted text.
    static String of(long long value)
    {
        // Format the integer into a stack buffer.
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "%lld", value);
        return String(buffer);
    }

    /// Convert an unsigned integer to decimal text.
    /// @param value Integer to format.
    /// @return The formatted text.
    static String of(unsigned int value)
    {
        // Format the integer into a stack buffer.
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "%u", value);
        return String(buffer);
    }

    /// Convert an unsigned long integer to decimal text.
    /// @param value Integer to format.
    /// @return The formatted text.
    static String of(unsigned long value)
    {
        // Format the integer into a stack buffer.
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "%lu", value);
        return String(buffer);
    }

    /// Convert an unsigned long long integer to decimal text.
    /// @param value Integer to format.
    /// @return The formatted text.
    static String of(unsigned long long value)
    {
        // Format the integer into a stack buffer.
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "%llu", value);
        return String(buffer);
    }

    /// Convert a float to decimal text.
    /// @param value Number to format.
    /// @return The formatted text.
    static String of(float value)
    {
        // Format the number into a stack buffer.
        char buffer[64];
        snprintf(buffer, sizeof(buffer), "%g", static_cast<double>(value));
        return String(buffer);
    }

    /// Convert a double to decimal text.
    /// @param value Number to format.
    /// @return The formatted text.
    static String of(double value)
    {
        // Format the number into a stack buffer.
        char buffer[64];
        snprintf(buffer, sizeof(buffer), "%g", value);
        return String(buffer);
    }

    /// Convert an Exception to text.
    /// @param value Exception to format.
    /// @return The exception message.
    static String of(const Exception& value)
    {
        return String(value.message());
    }

    /// Convert any Object to text via its toString method.
    /// @tparam O Concrete Object type.
    /// @param value Object to format.
    /// @return The text returned by value.toString().
    template <typename O>
    static String of(const Object<O>& value)
    {
        return value.toString();
    }

    /// Convert a Pair to text as "(key, value)".
    /// @tparam K Key type.
    /// @tparam V Value type.
    /// @param value Pair to format.
    /// @return The formatted pair.
    template <typename K, typename V>
    static String of(const Pair<K, V>& value)
    {
        return String("(") + String::of(value.key) + String(", ") + String::of(value.value) + String(")");
    }

    /// Report whether this text begins with prefix.
    /// @param prefix Text to match at the start.
    /// @return True when prefix matches, including when prefix is empty.
    bool startsWith(const String& prefix) const
    {
        // Reject a prefix longer than this text. An empty prefix matches.
        if (prefix.characterCount > this->characterCount)
        {
            return false;
        }

        return this->matchesAt(0, prefix);
    }

    /// Report whether this text begins with character.
    /// @param character Character to match at the start.
    /// @return True when the first character equals character.
    bool startsWith(const Character& character) const
    {
        // Reject an empty text.
        if (this->characterCount == 0)
        {
            return false;
        }

        return this->characters[0] == character;
    }

    /// Report whether this text ends with suffix.
    /// @param suffix Text to match at the end.
    /// @return True when suffix matches, including when suffix is empty.
    bool endsWith(const String& suffix) const
    {
        // Reject a suffix longer than this text. An empty suffix matches.
        if (suffix.characterCount > this->characterCount)
        {
            return false;
        }

        return this->matchesAt(this->characterCount - suffix.characterCount, suffix);
    }

    /// Report whether this text ends with character.
    /// @param character Character to match at the end.
    /// @return True when the last character equals character.
    bool endsWith(const Character& character) const
    {
        // Reject an empty text.
        if (this->characterCount == 0)
        {
            return false;
        }

        return this->characters[this->characterCount - 1] == character;
    }

    /// Return the character index of the first match.
    /// @param value Text to find.
    /// @return The index, or -1 when value is absent. An empty value is found at 0.
    int indexOf(const String& value) const
    {
        // Match an empty value at the start.
        if (value.characterCount == 0)
        {
            return 0;
        }

        // Reject a value longer than this text.
        if (value.characterCount > this->characterCount)
        {
            return -1;
        }

        // Walk each start where value can still fit.
        size_t last = this->characterCount - value.characterCount;

        for (size_t start = 0; start <= last; start++)
        {
            if (this->matchesAt(start, value))
            {
                return String::indexAsInt(start);
            }
        }

        return -1;
    }

    /// Return the character index of the first match.
    /// @param character Character to find.
    /// @return The index, or -1 when character is absent.
    int indexOf(const Character& character) const
    {
        // Walk until the character appears.
        for (size_t index = 0; index < this->characterCount; index++)
        {
            if (this->characters[index] == character)
            {
                return String::indexAsInt(index);
            }
        }

        return -1;
    }

    /// Return the character index of the last match.
    /// @param value Text to find.
    /// @return The index, or -1 when value is absent. An empty value is found at count().
    int lastIndexOf(const String& value) const
    {
        // Match an empty value at the end.
        if (value.characterCount == 0)
        {
            return String::indexAsInt(this->characterCount);
        }

        // Reject a value longer than this text.
        if (value.characterCount > this->characterCount)
        {
            return -1;
        }

        // Walk backward from the last start where value can still fit.
        size_t start = this->characterCount - value.characterCount;

        while (true)
        {
            if (this->matchesAt(start, value))
            {
                return String::indexAsInt(start);
            }

            if (start == 0)
            {
                return -1;
            }

            start--;
        }
    }

    /// Return the character index of the last match.
    /// @param character Character to find.
    /// @return The index, or -1 when character is absent.
    int lastIndexOf(const Character& character) const
    {
        // Walk backward until the character appears.
        size_t index = this->characterCount;

        while (index > 0)
        {
            index--;

            if (this->characters[index] == character)
            {
                return String::indexAsInt(index);
            }
        }

        return -1;
    }

    /// Report whether value occurs in this text.
    /// @param value Text to find.
    /// @return True when value occurs, including when value is empty.
    bool contains(const String& value) const
    {
        return this->indexOf(value) != -1;
    }

    /// Report whether character occurs in this text.
    /// @param character Character to find.
    /// @return True when character occurs.
    bool contains(const Character& character) const
    {
        return this->indexOf(character) != -1;
    }

    /// Return the text from start through the end.
    /// @param start Zero-based character index.
    /// @return The text from start through the end.
    String substring(size_t start) const
    {
        return this->substring(start, this->characterCount);
    }

    /// Return the text in the half-open range from start to end.
    /// @param start Zero-based character index of the first character.
    /// @param end Zero-based character index one past the last character.
    /// @return The text in that range.
    String substring(size_t start, size_t end) const
    {
        // Reject a range outside this text.
        if (start > end || end > this->characterCount)
        {
            throw Exception("index");
        }

        // Return an empty text when the range is empty.
        if (start == end)
        {
            return String::empty();
        }

        return String(this->characters + start, end - start);
    }

    /// Return this text without leading or trailing ASCII whitespace.
    /// @return The trimmed text. Empty when every character is ASCII whitespace.
    String trim() const
    {
        // Skip ASCII whitespace at the front.
        size_t start = 0;

        while (start < this->characterCount && this->characters[start].isAsciiWhitespace())
        {
            start++;
        }

        // Skip ASCII whitespace at the back.
        size_t end = this->characterCount;

        while (end > start && this->characters[end - 1].isAsciiWhitespace())
        {
            end--;
        }

        return this->substring(start, end);
    }

    /// Append other to this text.
    /// @param other Text to append.
    /// @return This string.
    String& operator+=(const String& other)
    {
        // Replace this text with the combined text.
        *this = *this + other;
        return *this;
    }

    /// Append character to this text.
    /// @param character Character to append.
    /// @return This string.
    String& operator+=(const Character& character)
    {
        // Replace this text with the combined text.
        *this = *this + character;
        return *this;
    }

    /// Return a string that is left followed by right.
    /// @param left Text that comes first.
    /// @param right Text that comes second.
    /// @return The combined text.
    friend String operator+(const String& left, const String& right)
    {
        // Reject a size that would wrap, then own one combined buffer.
        size_t joinedByteCount = String::added(left.byteCount, right.byteCount);
        size_t joinedCharacterCount = String::added(left.characterCount, right.characterCount);
        char* ownedBytes = new char[joinedByteCount + 1]();
        Character* ownedCharacters = String::allocateCharacters(ownedBytes, joinedCharacterCount);
        String::place(ownedBytes, ownedCharacters, 0, 0, left);
        String::place(ownedBytes, ownedCharacters, left.byteCount, left.characterCount, right);
        ownedBytes[joinedByteCount] = '\0';
        return String(ownedBytes, ownedCharacters, joinedByteCount, joinedCharacterCount);
    }

    /// Return a string that is left followed by character.
    /// @param left Text that comes first.
    /// @param character Character that comes second.
    /// @return The combined text.
    friend String operator+(const String& left, const Character& character)
    {
        return left + String(&character, static_cast<size_t>(1));
    }

    /// Return a string that is character followed by right.
    /// @param character Character that comes first.
    /// @param right Text that comes second.
    /// @return The combined text.
    friend String operator+(const Character& character, const String& right)
    {
        return String(&character, static_cast<size_t>(1)) + right;
    }

    /// Repeat text count times.
    /// @param text Text to repeat.
    /// @param count How many copies to join.
    /// @return The repeated text. Empty when count is zero or text is empty.
    friend String operator*(const String& text, size_t count)
    {
        // Return an empty text when count is zero or the text is empty.
        if (count == 0 || text.characterCount == 0)
        {
            return String::empty();
        }

        // Reject a size that would wrap, then own one repeated buffer.
        size_t joinedByteCount = String::repeated(text.byteCount, count);
        size_t joinedCharacterCount = String::repeated(text.characterCount, count);
        char* ownedBytes = new char[joinedByteCount + 1]();
        Character* ownedCharacters = String::allocateCharacters(ownedBytes, joinedCharacterCount);

        for (size_t repeat = 0; repeat < count; repeat++)
        {
            String::place(
                ownedBytes,
                ownedCharacters,
                repeat * text.byteCount,
                repeat * text.characterCount,
                text
            );
        }

        ownedBytes[joinedByteCount] = '\0';
        return String(ownedBytes, ownedCharacters, joinedByteCount, joinedCharacterCount);
    }

    /// Repeat count copies of text.
    /// @param count How many copies to join.
    /// @param text Text to repeat.
    /// @return The repeated text. Empty when count is zero or text is empty.
    friend String operator*(size_t count, const String& text)
    {
        return text * count;
    }

    /// A position in a String, used to walk Character values.
    class Iterator
    {
    private:
        friend class String;

        const Character* position;

        Iterator(const Character* position)
            : position(position)
        {
        }

    public:
        /// Read the character at this position.
        /// @return The character.
        Character operator*() const
        {
            return *this->position;
        }

        /// Advance to the next character.
        /// @return This iterator.
        Iterator& operator++()
        {
            // Advance to the next stored character.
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

    /// Return the position of the first character.
    /// @return The start of the walk. Equal to end when the string is empty.
    Iterator begin() const
    {
        return Iterator(this->characters);
    }

    /// Return the position past the last character.
    /// @return The end of the walk.
    Iterator end() const
    {
        // Return a null position when the text is empty.
        if (this->characterCount == 0)
        {
            return Iterator(nullptr);
        }

        return Iterator(this->characters + this->characterCount);
    }
};

template <typename O>
inline String Object<O>::toString() const
{
    return this->self()->toString();
}

inline String Character::toString() const
{
    return String::of(*this);
}

inline String Exception::toString() const
{
    return String(this->messageText);
}

}
