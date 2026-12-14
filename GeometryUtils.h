#ifndef GeometryUtils_h
#define GeometryUtils_h

namespace GeometryUtils
{
    //! Circles at or below half a pixel are treated as zero-sized.
    constexpr double kMinimumCircleRadiusPixels = 0.5;

    //! Computes Euclidean distance between two points in double precision.
    double euclideanDistance(double firstX, double firstY,
                             double secondX, double secondY);
    //! Reports whether a radius is finite and large enough to draw or rasterize.
    bool isDrawableCircleRadius(double radius);
}

#endif // GeometryUtils_h
