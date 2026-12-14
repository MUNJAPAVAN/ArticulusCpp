#include "CircleFitterSelfTest.h"
#include "CircleFitter.h"
#include "CoordinateMapper.h"
#include "GridModel.h"
#include <cmath>
#include <iostream>
#include <vector>

namespace
{
    // Tolerances for exact and deliberately noisy synthetic circle fixtures.
    const double kExactFitTolerance = 1e-8;
    const double kNoisyFitTolerance = 0.005;
    const int kNoisyPointCount = 8;

    //! Compares a value to an expected result within an absolute tolerance.
    bool isNear(double value, double expected, double tolerance)
    {
        return std::abs(value - expected) <= tolerance;
    }

    //! Prints one self-test result and increments the failure count on failure.
    void reportTest(const char* name, bool passed, int& failureCount)
    {
        std::cout << (passed ? "PASS: " : "FAIL: ") << name << std::endl;
        if (!passed) {
            ++failureCount;
        }
    }
}

//! Runs the documented fit edge cases and verifies all grid toggle/mapping results.
int RunCircleFitterSelfTests()
{
    CircleFitter fitter;
    int failureCount = 0;

    const std::vector<CanvasPoint> exactCirclePoints = {
        { 8.0, -2.0 },
        { 3.0, 3.0 },
        { -2.0, -2.0 }
    };
    const CircleFitResult exactResult = fitter.fit(exactCirclePoints);
    reportTest("three points on a known circle",
        exactResult.success
        && isNear(exactResult.center.x, 3.0, kExactFitTolerance)
        && isNear(exactResult.center.y, -2.0, kExactFitTolerance)
        && isNear(exactResult.radius, 5.0, kExactFitTolerance),
        failureCount);

    const double kPi = std::acos(-1.0);
    const double kNoisyRadialOffsets[kNoisyPointCount] = {
        0.0002, -0.0001, 0.00015, -0.0002,
        0.0001, -0.00015, 0.00005, -0.00005
    };
    std::vector<CanvasPoint> noisyCirclePoints;
    for (int index = 0; index < kNoisyPointCount; ++index) {
        const double angle = 2.0 * kPi * index / kNoisyPointCount;
        const double noisyRadius = 6.75 + kNoisyRadialOffsets[index];
        noisyCirclePoints.push_back(CanvasPoint{
            12.5 + noisyRadius * std::cos(angle),
            -8.25 + noisyRadius * std::sin(angle)
        });
    }
    const CircleFitResult noisyResult = fitter.fit(noisyCirclePoints);
    reportTest("eight points on a circle with tiny noise",
        noisyResult.success
        && isNear(noisyResult.center.x, 12.5, kNoisyFitTolerance)
        && isNear(noisyResult.center.y, -8.25, kNoisyFitTolerance)
        && isNear(noisyResult.radius, 6.75, kNoisyFitTolerance),
        failureCount);

    const std::vector<CanvasPoint> collinearPoints = {
        { 0.0, 3.0 }, { 1.0, 5.0 }, { 2.0, 7.0 }, { 3.0, 9.0 }
    };
    reportTest("collinear points are rejected",
        !fitter.fit(collinearPoints).success, failureCount);

    const std::vector<CanvasPoint> nearlyCollinearPoints = {
        { 0.0, 0.0 }, { 1.0, 1e-8 }, { 2.0, 0.0 }, { 3.0, -1e-8 }
    };
    reportTest("nearly collinear points are rejected",
        !fitter.fit(nearlyCollinearPoints).success, failureCount);

    const std::vector<CanvasPoint> repeatedPoints = {
        { 12.0, -4.0 }, { 12.0, -4.0 }, { 12.0, -4.0 }, { 12.0, -4.0 }
    };
    reportTest("repeated points are rejected",
        !fitter.fit(repeatedPoints).success, failureCount);

    const std::vector<CanvasPoint> tooFewPoints = {
        { 0.0, 0.0 }, { 1.0, 0.0 }
    };
    reportTest("fewer than three points are rejected",
        !fitter.fit(tooFewPoints).success, failureCount);

    GridModel gridModel;
    bool allGridPointsToggleCorrectly = true;
    for (int row = 0; row < GridConstants::kGridRows; ++row) {
        for (int column = 0; column < GridConstants::kGridColumns; ++column) {
            if (gridModel.pointAt(row, column).selected
                || !gridModel.toggleSelected(row, column)
                || !gridModel.pointAt(row, column).selected
                || !gridModel.toggleSelected(row, column)
                || gridModel.pointAt(row, column).selected) {
                allGridPointsToggleCorrectly = false;
                break;
            }
        }
        if (!allGridPointsToggleCorrectly) {
            break;
        }
    }
    reportTest("all 400 grid points toggle selected and back to gray",
        allGridPointsToggleCorrectly, failureCount);

    CoordinateMapper mapper;
    const double windowWidth = GridConstants::kInitialWindowWidth;
    const double windowHeight = GridConstants::kInitialWindowHeight;
    bool allNearestGridLookupsCorrect = true;
    for (int row = 0; row < GridConstants::kGridRows; ++row) {
        for (int column = 0; column < GridConstants::kGridColumns; ++column) {
            const CanvasPoint pixel = mapper.gridToCanvas(
                row, column, windowWidth, windowHeight);
            int nearestRow = -1;
            int nearestColumn = -1;
            double nearestDistance = 0.0;
            if (!mapper.nearestGridPoint(
                    pixel.x, pixel.y, windowWidth, windowHeight,
                    nearestRow, nearestColumn, nearestDistance)
                || nearestRow != row || nearestColumn != column
                || nearestDistance != 0.0) {
                allNearestGridLookupsCorrect = false;
                break;
            }
        }
        if (!allNearestGridLookupsCorrect) {
            break;
        }
    }
    reportTest("nearest-grid lookup returns every point's row and column",
        allNearestGridLookupsCorrect, failureCount);

    if (failureCount == 0) {
        std::cout << "All Problem 2 self-tests passed." << std::endl;
    } else {
        std::cout << "Problem 2 self-tests failed: "
                  << failureCount << std::endl;
    }
    return failureCount == 0 ? 0 : 1;
}
