#include "CircleRasterizer.h"
#include "GeometryUtils.h"
#include <algorithm>
#include <cmath>

CircleRasterizationResult::CircleRasterizationResult()
: innerRadius(0.0)
, outerRadius(0.0)
{
}

bool CircleRasterizationResult::hasSelectedPoints() const
{
    return !selectedPoints.empty();
}

CircleRasterizationResult CircleRasterizer::rasterize(
    const GridModel& gridModel,
    const CoordinateMapper& coordinateMapper,
    const CanvasPoint& center,
    double radius,
    double windowWidth,
    double windowHeight) const
{
    // Test each cell against the circle using its nearest and farthest corners.
    CircleRasterizationResult result;
    if (!GeometryUtils::isDrawableCircleRadius(radius)) {
        return result;
    }

    const double spacing = coordinateMapper.gridSpacing(windowWidth, windowHeight);
    if (spacing <= 0.0) {
        return result;
    }
    const double halfCell = spacing / 2.0;
    bool hasFirstSelectedPoint = false;

    for (const GridPoint& point : gridModel.points()) {
        const CanvasPoint pixel = coordinateMapper.gridToCanvas(
            point.row, point.col, windowWidth, windowHeight);
        const double dx = std::abs(center.x - pixel.x);
        const double dy = std::abs(center.y - pixel.y);
        const double nearestCellDistance = std::hypot(
            (std::max)(dx - halfCell, 0.0),
            (std::max)(dy - halfCell, 0.0));
        const double farthestCellDistance = std::hypot(
            dx + halfCell, dy + halfCell);

        if (nearestCellDistance <= radius && radius <= farthestCellDistance) {
            GridPoint selectedPoint = point;
            selectedPoint.selected = true;
            result.selectedPoints.push_back(selectedPoint);

            const double pointRadius = GeometryUtils::euclideanDistance(
                center.x, center.y, pixel.x, pixel.y);
            if (!hasFirstSelectedPoint) {
                result.innerRadius = pointRadius;
                result.outerRadius = pointRadius;
                hasFirstSelectedPoint = true;
            } else {
                result.innerRadius = (std::min)(result.innerRadius, pointRadius);
                result.outerRadius = (std::max)(result.outerRadius, pointRadius);
            }
        }
    }

    return result;
}
