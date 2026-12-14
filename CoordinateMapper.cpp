#include "CoordinateMapper.h"
#include "GridConstants.h"
#include <algorithm>
#include <cmath>

CoordinateMapper::GridLayout CoordinateMapper::layoutFor(
    double windowWidth, double windowHeight) const
{
    const double smallerDimension = (std::min)(windowWidth, windowHeight);
    const double availableSpan = (std::max)(
        0.0, smallerDimension - 2.0 * GridConstants::kGridMarginPixels);
    const int largestGridDimension = (std::max)(
        GridConstants::kGridRows, GridConstants::kGridColumns);
    const double spacing = availableSpan / (largestGridDimension - 1);
    const double firstX = (windowWidth - (GridConstants::kGridColumns - 1) * spacing) / 2.0;
    const double firstY = (windowHeight - (GridConstants::kGridRows - 1) * spacing) / 2.0;

    return GridLayout{ firstX, firstY, spacing };
}

CanvasPoint CoordinateMapper::gridToCanvas(
    int row, int column, double windowWidth, double windowHeight) const
{
    const GridLayout layout = layoutFor(windowWidth, windowHeight);
    return CanvasPoint{
        layout.firstX + column * layout.spacing,
        layout.firstY + row * layout.spacing
    };
}

double CoordinateMapper::gridSpacing(double windowWidth, double windowHeight) const
{
    return layoutFor(windowWidth, windowHeight).spacing;
}

bool CoordinateMapper::canvasToGrid(
    double x, double y, double windowWidth, double windowHeight,
    int& row, int& column) const
{
    const GridLayout layout = layoutFor(windowWidth, windowHeight);
    if (layout.spacing <= 0.0) {
        return false;
    }

    const double lastX = layout.firstX
        + (GridConstants::kGridColumns - 1) * layout.spacing;
    const double lastY = layout.firstY
        + (GridConstants::kGridRows - 1) * layout.spacing;
    if (x < layout.firstX || x > lastX || y < layout.firstY || y > lastY) {
        return false;
    }

    const int mappedColumn = static_cast<int>(
        std::round((x - layout.firstX) / layout.spacing));
    const int mappedRow = static_cast<int>(
        std::round((y - layout.firstY) / layout.spacing));
    if (mappedRow < 0 || mappedRow >= GridConstants::kGridRows
        || mappedColumn < 0 || mappedColumn >= GridConstants::kGridColumns) {
        return false;
    }

    row = mappedRow;
    column = mappedColumn;
    return true;
}
