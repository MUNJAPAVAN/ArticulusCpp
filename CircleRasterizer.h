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

//! Output containing selected cells and their innermost/outermost point radii.
struct CircleRasterizationResult
{
    //! Initializes an empty result with zero inner/outer radii.
    CircleRasterizationResult();

    //! Returns true when at least one grid cell intersects the circle.
    bool hasSelectedPoints() const;

    //! Selected grid cells, with their selected flags set.
    std::vector<GridPoint> selectedPoints;
    //! Minimum center-to-selected-point distance, or zero when no points are selected.
    double innerRadius;
    //! Maximum center-to-selected-point distance, or zero when no points are selected.
    double outerRadius;
};

//! Selects grid cells intersected by a circle, without depending on the renderer.
class CircleRasterizer
{
public:
    //! Applies the nearest-neighbor cell test and computes selected-point radii.
    //! \param gridModel       Logical points to test.
    //! \param coordinateMapper Supplies current spacing and point pixel positions.
    //! \param center          Original circle center in canvas pixels.
    //! \param radius          Original circle radius in pixels.
    //! \param windowWidth     Current window width in pixels.
    //! \param windowHeight    Current window height in pixels.
    //! \return Selected points and their inner/outer distances from the center.
    CircleRasterizationResult rasterize(
        const GridModel& gridModel,
        const CoordinateMapper& coordinateMapper,
        const CanvasPoint& center,
        double radius,
        double windowWidth,
        double windowHeight) const;
};

#endif // CircleRasterizer_h
