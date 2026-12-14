#ifndef GeometryUtils_h
#define GeometryUtils_h

namespace GeometryUtils
{
    constexpr double kMinimumCircleRadiusPixels = 0.5;

    double euclideanDistance(double firstX, double firstY,
                             double secondX, double secondY);
    bool isDrawableCircleRadius(double radius);
}

#endif // GeometryUtils_h
