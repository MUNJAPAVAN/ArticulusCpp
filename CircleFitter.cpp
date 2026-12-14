#include "CircleFitter.h"
#include <algorithm>
#include <cmath>

namespace
{
    const int kParameterCount = 3;
    const int kMaximumGaussNewtonIterations = 20;
    const double kPivotRelativeTolerance = 1e-12;
    const double kMinimumVarianceRatio = 1e-10;
    const double kZeroDistanceTolerance = 1e-12;
    const double kGaussNewtonUpdateTolerance = 1e-10;

    // Produces a consistent failed result for all early-exit cases.
    CircleFitResult failure(CircleFitError error)
    {
        CircleFitResult result;
        result.error = error;
        return result;
    }

    // Solves a 3x3 linear system with partial pivoting and a scale-relative pivot guard.
    bool solveThreeByThreeSystem(
        const double coefficients[kParameterCount][kParameterCount],
        const double rightHandSide[kParameterCount],
        double solution[kParameterCount])
    {
        double augmented[kParameterCount][kParameterCount + 1];
        double matrixScale = 0.0;
        for (int row = 0; row < kParameterCount; ++row) {
            for (int column = 0; column < kParameterCount; ++column) {
                augmented[row][column] = coefficients[row][column];
                matrixScale = (std::max)(matrixScale, std::abs(coefficients[row][column]));
            }
            augmented[row][kParameterCount] = rightHandSide[row];
        }
        if (!std::isfinite(matrixScale) || matrixScale <= 0.0) {
            return false;
        }

        const double pivotTolerance = matrixScale * kPivotRelativeTolerance;
        for (int pivotColumn = 0; pivotColumn < kParameterCount; ++pivotColumn) {
            int pivotRow = pivotColumn;
            double pivotMagnitude = std::abs(augmented[pivotRow][pivotColumn]);
            for (int row = pivotColumn + 1; row < kParameterCount; ++row) {
                const double candidateMagnitude = std::abs(augmented[row][pivotColumn]);
                if (candidateMagnitude > pivotMagnitude) {
                    pivotRow = row;
                    pivotMagnitude = candidateMagnitude;
                }
            }
            if (!std::isfinite(pivotMagnitude) || pivotMagnitude <= pivotTolerance) {
                return false;
            }

            if (pivotRow != pivotColumn) {
                for (int column = 0; column <= kParameterCount; ++column) {
                    const double temporary = augmented[pivotColumn][column];
                    augmented[pivotColumn][column] = augmented[pivotRow][column];
                    augmented[pivotRow][column] = temporary;
                }
            }

            for (int row = pivotColumn + 1; row < kParameterCount; ++row) {
                const double factor = augmented[row][pivotColumn]
                    / augmented[pivotColumn][pivotColumn];
                for (int column = pivotColumn; column <= kParameterCount; ++column) {
                    augmented[row][column] -= factor * augmented[pivotColumn][column];
                }
            }
        }

        for (int row = kParameterCount - 1; row >= 0; --row) {
            double value = augmented[row][kParameterCount];
            for (int column = row + 1; column < kParameterCount; ++column) {
                value -= augmented[row][column] * solution[column];
            }
            solution[row] = value / augmented[row][row];
            if (!std::isfinite(solution[row])) {
                return false;
            }
        }
        return true;
    }

    // Rejects NaN and infinite input or result coordinates.
    bool isFinitePoint(const CanvasPoint& point)
    {
        return std::isfinite(point.x) && std::isfinite(point.y);
    }
}

CircleFitResult::CircleFitResult()
: success(false)
, center()
, radius(0.0)
, error(CircleFitError::NumericalFailure)
{
}

