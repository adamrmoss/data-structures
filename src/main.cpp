#include <moss/array-list.hpp>
#include <moss/character.hpp>
#include <moss/exception.hpp>
#include <moss/linked-list.hpp>
#include <moss/string.hpp>

#include <stddef.h>
#include <stdio.h>

using namespace moss;

static void printCharacter(const Character& character);
static void printString(const String& text);
static void printList(const List<int>& values);

/// Construct a few code points, strings, and lists, and print them.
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

    // Build a short linked list and an array list long enough to grow past 4 slots.
    LinkedList<int> linked = LinkedList<int>::of(1, 2, 3);
    ArrayList<int> values = ArrayList<int>::of(1, 2, 3, 4, 5);
    List<int>& linkedList = linked;
    List<int>& arrayList = values;

    printf("linked: ");
    printList(linkedList);
    printf("array: ");
    printList(arrayList);

    // Append, prepend, and replace the front element.
    linkedList.push(4);
    linkedList.unshift(0);
    linkedList[0] = 8;

    // Index 4 walks this linked list from the tail.
    printf("linked edited: ");
    printList(linkedList);

    arrayList.push(6);
    arrayList.unshift(0);
    arrayList[0] = 8;
    printf("array edited: ");
    printList(arrayList);

    // Remove from both ends.
    printf("linked pop %d\n", linkedList.pop());
    printf("linked shift %d\n", linkedList.shift());
    printf("linked trimmed: ");
    printList(linkedList);

    printf("array pop %d\n", arrayList.pop());
    printf("array shift %d\n", arrayList.shift());
    printf("array trimmed: ");
    printList(arrayList);

    // Copy owns the same elements. A move leaves the source empty.
    LinkedList<int> linkedCopy = linked;
    printf("linked copy: ");
    printList(linkedCopy);

    LinkedList<int> linkedTaken = static_cast<LinkedList<int>&&>(linkedCopy);
    unsigned long linkedSourceCount = static_cast<unsigned long>(linkedCopy.count());
    printf("moved linked, source count %lu: ", linkedSourceCount);
    printList(linkedTaken);

    ArrayList<int> arrayCopy = values;
    printf("array copy: ");
    printList(arrayCopy);

    ArrayList<int> arrayTaken = static_cast<ArrayList<int>&&>(arrayCopy);
    unsigned long arraySourceCount = static_cast<unsigned long>(arrayCopy.count());
    printf("moved array, source count %lu: ", arraySourceCount);
    printList(arrayTaken);

    // An empty of() has no elements.
    LinkedList<int> emptyLinked = LinkedList<int>::of();
    ArrayList<int> emptyArray = ArrayList<int>::of();
    printf("empty linked: %s\n", emptyLinked.isEmpty() ? "true" : "false");
    printf("empty array: %s\n", emptyArray.isEmpty() ? "true" : "false");

    // Pop until the linked list is empty.
    while (!linkedList.isEmpty())
    {
        linkedList.pop();
    }

    printf("cleared linked: %s\n", linkedList.isEmpty() ? "true" : "false");

    // Reject pop on an empty list and an index past the end.
    try
    {
        linkedList.pop();
        printf("accepted pop\n");
    }
    catch (const Exception& error)
    {
        printf("empty: %s\n", error.message());
    }

    try
    {
        arrayList[arrayList.count()];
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

/// Print a list count and each element.
/// @param values List to print.
static void printList(const List<int>& values)
{
    // %lu prints the count. %d prints each int.
    unsigned long count = static_cast<unsigned long>(values.count());
    printf("count %lu:", count);

    // Walk each element through the list interface.
    for (size_t index = 0; index < values.count(); index++)
    {
        printf(" %d", values[index]);
    }

    printf("\n");
}
