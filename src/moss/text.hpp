#pragma once

#include <stddef.h>

#include <moss/array-list.hpp>
#include <moss/list.hpp>
#include <moss/string-builder.hpp>
#include <moss/string.hpp>

namespace moss
{

/// Join parts with delimiter between them.
/// @param parts Texts to join, in order.
/// @param delimiter Text placed between parts.
/// @return The joined text. Empty when parts is empty.
inline String joinStrings(const List<String>& parts, const String& delimiter)
{
    // Return an empty text when the list is empty.
    if (parts.count() == 0)
    {
        return String();
    }

    // Return the only part unchanged.
    if (parts.count() == 1)
    {
        return parts[0];
    }

    // Accumulate parts and delimiters in one builder so concatenation copies once.
    StringBuilder builder;
    builder.append(parts[0]);

    for (size_t index = 1; index < parts.count(); index++)
    {
        builder.append(delimiter);
        builder.append(parts[index]);
    }

    return builder.toString();
}

/// Split text on delimiter.
/// @param text Text to split.
/// @param delimiter Literal text that separates pieces.
/// @return The pieces. A delimiter at either end yields an empty piece. An empty delimiter yields one piece per character.
inline ArrayList<String> splitString(const String& text, const String& delimiter)
{
    ArrayList<String> pieces;

    // Yield one piece per character when the delimiter is empty.
    if (delimiter.count() == 0)
    {
        for (size_t index = 0; index < text.count(); index++)
        {
            pieces.push(text.substring(index, index + 1));
        }

        return pieces;
    }

    // Walk text and slice out each piece between delimiter matches.
    size_t start = 0;
    size_t index = 0;

    while (index < text.count())
    {
        size_t remaining = text.count() - index;

        if (remaining >= delimiter.count() && text.substring(index, index + delimiter.count()) == delimiter)
        {
            pieces.push(text.substring(start, index));
            index += delimiter.count();
            start = index;
            continue;
        }

        index++;
    }

    // Keep the tail after the last delimiter, including a trailing empty piece.
    pieces.push(text.substring(start, text.count()));
    return pieces;
}

}
