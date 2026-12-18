#include <moss/character.hpp>
#include <moss/exception.hpp>
#include <moss/string.hpp>

#include <stdio.h>

using namespace moss;

static void printCharacter(const Character& character);
static void printString(const String& text);

/// Construct a few code points and strings, and print them.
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

    // A, U+2603, and U+1F600 as UTF-8 bytes.
    String text = "A\xE2\x98\x83\xF0\x9F\x98\x80";
    printString(text);

    // Read one character by index.
    printf("characterAt 1: ");
    printCharacter(text.characterAt(1));

    // Copy owns the same bytes. A move leaves the source empty.
    String copy = text;
    printf("copy == text: %s\n", copy == text ? "true" : "false");

    String taken = static_cast<String&&>(copy);
    unsigned long sourceCount = static_cast<unsigned long>(copy.count());
    printf("moved \"%s\", source count %lu\n", taken.encode(), sourceCount);

    // Order by the C string bytes.
    String early = "app";
    String later = "apple";
    printf("app < apple: %s\n", early < later ? "true" : "false");
    printf("app == app: %s\n", early == String("app") ? "true" : "false");

    // An empty string has no characters.
    String empty = "";
    printString(empty);

    // Reject a missing C string, ill-formed UTF-8, and a bad index.
    try
    {
        String missing = nullptr;
        printf("accepted null %s\n", missing.encode());
    }
    catch (const Exception& error)
    {
        printf("null: %s\n", error.message());
    }

    try
    {
        String broken = "\x80";
        printf("accepted broken %s\n", broken.encode());
    }
    catch (const Exception& error)
    {
        printf("ill-formed: %s\n", error.message());
    }

    try
    {
        empty.characterAt(0);
        printf("accepted index\n");
    }
    catch (const Exception& error)
    {
        printf("index: %s\n", error.message());
    }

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

/// Print a string, then each of its characters.
/// @param text String to print.
static void printString(const String& text)
{
    // %s reads the owned C string. %lu prints the character count.
    unsigned long count = static_cast<unsigned long>(text.count());
    printf("\"%s\" count %lu\n", text.encode(), count);

    // Walk each character.
    for (Character character : text)
    {
        printCharacter(character);
    }
}
