#pragma once

#include <stddef.h>

#include <moss/comparable.hpp>
#include <moss/exception.hpp>

namespace moss
{

/// UTF-8 bytes for one Character, followed by a zero byte.
/// `length` counts the UTF-8 bytes and does not include that terminator.
struct EncodedCharacter
{
    /// UTF-8 bytes and a trailing zero, as a C string.
    char bytes[5];

    /// Count of UTF-8 bytes in `bytes`, from 1 through 4. The trailing zero is not included.
    size_t length;
};

class String;

/// One Unicode code point, from U+0000 through U+10FFFF, including surrogates.
/// `decode` reads one code point from UTF-8 bytes, and `encode` writes that code point as UTF-8 bytes.
class Character : public Comparable<Character>
{
private:
    friend class String;

    char32_t codePointValue;

    static bool readContinuation(const char* text, size_t offset, unsigned char* byte)
    {
        // A continuation is 10xxxxxx. The terminator and any other lead fail the sequence.
        unsigned char value = static_cast<unsigned char>(text[offset]);

        if ((value & 0xC0) != 0x80)
        {
            return false;
        }

        *byte = value;
        return true;
    }

public:
    /// Lowest Unicode code point, U+0000.
    static constexpr char32_t MIN_CODE_POINT = 0;

    /// Highest Unicode code point, U+10FFFF.
    static constexpr char32_t MAX_CODE_POINT = 0x10FFFF;

    /// Store U+0000. Also the slot constructor for `new Character[count]`.
    Character()
        : codePointValue(0)
    {
    }

    /// Store a code point from the Unicode codespace.
    /// @param codePoint Integer in MIN_CODE_POINT through MAX_CODE_POINT.
    Character(char32_t codePoint)
        : codePointValue(codePoint)
    {
        // Reject integers outside the Unicode codespace.
        if (!Character::isCodePoint(codePoint))
        {
            throw Exception("codePoint");
        }
    }

    /// Report whether value is a Unicode code point.
    /// @param value Integer to test.
    /// @return True when value is inside the Unicode codespace.
    static bool isCodePoint(char32_t value)
    {
        // The codespace is every integer from zero through the maximum.
        return value <= Character::MAX_CODE_POINT;
    }

    /// Return the stored code point.
    /// @return The code point.
    char32_t codePoint() const
    {
        return this->codePointValue;
    }

    /// Report whether this code point is ASCII whitespace.
    /// @return True for space, tab, line feed, vertical tab, form feed, and carriage return.
    bool isAsciiWhitespace() const
    {
        // ASCII whitespace is space, tab, and the four vertical controls.
        char32_t codePoint = this->codePointValue;

        return codePoint == ' '
            || codePoint == '\t'
            || codePoint == '\n'
            || codePoint == '\v'
            || codePoint == '\f'
            || codePoint == '\r';
    }

