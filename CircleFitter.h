/*
 * The fitter first centers and scales the input points, then solves the algebraic
 * least-squares circle equation, solving its normal equations with partial-pivot
 * elimination. That estimate is only a starting point because algebraic residuals
 * are not actual radial distances; Gauss-Newton iterations refine it by minimizing
 * geometric radial error. Each iteration scans N points, with at most 20
 * iterations, so the time complexity is O(N) for the fixed iteration limit and
 * the working space is O(N).
 */
#ifndef CircleFitter_h
#define CircleFitter_h

#include "CoordinateMapper.h"
#include <vector>

enum class CircleFitError
{
    None,
    TooFewPoints,
    NonFiniteInput,
    DegeneratePoints,
    SingularSystem,
    InvalidRadius,
    NumericalFailure
};

struct CircleFitResult
{
    CircleFitResult();
    bool success;
    CanvasPoint center;
    double radius;
    CircleFitError error;
};

class CircleFitter
{
public:
    CircleFitResult fit(const std::vector<CanvasPoint>& points) const;
};

#endif // CircleFitter_h
