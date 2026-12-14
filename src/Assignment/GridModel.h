#ifndef GridModel_h
#define GridModel_h

#include "GridConstants.h"
#include <array>
#include <cstddef>

struct GridPoint
{
    //! Zero-based logical row.
    int row;
    //! Zero-based logical column.
    int col;
    //! True when the point should be rendered in the selected color.
    bool selected;
};

//! Owns the fixed-size logical grid and its per-point selection state.
class GridModel
{
public:
    typedef std::array<GridPoint, GridConstants::kGridPointCount> PointArray;

    //! Initializes every row, column, and selected flag.
    GridModel();

    //! Returns all grid points in row-major order.
    const PointArray& points() const;
    //! Returns the point at a valid row and column; throws for invalid indices.
    const GridPoint& pointAt(int row, int column) const;
    //! Sets a point's selected flag; returns false for invalid indices.
    bool setSelected(int row, int column, bool selected);
    //! Toggles a point's selected flag; returns false for invalid indices.
    bool toggleSelected(int row, int column);
    //! Clears every selected flag without changing point coordinates.
    void reset();

private:
    //! Validates and converts row/column coordinates to a row-major array index.
    static std::size_t indexFor(int row, int column);

    PointArray _points;
};

#endif // GridModel_h
