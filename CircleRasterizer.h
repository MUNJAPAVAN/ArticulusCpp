#ifndef CircleRasterizer_h
#define CircleRasterizer_h

/*
 * Each grid point owns the square cell of side length equal to the grid spacing
 * centered on that point. A circle selects the cell when its radius lies between
 * the minimum and maximum distances from the original center to that square,
 * inclusive. Testing all N grid points takes O(N) time; the result uses O(K)
 * space for the K selected points.
 */

#include "CoordinateMapper.h"
#include "GridModel.h"
#include <vector>

struct CircleRasterizationResult
{
    CircleRasterizationResult();

    bool hasSelectedPoints() const;

    std::vector<GridPoint> selectedPoints;
    double innerRadius;
    double outerRadius;
};

class CircleRasterizer
{
public:
    CircleRasterizationResult rasterize(
        const GridModel& gridModel,
        const CoordinateMapper& coordinateMapper,
        const CanvasPoint& center,
        double radius,
        double windowWidth,
        double windowHeight) const;
};

#endif // CircleRasterizer_h
