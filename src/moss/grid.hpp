#pragma once

#include <stddef.h>

#include <moss/exception.hpp>
#include <moss/object.hpp>
#include <moss/string-builder.hpp>
#include <moss/string.hpp>

namespace moss
{

/// Rectangular matrix. Each cell starts as a default-constructed `E`.
/// @tparam E Element type. Default-constructed, then copied in.
template <typename E>
class Grid : public Object<Grid<E>>
{
private:
    E** cells;
    size_t rowCount;
    size_t columnCount;

    void leaveEmpty()
    {
        // Drop the matrix without releasing it.
        this->cells = nullptr;
        this->rowCount = 0;
        this->columnCount = 0;
    }

    void allocate(size_t rows, size_t columns)
    {
        // Store the requested dimensions.
        this->rowCount = rows;
        this->columnCount = columns;

        // A grid with no rows holds no row pointers.
        if (rows == 0)
        {
            this->cells = nullptr;
            return;
        }

        // Own one default-constructed row for each row index.
        this->cells = new E*[rows];

        for (size_t row = 0; row < rows; row++)
        {
            this->cells[row] = new E[columns];
        }
    }

    void copyFrom(const Grid& other)
    {
        // Allocate a matrix of the same size.
        this->allocate(other.rowCount, other.columnCount);

        // Copy each cell from the source matrix.
        for (size_t row = 0; row < this->rowCount; row++)
        {
            for (size_t column = 0; column < this->columnCount; column++)
            {
                this->cells[row][column] = other.cells[row][column];
            }
        }
    }

    void clear()
    {
        // Release every row, then the row-pointer array.
        if (this->cells != nullptr)
        {
            for (size_t row = 0; row < this->rowCount; row++)
            {
                delete[] this->cells[row];
            }

            delete[] this->cells;
        }

        this->leaveEmpty();
    }

public:
    /// Construct a matrix of default-constructed cells.
    /// @param rows Row count.
    /// @param columns Column count.
    Grid(size_t rows, size_t columns)
        : cells(nullptr),
          rowCount(0),
          columnCount(0)
    {
        this->allocate(rows, columns);
    }

    /// Release every cell and the row pointers.
    ~Grid()
    {
        this->clear();
    }

    /// Copy the cells from other.
    /// @param other Grid to copy.
    Grid(const Grid& other)
        : cells(nullptr),
          rowCount(0),
          columnCount(0)
    {
        this->copyFrom(other);
    }

    /// Replace these cells with a copy of other.
    /// @param other Grid to copy.
    /// @return This grid.
    Grid& operator=(const Grid& other)
    {
        // Keep the current matrix when other is this grid.
        if (this == &other)
        {
            return *this;
        }

        // Copy before releasing the current matrix.
        auto copy = Grid<E>(other);
        this->clear();
        this->cells = copy.cells;
        this->rowCount = copy.rowCount;
        this->columnCount = copy.columnCount;
        copy.leaveEmpty();
        return *this;
    }

    /// Take the matrix from other and leave other empty.
    /// @param other Grid to take.
    Grid(Grid&& other)
        : cells(other.cells),
          rowCount(other.rowCount),
          columnCount(other.columnCount)
    {
        // Leave the source holding no matrix.
        other.leaveEmpty();
    }

    /// Take the matrix from other and leave other empty.
    /// @param other Grid to take.
    /// @return This grid.
    Grid& operator=(Grid&& other)
    {
        // Keep the current matrix when other is this grid.
        if (this == &other)
        {
            return *this;
        }

        // Take the source matrix, then leave the source empty, before releasing ours.
        E** takenCells = other.cells;
        size_t takenRows = other.rowCount;
        size_t takenColumns = other.columnCount;
        other.leaveEmpty();

        this->clear();
        this->cells = takenCells;
        this->rowCount = takenRows;
        this->columnCount = takenColumns;
        return *this;
    }

    /// Return the cell at row and column.
    /// @param row Zero-based row.
    /// @param column Zero-based column.
    /// @return The cell at that position.
    E& operator()(size_t row, size_t column)
    {
        // Reject a row or a column past the last cell.
        if (row >= this->rowCount || column >= this->columnCount)
        {
            throw Exception("index");
        }

        return this->cells[row][column];
    }

    /// Return the cell at row and column.
    /// @param row Zero-based row.
    /// @param column Zero-based column.
    /// @return The cell at that position.
    const E& operator()(size_t row, size_t column) const
    {
        // Reject a row or a column past the last cell.
        if (row >= this->rowCount || column >= this->columnCount)
        {
            throw Exception("index");
        }

        return this->cells[row][column];
    }

    /// Return how many rows the grid holds.
    /// @return The row count.
    size_t rows() const
    {
        return this->rowCount;
    }

    /// Return how many columns the grid holds.
    /// @return The column count.
    size_t columns() const
    {
        return this->columnCount;
    }

