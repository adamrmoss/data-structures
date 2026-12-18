#pragma once

#include <stddef.h>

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

/// One Unicode code point, from U+0000 through U+10FFFF, including surrogates.
/// `encode` writes that code point as UTF-8 bytes.
class Character
{
private:
    char32_t codePointValue;

public:
    /// Lowest Unicode code point, U+0000.
    static constexpr char32_t MIN_CODE_POINT = 0;

    /// Highest Unicode code point, U+10FFFF.
    static constexpr char32_t MAX_CODE_POINT = 0x10FFFF;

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

    /// Encode this code point as UTF-8.
    /// @return The UTF-8 bytes. A surrogate is encoded as U+FFFD.
    EncodedCharacter encode() const
    {
        EncodedCharacter encoded = {};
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
    /// @return Negative when this value is lower, zero when equal, positive when higher.
    int compareTo(const Character& other) const
    {
        // Order by the numeric code point.
        if (this->codePointValue < other.codePointValue)
        {
            return -1;
        }

        if (this->codePointValue > other.codePointValue)
        {
            return 1;
        }

        return 0;
    }

    /// Report whether both objects store the same code point.
    /// @param other Code point to compare.
    /// @return True when the code points are equal.
    bool operator==(const Character& other) const
    {
        return this->compareTo(other) == 0;
    }

    /// Report whether the code points differ.
    /// @param other Code point to compare.
    /// @return True when the code points differ.
    bool operator!=(const Character& other) const
    {
        return this->compareTo(other) != 0;
    }

    /// Report whether this code point is numerically lower.
    /// @param other Code point to compare.
    /// @return True when this code point is lower.
    bool operator<(const Character& other) const
    {
        return this->compareTo(other) < 0;
    }

    /// Report whether this code point is numerically higher.
    /// @param other Code point to compare.
    /// @return True when this code point is higher.
    bool operator>(const Character& other) const
    {
        return this->compareTo(other) > 0;
    }

    /// Report whether this code point is lower than or equal to other.
    /// @param other Code point to compare.
    /// @return True when this code point is lower or equal.
    bool operator<=(const Character& other) const
    {
        return this->compareTo(other) <= 0;
    }

    /// Report whether this code point is higher than or equal to other.
    /// @param other Code point to compare.
    /// @return True when this code point is higher or equal.
    bool operator>=(const Character& other) const
    {
        return this->compareTo(other) >= 0;
    }
};

}
