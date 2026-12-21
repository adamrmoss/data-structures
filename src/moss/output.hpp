#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <moss/array-list.hpp>
#include <moss/dictionary.hpp>
#include <moss/exception.hpp>
#include <moss/list.hpp>
#include <moss/object.hpp>
#include <moss/pair.hpp>
#include <moss/set.hpp>
#include <moss/string.hpp>
#include <moss/text.hpp>

namespace moss
{

/// Byte and text output stream backed by `stdio.h` or an owned memory buffer.
class Output
{
private:
    static constexpr size_t INITIAL_CAPACITY = 64;

    FILE* handle;
    bool ownsHandle;
    bool memoryBacked;
    char* buffer;
    size_t byteCount;
    size_t capacity;

    void leaveEmpty()
    {
        // Drop ownership without closing or freeing.
        this->handle = nullptr;
        this->ownsHandle = false;
        this->memoryBacked = false;
        this->buffer = nullptr;
        this->byteCount = 0;
        this->capacity = 0;
    }

    void clear()
    {
        // Close an owned file handle and release any memory buffer.
        if (this->ownsHandle && this->handle != nullptr)
        {
            fclose(this->handle);
        }

        delete[] this->buffer;
        this->leaveEmpty();
    }

    void reserve(size_t extra)
    {
        // Reject a size that would wrap.
        if (extra > SIZE_MAX - this->byteCount - 1)
        {
            throw Exception("capacity");
        }

        size_t needed = this->byteCount + extra + 1;

        if (needed <= this->capacity)
        {
            return;
        }

        // Grow by doubling until the buffer fits the incoming bytes and terminator.
        size_t nextCapacity = this->capacity == 0 ? Output::INITIAL_CAPACITY : this->capacity;

        while (nextCapacity < needed)
        {
            if (nextCapacity > SIZE_MAX / 2)
            {
                nextCapacity = needed;
                break;
            }

            nextCapacity *= 2;
        }

        auto nextBuffer = new char[nextCapacity];

        if (this->byteCount > 0)
        {
            memcpy(nextBuffer, this->buffer, this->byteCount);
        }

        nextBuffer[this->byteCount] = '\0';
        delete[] this->buffer;
        this->buffer = nextBuffer;
        this->capacity = nextCapacity;
    }

    Output(FILE* handle, bool ownsHandle)
        : handle(handle),
          ownsHandle(ownsHandle),
          memoryBacked(false),
          buffer(nullptr),
          byteCount(0),
          capacity(0)
    {
    }

    Output()
        : handle(nullptr),
          ownsHandle(false),
          memoryBacked(true),
          buffer(nullptr),
          byteCount(0),
          capacity(0)
    {
    }

    template <typename E>
    Output& writeInterface(const List<E>& value)
    {
        // Format the list interface as "[a, b, c]".
        ArrayList<String> parts;

        for (size_t index = 0; index < value.count(); index++)
        {
            parts.push(String::of(value[index]));
        }

        auto formatted = String("[") + joinStrings(parts, String(", ")) + String("]");
        this->write(formatted.encode());
        return *this;
    }

    template <typename E>
    Output& writeInterface(const Set<E>& value)
    {
        // Format the set interface as "{a, b, c}".
        auto items = value.toList();
        ArrayList<String> parts;

        for (const auto& item : items)
        {
            parts.push(String::of(item));
        }

        auto formatted = String("{") + joinStrings(parts, String(", ")) + String("}");
        this->write(formatted.encode());
        return *this;
    }

    template <typename K, typename V>
    Output& writeInterface(const Dictionary<K, V>& value)
    {
        // Format the dictionary interface as "{key: value, ...}".
        auto items = value.toList();
        ArrayList<String> parts;

        for (const auto& entry : items)
        {
            parts.push(String::of(entry.key) + String(": ") + String::of(entry.value));
        }

        auto formatted = String("{") + joinStrings(parts, String(", ")) + String("}");
        this->write(formatted.encode());
        return *this;
    }

public:
    /// Release any owned file handle or memory buffer.
    ~Output()
    {
        this->clear();
    }

    /// Output streams cannot be copied.
    Output(const Output&) = delete;

    /// Output streams cannot be copy-assigned.
    Output& operator=(const Output&) = delete;

    /// Take ownership of other's stream state.
    /// @param other Output stream to take.
    Output(Output&& other)
        : handle(other.handle),
          ownsHandle(other.ownsHandle),
          memoryBacked(other.memoryBacked),
          buffer(other.buffer),
          byteCount(other.byteCount),
          capacity(other.capacity)
    {
        other.leaveEmpty();
    }

    /// Take ownership of other's stream state.
    /// @param other Output stream to take.
    /// @return This stream.
    Output& operator=(Output&& other)
    {
        // Keep the current state when other is this stream.
        if (this == &other)
        {
            return *this;
        }

        // Release current resources before taking ownership from other.
        this->clear();
        this->handle = other.handle;
        this->ownsHandle = other.ownsHandle;
        this->memoryBacked = other.memoryBacked;
        this->buffer = other.buffer;
        this->byteCount = other.byteCount;
        this->capacity = other.capacity;
        other.leaveEmpty();
        return *this;
    }

    /// Return an Output wrapping `stdout`.
    /// @return Output writing to standard output.
    static Output standard()
    {
        return Output(stdout, false);
    }

    /// Return an Output wrapping `stderr`.
    /// @return Output writing to standard error.
    static Output error()
    {
        return Output(stderr, false);
    }

