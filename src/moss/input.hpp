#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <moss/exception.hpp>
#include <moss/string.hpp>

namespace moss
{

/// Byte and line input stream backed by `stdio.h` or an owned memory buffer.
class Input
{
private:
    static constexpr size_t INITIAL_LINE_CAPACITY = 64;

    FILE* handle;
    bool ownsHandle;
    bool memoryBacked;
    char* buffer;
    size_t byteCount;
    size_t position;

    void leaveEmpty()
    {
        // Drop ownership without closing or freeing.
        this->handle = nullptr;
        this->ownsHandle = false;
        this->memoryBacked = false;
        this->buffer = nullptr;
        this->byteCount = 0;
        this->position = 0;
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

    Input(FILE* handle, bool ownsHandle)
        : handle(handle),
          ownsHandle(ownsHandle),
          memoryBacked(false),
          buffer(nullptr),
          byteCount(0),
          position(0)
    {
    }

    Input(const char* bytes, size_t count)
        : handle(nullptr),
          ownsHandle(false),
          memoryBacked(true),
          buffer(nullptr),
          byteCount(count),
          position(0)
    {
        // Copy the source bytes into an owned buffer.
        if (count > 0)
        {
            this->buffer = new char[count]();
            memcpy(this->buffer, bytes, count);
        }
    }

    int nextByte()
    {
        // Read one byte from the memory buffer.
        if (this->memoryBacked)
        {
            if (this->position >= this->byteCount)
            {
                return EOF;
            }

            unsigned char byte = static_cast<unsigned char>(this->buffer[this->position]);
            this->position++;
            return static_cast<int>(byte);
        }

        // Read one byte from the underlying FILE handle.
        if (this->handle == nullptr)
        {
            return EOF;
        }

        return fgetc(this->handle);
    }

public:
    /// Release any owned file handle or memory buffer.
    ~Input()
    {
        this->clear();
    }

    /// Input streams cannot be copied.
    Input(const Input&) = delete;

    /// Input streams cannot be copy-assigned.
    Input& operator=(const Input&) = delete;

    /// Take ownership of other's stream state.
    /// @param other Input stream to take.
    Input(Input&& other)
        : handle(other.handle),
          ownsHandle(other.ownsHandle),
          memoryBacked(other.memoryBacked),
          buffer(other.buffer),
          byteCount(other.byteCount),
          position(other.position)
    {
        other.leaveEmpty();
    }

    /// Take ownership of other's stream state.
    /// @param other Input stream to take.
    /// @return This stream.
    Input& operator=(Input&& other)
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
        this->position = other.position;
        other.leaveEmpty();
        return *this;
    }

    /// Return an Input wrapping `stdin`.
    /// @return Input reading from standard input.
    static Input standard()
    {
        return Input(stdin, false);
    }

    /// Open a file for reading.
    /// @param path File path to open.
    /// @return Input owning the opened file handle.
    static Input file(const String& path)
    {
        // Open the file in binary read mode and reject failure.
        FILE* opened = fopen(path.encode(), "rb");

        if (opened == nullptr)
        {
            throw Exception("file");
        }

        return Input(opened, true);
    }

    /// Return an Input backed by a copy of text.
    /// @param text Text to read from.
    /// @return Memory-backed input stream.
    static Input memory(const String& text)
    {
        const char* bytes = text.encode();
        return Input(bytes, strlen(bytes));
    }

    /// Read up to count bytes into destination.
    /// @param destination Buffer receiving the bytes.
    /// @param count Maximum number of bytes to read.
    /// @return The number of bytes actually read.
    size_t read(char* destination, size_t count)
    {
        // Nothing to read for an empty span.
        if (count == 0)
        {
            return 0;
        }

        // Reject a null destination when bytes are requested.
        if (destination == nullptr)
        {
            throw Exception("data");
        }

        // Copy available bytes from the memory buffer.
        if (this->memoryBacked)
        {
            size_t remaining = this->byteCount - this->position;
            size_t taken = count < remaining ? count : remaining;

            if (taken > 0)
            {
                memcpy(destination, this->buffer + this->position, taken);
                this->position += taken;
            }

            return taken;
        }

        // Read from the underlying FILE handle.
        if (this->handle == nullptr)
        {
            return 0;
        }

        return fread(destination, 1, count, this->handle);
    }

    /// Read one line of text, stopping before `\n` or end of input.
    /// A `\r` immediately before `\n` is stripped.
    /// @return The line as a String.
    String readLine()
    {
        size_t lineCapacity = Input::INITIAL_LINE_CAPACITY;
        size_t lineCount = 0;
        auto line = new char[lineCapacity]();

        // Accumulate bytes until newline or EOF.
        try
        {
            while (true)
            {
                int value = this->nextByte();

                if (value == EOF || value == '\n')
                {
                    break;
                }

                if (lineCount + 1 >= lineCapacity)
                {
                    if (lineCapacity > SIZE_MAX / 2)
                    {
                        throw Exception("capacity");
                    }

                    size_t nextCapacity = lineCapacity * 2;
                    auto nextLine = new char[nextCapacity]();
                    memcpy(nextLine, line, lineCount);
                    delete[] line;
                    line = nextLine;
                    lineCapacity = nextCapacity;
                }

                line[lineCount] = static_cast<char>(value);
                lineCount++;
            }

            // Strip a trailing carriage return from CRLF line endings.
            if (lineCount > 0 && line[lineCount - 1] == '\r')
            {
                lineCount--;
            }

            line[lineCount] = '\0';
            auto result = String(line);
            delete[] line;
            return result;
        }
        catch (...)
        {
            delete[] line;
            throw;
        }
    }

    /// Report whether the stream has reached end of input.
    /// @return True when no more bytes remain.
    bool isEnd() const
    {
        if (this->memoryBacked)
        {
            return this->position >= this->byteCount;
        }

        return this->handle == nullptr || feof(this->handle) != 0;
    }
};

/// Standard input stream wrapping the process `stdin`.
inline Input cin = Input::standard();

}
