#ifndef GridModel_h
#define GridModel_h

#include "GridConstants.h"
#include <array>
#include <cstddef>

struct GridPoint
{
    int row;
    int col;
    bool selected;
};

class GridModel
{
public:
    typedef std::array<GridPoint, GridConstants::kGridPointCount> PointArray;

    GridModel();

    const PointArray& points() const;
    const GridPoint& pointAt(int row, int column) const;
    bool setSelected(int row, int column, bool selected);
    bool toggleSelected(int row, int column);
    void reset();

private:
    static std::size_t indexFor(int row, int column);

    PointArray _points;
};

#endif // GridModel_h
