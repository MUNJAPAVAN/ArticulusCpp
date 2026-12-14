#include "GridModel.h"
#include <stdexcept>

GridModel::GridModel()
: _points()
{
    // Store the coordinates in the same row-major order used by points().
    for (int row = 0; row < GridConstants::kGridRows; ++row) {
        for (int column = 0; column < GridConstants::kGridColumns; ++column) {
            GridPoint& point = _points[indexFor(row, column)];
            point.row = row;
            point.col = column;
            point.selected = false;
        }
    }
}

const GridModel::PointArray& GridModel::points() const
{
    return _points;
}

const GridPoint& GridModel::pointAt(int row, int column) const
{
    return _points[indexFor(row, column)];
}

bool GridModel::setSelected(int row, int column, bool selected)
{
    if (row < 0 || row >= GridConstants::kGridRows
        || column < 0 || column >= GridConstants::kGridColumns) {
        return false;
    }

    _points[indexFor(row, column)].selected = selected;
    return true;
}

bool GridModel::toggleSelected(int row, int column)
{
    if (row < 0 || row >= GridConstants::kGridRows
        || column < 0 || column >= GridConstants::kGridColumns) {
        return false;
    }

    GridPoint& point = _points[indexFor(row, column)];
    point.selected = !point.selected;
    return true;
}

void GridModel::reset()
{
    for (GridPoint& point : _points) {
        point.selected = false;
    }
}

std::size_t GridModel::indexFor(int row, int column)
{
    if (row < 0 || row >= GridConstants::kGridRows
        || column < 0 || column >= GridConstants::kGridColumns) {
        throw std::out_of_range("Grid row or column is out of range.");
    }

    return static_cast<std::size_t>(row) * GridConstants::kGridColumns
        + static_cast<std::size_t>(column);
}
