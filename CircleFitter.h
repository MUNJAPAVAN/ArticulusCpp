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

//! Reason a circle fit failed; None is returned only for a successful fit.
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
    //! Initializes a failed result with a numerical-failure code.
    CircleFitResult();
    //! True only when center and radius contain a valid fit.
    bool success;
    //! Fitted center in the same coordinate system as the input points.
    CanvasPoint center;
    //! Fitted positive radius in the same units as the input points.
    double radius;
    //! Success or failure reason for the attempt.
    CircleFitError error;
};

//! Fits a circle to a set of double-precision 2D points.
class CircleFitter
{
public:
    //! Fits all input points and reports degeneracy or numerical failure explicitly.
    //! \param points Input point coordinates.
    //! \return Fit status, center, radius, and an error code.
    CircleFitResult fit(const std::vector<CanvasPoint>& points) const;
};

#endif // CircleFitter_h