    /// Report whether the grid holds no cells.
    /// @return True when the grid has no rows or no columns.
    bool isEmpty() const
    {
        return this->rowCount == 0 || this->columnCount == 0;
    }

    /// A position in a Grid, used to walk cells in row-major order.
    class Iterator
    {
    private:
        friend class Grid;

        Grid* grid;
        size_t row;
        size_t column;

        Iterator(Grid* grid, size_t row, size_t column)
            : grid(grid),
              row(row),
              column(column)
        {
        }

    public:
        /// Read the cell at this position.
        /// @return The cell.
        E& operator*() const
        {
            return this->grid->cells[this->row][this->column];
        }

        /// Advance to the next cell in row-major order.
        /// @return This iterator.
        Iterator& operator++()
        {
            // Step across the current row.
            this->column++;

            // Wrap to the first column of the next row.
            if (this->column >= this->grid->columnCount)
            {
                this->column = 0;
                this->row++;
            }

            return *this;
        }

        /// Report whether two positions differ.
        /// @param other Position to compare.
        /// @return True when the positions differ.
        bool operator!=(const Iterator& other) const
        {
            return this->row != other.row || this->column != other.column;
        }
    };

    /// A position in a const Grid, used to walk cells in row-major order.
    class ConstIterator
    {
    private:
        friend class Grid;

        const Grid* grid;
        size_t row;
        size_t column;

        ConstIterator(const Grid* grid, size_t row, size_t column)
            : grid(grid),
              row(row),
              column(column)
        {
        }

    public:
        /// Read the cell at this position.
        /// @return The cell.
        const E& operator*() const
        {
            return this->grid->cells[this->row][this->column];
        }

        /// Advance to the next cell in row-major order.
        /// @return This iterator.
        ConstIterator& operator++()
        {
            // Step across the current row.
            this->column++;

            // Wrap to the first column of the next row.
            if (this->column >= this->grid->columnCount)
            {
                this->column = 0;
                this->row++;
            }

            return *this;
        }

        /// Report whether two positions differ.
        /// @param other Position to compare.
        /// @return True when the positions differ.
        bool operator!=(const ConstIterator& other) const
        {
            return this->row != other.row || this->column != other.column;
        }
    };

    /// Return the position of the first cell.
    /// @return The start of the walk. Equal to end when the grid is empty.
    Iterator begin()
    {
        // Return the end position when the grid holds no cells.
        if (this->isEmpty())
        {
            return this->end();
        }

        return Iterator(this, 0, 0);
    }

    /// Return the position past the last cell.
    /// @return The end of the walk.
    Iterator end()
    {
        return Iterator(this, this->rowCount, 0);
    }

    /// Return the position of the first cell.
    /// @return The start of the walk. Equal to end when the grid is empty.
    ConstIterator begin() const
    {
        // Return the end position when the grid holds no cells.
        if (this->isEmpty())
        {
            return this->end();
        }

        return ConstIterator(this, 0, 0);
    }

    /// Return the position past the last cell.
    /// @return The end of the walk.
    ConstIterator end() const
    {
        return ConstIterator(this, this->rowCount, 0);
    }

    /// Report whether both grids have the same dimensions and equal cells.
    /// @param other Grid to compare.
    /// @return True when dimensions match and every cell is equal.
    bool equals(const Grid<E>& other) const
    {
        // Reject grids with different dimensions.
        if (this->rowCount != other.rowCount || this->columnCount != other.columnCount)
        {
            return false;
        }

        // Compare every cell in row-major order.
        for (size_t row = 0; row < this->rowCount; row++)
        {
            for (size_t column = 0; column < this->columnCount; column++)
            {
                if (!(this->cells[row][column] == other.cells[row][column]))
                {
                    return false;
                }
            }
        }

        return true;
    }

    /// Hash this grid from its dimensions and cells in row-major order.
    /// @return The combined hash.
    size_t hash() const
    {
        size_t hashed = this->rowCount * 31 + this->columnCount;

        // Mix every cell hash in row-major order.
        for (size_t row = 0; row < this->rowCount; row++)
        {
            for (size_t column = 0; column < this->columnCount; column++)
            {
                hashed = hashed * 31 + Object<Grid<E>>::hashOf(this->cells[row][column]);
            }
        }

        return hashed;
    }

    /// Format this grid as rows of cells: "[[a, b], [c, d]]".
    /// @return The formatted grid text.
    String toString() const
    {
        // Format each row as a bracketed list inside outer brackets.
        StringBuilder builder;
        builder.append("[");

        for (size_t row = 0; row < this->rowCount; row++)
        {
            if (row > 0)
            {
                builder.append(", ");
            }

            builder.append("[");

            for (size_t column = 0; column < this->columnCount; column++)
            {
                if (column > 0)
                {
                    builder.append(", ");
                }

                builder.append(this->cells[row][column]);
            }

            builder.append("]");
        }

        builder.append("]");
        return builder.toString();
    }
};

}
