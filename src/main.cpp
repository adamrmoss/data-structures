#include <moss/character.hpp>

#include <stdio.h>

using namespace moss;

static void printCharacter(const Character& character);

/// Construct a few code points and print each one.
/// @return Zero.
int main()
{
    // Build a few code points across the Unicode codespace.
    Character letter = 'A';
    Character snowman = U'\u2603';
    Character grin = U'\U0001F600';

    // Show the numeric value and the character.
    printCharacter(letter);
    printCharacter(snowman);
    printCharacter(grin);

    return 0;
}

/// Print one code point as text and as a character.
/// @param character Character to print.
static void printCharacter(const Character& character)
{
    // %lX consumes an unsigned long. %s reads the UTF-8 bytes as a C string.
    unsigned long point = static_cast<unsigned long>(character.codePoint());
    EncodedCharacter encoded = character.encode();

    printf("U+%04lX %s\n", point, encoded.bytes);
}
