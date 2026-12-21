#pragma once

namespace moss
{

class String;

/// Report a failed operation to the caller.
/// The message is a string literal that outlives this object. A `String` type will own that text once it exists.
class Exception
{
private:
    const char* messageText;

public:
    /// Store a message that outlives this object.
    /// @param message Text to keep, usually a string literal. Not copied.
    explicit Exception(const char* message)
        : messageText(message)
    {
    }

    /// Return the stored message.
    /// @return The message pointer passed to the constructor.
    const char* message() const
    {
        return this->messageText;
    }

    /// Return the stored message as a String.
    /// @return The message text.
    String toString() const;
};

}
