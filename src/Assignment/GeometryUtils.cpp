#include "GeometryUtils.h"
#include <cmath>

double GeometryUtils::euclideanDistance(
    double firstX, double firstY, double secondX, double secondY)
{
    return std::hypot(secondX - firstX, secondY - firstY);
}

bool GeometryUtils::isDrawableCircleRadius(double radius)
{
    return std::isfinite(radius) && radius > kMinimumCircleRadiusPixels;
}