    /// Open a file for writing.
    /// @param path File path to open.
    /// @return Output owning the opened file handle.
    static Output file(const String& path)
    {
        // Open the file in binary write mode and reject failure.
        FILE* opened = fopen(path.encode(), "wb");

        if (opened == nullptr)
        {
            throw Exception("file");
        }

        return Output(opened, true);
    }

    /// Return an Output backed by an owned memory buffer.
    /// @return Memory-backed output stream.
    static Output memory()
    {
        return Output();
    }

    /// Write count bytes from data.
    /// @param data Bytes to write.
    /// @param count Number of bytes to write.
    void write(const char* data, size_t count)
    {
        // Nothing to write for an empty span.
        if (count == 0)
        {
            return;
        }

        // Reject a null pointer when bytes are requested.
        if (data == nullptr)
        {
            throw Exception("data");
        }

        // Append to the memory buffer when memory-backed.
        if (this->memoryBacked)
        {
            this->reserve(count);
            memcpy(this->buffer + this->byteCount, data, count);
            this->byteCount += count;
            this->buffer[this->byteCount] = '\0';
            return;
        }

        // Write to the underlying FILE handle.
        if (this->handle == nullptr || fwrite(data, 1, count, this->handle) != count)
        {
            throw Exception("write");
        }
    }

    /// Write a null-terminated C string.
    /// @param text Null-terminated bytes to write.
    void write(const char* text)
    {
        // Reject a missing C string.
        if (text == nullptr)
        {
            throw Exception("text");
        }

        this->write(text, strlen(text));
    }

    /// Flush buffered bytes to the underlying file handle.
    void flush()
    {
        if (this->handle != nullptr)
        {
            fflush(this->handle);
        }
    }

    /// Return the captured bytes of a memory-backed Output as a String.
    /// @return The captured text.
    String text() const
    {
        // Reject non-memory streams.
        if (!this->memoryBacked)
        {
            throw Exception("memory");
        }

        if (this->buffer == nullptr)
        {
            return String();
        }

        return String(this->buffer);
    }

    /// Write a C string to this stream.
    /// @param value Null-terminated bytes to write.
    /// @return This stream.
    Output& operator<<(const char* value)
    {
        this->write(value);
        return *this;
    }

    /// Write a boolean to this stream.
    /// @param value Boolean to write.
    /// @return This stream.
    Output& operator<<(bool value)
    {
        this->write(String::of(value).encode());
        return *this;
    }

    /// Write a single character byte to this stream.
    /// @param value Character to write.
    /// @return This stream.
    Output& operator<<(char value)
    {
        this->write(&value, 1);
        return *this;
    }

    /// Write an integer to this stream.
    /// @param value Integer to write.
    /// @return This stream.
    Output& operator<<(int value)
    {
        this->write(String::of(value).encode());
        return *this;
    }

    /// Write a long integer to this stream.
    /// @param value Integer to write.
    /// @return This stream.
    Output& operator<<(long value)
    {
        this->write(String::of(value).encode());
        return *this;
    }

    /// Write a long long integer to this stream.
    /// @param value Integer to write.
    /// @return This stream.
    Output& operator<<(long long value)
    {
        this->write(String::of(value).encode());
        return *this;
    }

    /// Write an unsigned integer to this stream.
    /// @param value Integer to write.
    /// @return This stream.
    Output& operator<<(unsigned int value)
    {
        this->write(String::of(value).encode());
        return *this;
    }

    /// Write an unsigned long integer to this stream.
    /// @param value Integer to write.
    /// @return This stream.
    Output& operator<<(unsigned long value)
    {
        this->write(String::of(value).encode());
        return *this;
    }

    /// Write an unsigned long long integer to this stream.
    /// @param value Integer to write.
    /// @return This stream.
    Output& operator<<(unsigned long long value)
    {
        this->write(String::of(value).encode());
        return *this;
    }

    /// Write a float to this stream.
    /// @param value Number to write.
    /// @return This stream.
    Output& operator<<(float value)
    {
        this->write(String::of(value).encode());
        return *this;
    }

    /// Write a double to this stream.
    /// @param value Number to write.
    /// @return This stream.
    Output& operator<<(double value)
    {
        this->write(String::of(value).encode());
        return *this;
    }

    /// Write an Exception's message to this stream.
    /// @param value Exception to write.
    /// @return This stream.
    Output& operator<<(const Exception& value)
    {
        this->write(value.toString().encode());
        return *this;
    }

    /// Write a Pair to this stream as "(key, value)".
    /// @tparam K Key type.
    /// @tparam V Value type.
    /// @param value Pair to write.
    /// @return This stream.
    template <typename K, typename V>
    Output& operator<<(const Pair<K, V>& value)
    {
        this->write(String::of(value).encode());
        return *this;
    }

    /// Write any Object to this stream via its toString method.
    /// @tparam O Concrete Object type.
    /// @param value Object to write.
    /// @return This stream.
    template <typename O>
    Output& operator<<(const Object<O>& value)
    {
        this->write(value.toString().encode());
        return *this;
    }

    /// Write a polymorphic collection interface (`List`, `Set`, or `Dictionary`) to this stream.
    /// @tparam C Collection interface type.
    /// @param value Collection to write.
    /// @return This stream.
    template <typename C>
    requires (!requires (const C& value) { value.toString(); })
    Output& operator<<(const C& value)
    {
        return this->writeInterface(value);
    }
};

}