CircleFitResult CircleFitter::fit(const std::vector<CanvasPoint>& points) const
{
    // Center and normalize first so the normal equations remain well scaled.
    if (points.size() < static_cast<std::size_t>(kParameterCount)) {
        return failure(CircleFitError::TooFewPoints);
    }

    const double pointCount = static_cast<double>(points.size());
    CanvasPoint centroid = { 0.0, 0.0 };
    for (const CanvasPoint& point : points) {
        if (!isFinitePoint(point)) {
            return failure(CircleFitError::NonFiniteInput);
        }
        centroid.x += point.x / pointCount;
        centroid.y += point.y / pointCount;
    }
    if (!isFinitePoint(centroid)) {
        return failure(CircleFitError::NonFiniteInput);
    }

    double coordinateScale = 0.0;
    for (const CanvasPoint& point : points) {
        const double distanceFromCentroid = std::hypot(
            point.x - centroid.x, point.y - centroid.y);
        if (!std::isfinite(distanceFromCentroid)) {
            return failure(CircleFitError::NonFiniteInput);
        }
        coordinateScale = (std::max)(coordinateScale, distanceFromCentroid);
    }
    if (coordinateScale <= 0.0) {
        return failure(CircleFitError::DegeneratePoints);
    }

    std::vector<CanvasPoint> normalizedPoints;
    normalizedPoints.reserve(points.size());
    double sumXX = 0.0;
    double sumXY = 0.0;
    double sumYY = 0.0;
    double sumX = 0.0;
    double sumY = 0.0;
    double sumXQ = 0.0;
    double sumYQ = 0.0;
    double sumQ = 0.0;

    for (const CanvasPoint& point : points) {
        const double x = (point.x - centroid.x) / coordinateScale;
        const double y = (point.y - centroid.y) / coordinateScale;
        const double squaredDistance = x * x + y * y;
        if (!std::isfinite(x) || !std::isfinite(y)
            || !std::isfinite(squaredDistance)) {
            return failure(CircleFitError::NumericalFailure);
        }

        normalizedPoints.push_back(CanvasPoint{ x, y });
        sumXX += x * x;
        sumXY += x * y;
        sumYY += y * y;
        sumX += x;
        sumY += y;
        sumXQ += x * squaredDistance;
        sumYQ += y * squaredDistance;
        sumQ += squaredDistance;
    }

    const double covarianceTrace = sumXX + sumYY;
    const double eigenvalueDifference = std::hypot(sumXX - sumYY, 2.0 * sumXY);
    const double largestVariance = (covarianceTrace + eigenvalueDifference) / 2.0;
    const double smallestVariance = (covarianceTrace - eigenvalueDifference) / 2.0;
    if (!std::isfinite(largestVariance) || !std::isfinite(smallestVariance)
        || largestVariance <= 0.0
        || smallestVariance <= largestVariance * kMinimumVarianceRatio) {
        return failure(CircleFitError::DegeneratePoints);
    }

    const double algebraicCoefficients[kParameterCount][kParameterCount] = {
        { sumXX, sumXY, sumX },
        { sumXY, sumYY, sumY },
        { sumX, sumY, pointCount }
    };
    const double algebraicRightHandSide[kParameterCount] = {
        -sumXQ, -sumYQ, -sumQ
    };
    double algebraicParameters[kParameterCount] = { 0.0, 0.0, 0.0 };
    if (!solveThreeByThreeSystem(
            algebraicCoefficients, algebraicRightHandSide, algebraicParameters)) {
        return failure(CircleFitError::SingularSystem);
    }

    double centerX = -algebraicParameters[0] / 2.0;
    double centerY = -algebraicParameters[1] / 2.0;
    const double initialRadiusSquared = centerX * centerX + centerY * centerY
        - algebraicParameters[2];
    if (!std::isfinite(initialRadiusSquared) || initialRadiusSquared <= 0.0) {
        return failure(CircleFitError::InvalidRadius);
    }
    double radius = std::sqrt(initialRadiusSquared);

    for (int iteration = 0; iteration < kMaximumGaussNewtonIterations; ++iteration) {
        double normalCoefficients[kParameterCount][kParameterCount] = {};
        double normalRightHandSide[kParameterCount] = { 0.0, 0.0, 0.0 };

        for (const CanvasPoint& point : normalizedPoints) {
            const double offsetX = centerX - point.x;
            const double offsetY = centerY - point.y;
            const double distance = std::hypot(offsetX, offsetY);
            if (!std::isfinite(distance)) {
                return failure(CircleFitError::NumericalFailure);
            }

            const double derivativeX = distance > kZeroDistanceTolerance
                ? offsetX / distance : 0.0;
            const double derivativeY = distance > kZeroDistanceTolerance
                ? offsetY / distance : 0.0;
            const double residual = distance - radius;
            const double jacobian[kParameterCount] = {
                derivativeX, derivativeY, -1.0
            };

            for (int row = 0; row < kParameterCount; ++row) {
                normalRightHandSide[row] -= jacobian[row] * residual;
                for (int column = 0; column < kParameterCount; ++column) {
                    normalCoefficients[row][column] += jacobian[row] * jacobian[column];
                }
            }
        }

        double update[kParameterCount] = { 0.0, 0.0, 0.0 };
        if (!solveThreeByThreeSystem(
                normalCoefficients, normalRightHandSide, update)) {
            return failure(CircleFitError::SingularSystem);
        }

        centerX += update[0];
        centerY += update[1];
        radius += update[2];
        if (!std::isfinite(centerX) || !std::isfinite(centerY)
            || !std::isfinite(radius) || radius <= 0.0) {
            return failure(CircleFitError::InvalidRadius);
        }

        const double updateMagnitude = std::hypot(
            std::hypot(update[0], update[1]), update[2]);
        if (!std::isfinite(updateMagnitude)) {
            return failure(CircleFitError::NumericalFailure);
        }
        if (updateMagnitude <= kGaussNewtonUpdateTolerance * (1.0 + radius)) {
            break;
        }
    }

    const double fittedRadius = radius * coordinateScale;
    const double fittedRadiusSquared = fittedRadius * fittedRadius;
    const CanvasPoint fittedCenter = {
        centroid.x + centerX * coordinateScale,
        centroid.y + centerY * coordinateScale
    };
    if (!isFinitePoint(fittedCenter) || !std::isfinite(fittedRadiusSquared)
        || fittedRadiusSquared <= 0.0) {
        return failure(CircleFitError::InvalidRadius);
    }

    CircleFitResult result;
    result.success = true;
    result.center = fittedCenter;
    result.radius = fittedRadius;
    result.error = CircleFitError::None;
    return result;
}