    /// Read one code point from UTF-8 text.
    /// @param text Bytes to read. The sequence starts at the first byte.
    /// @param codePoint Receives the code point when the sequence is well-formed.
    /// @return The number of bytes consumed, or 0 when the sequence is ill-formed.
    static size_t decode(const char* text, char32_t* codePoint)
    {
        unsigned char lead = static_cast<unsigned char>(text[0]);

        // One ASCII byte is one code point.
        if (lead <= 0x7F)
        {
            *codePoint = lead;
            return 1;
        }

        // Two-byte sequences start at C2. C0 and C1 are overlong ASCII.
        if (lead >= 0xC2 && lead <= 0xDF)
        {
            unsigned char second = 0;

            if (!Character::readContinuation(text, 1, &second))
            {
                return 0;
            }

            *codePoint = (static_cast<char32_t>(lead & 0x1F) << 6) | static_cast<char32_t>(second & 0x3F);
            return 2;
        }

        // Three-byte sequences. E0 rejects an overlong form, and ED rejects a surrogate.
        if (lead >= 0xE0 && lead <= 0xEF)
        {
            unsigned char second = 0;
            unsigned char third = 0;

            if (!Character::readContinuation(text, 1, &second) || !Character::readContinuation(text, 2, &third))
            {
                return 0;
            }

            if (lead == 0xE0 && second < 0xA0)
            {
                return 0;
            }

            if (lead == 0xED && second >= 0xA0)
            {
                return 0;
            }

            *codePoint = (static_cast<char32_t>(lead & 0x0F) << 12) | (static_cast<char32_t>(second & 0x3F) << 6) | static_cast<char32_t>(third & 0x3F);
            return 3;
        }

        // Four-byte sequences. F0 rejects an overlong form, and F4 stops at U+10FFFF.
        if (lead >= 0xF0 && lead <= 0xF4)
        {
            unsigned char second = 0;
            unsigned char third = 0;
            unsigned char fourth = 0;

            if (!Character::readContinuation(text, 1, &second) || !Character::readContinuation(text, 2, &third) || !Character::readContinuation(text, 3, &fourth))
            {
                return 0;
            }

            if (lead == 0xF0 && second < 0x90)
            {
                return 0;
            }

            if (lead == 0xF4 && second >= 0x90)
            {
                return 0;
            }

            *codePoint = (static_cast<char32_t>(lead & 0x07) << 18) | (static_cast<char32_t>(second & 0x3F) << 12) | (static_cast<char32_t>(third & 0x3F) << 6) | static_cast<char32_t>(fourth & 0x3F);
            return 4;
        }

        // A continuation byte, or a lead above F4, is not a sequence.
        return 0;
    }

    /// Encode this code point as UTF-8.
    /// @return The UTF-8 bytes. A surrogate is encoded as U+FFFD.
    EncodedCharacter encode() const
    {
        auto encoded = EncodedCharacter{};
        char32_t codePoint = this->codePointValue;

        // Surrogates have no UTF-8 form. Substitute the replacement character.
        if (codePoint >= 0xD800 && codePoint <= 0xDFFF)
        {
            codePoint = 0xFFFD;
        }

        // Split the code point into one to four UTF-8 bytes.
        if (codePoint <= 0x7F)
        {
            encoded.bytes[0] = static_cast<char>(codePoint);
            encoded.length = 1;
        }
        else if (codePoint <= 0x7FF)
        {
            encoded.bytes[0] = static_cast<char>(0xC0 | (codePoint >> 6));
            encoded.bytes[1] = static_cast<char>(0x80 | (codePoint & 0x3F));
            encoded.length = 2;
        }
        else if (codePoint <= 0xFFFF)
        {
            encoded.bytes[0] = static_cast<char>(0xE0 | (codePoint >> 12));
            encoded.bytes[1] = static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F));
            encoded.bytes[2] = static_cast<char>(0x80 | (codePoint & 0x3F));
            encoded.length = 3;
        }
        else
        {
            encoded.bytes[0] = static_cast<char>(0xF0 | (codePoint >> 18));
            encoded.bytes[1] = static_cast<char>(0x80 | ((codePoint >> 12) & 0x3F));
            encoded.bytes[2] = static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F));
            encoded.bytes[3] = static_cast<char>(0x80 | (codePoint & 0x3F));
            encoded.length = 4;
        }

        // Keep a terminator after the UTF-8 bytes so `bytes` is a C string.
        encoded.bytes[encoded.length] = '\0';

        return encoded;
    }

    /// Order this code point against other by numeric value.
    /// @param other Code point to compare.
    /// @return This code point minus other. Negative when this value is lower, zero when equal, positive when higher.
    int compareTo(const Character& other) const
    {
        return static_cast<int>(this->codePointValue) - static_cast<int>(other.codePointValue);
    }

    /// Hash this code point.
    /// @return The code point as a hash.
    size_t hash() const
    {
        return static_cast<size_t>(this->codePointValue);
    }

    /// Return this code point as a one-character string.
    /// @return The UTF-8 text for this character.
    String toString() const;
};

}
