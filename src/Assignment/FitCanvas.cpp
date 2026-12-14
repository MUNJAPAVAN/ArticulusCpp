#include "FitCanvas.h"
#include "CanvasConstants.h"
#include "GeometryUtils.h"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

namespace
{
    // Visual style for a successful best-fit circle.
    const GLfloat kFitCircleLineWidth = 2.5f;
    const GLubyte kFitCircleRed = 0;
    const GLubyte kFitCircleGreen = 220;
    const GLubyte kFitCircleBlue = 0;

    // Converts fit error codes into short messages for the console.
    const char* fitErrorMessage(CircleFitError error)
    {
        switch (error) {
        case CircleFitError::TooFewPoints:
            return "select at least three points";
        case CircleFitError::NonFiniteInput:
            return "point coordinates are not finite";
        case CircleFitError::DegeneratePoints:
            return "selected points are degenerate";
        case CircleFitError::SingularSystem:
            return "circle fit is numerically singular";
        case CircleFitError::InvalidRadius:
            return "circle fit produced an invalid radius";
        case CircleFitError::NumericalFailure:
            return "circle fit failed numerically";
        case CircleFitError::None:
        default:
            return "circle fit failed";
        }
    }
}

FitCanvas::FitCanvas()
: _fitResult()
, _pressPosition()
, _leftButtonDown(false)
, _clickCandidate(false)
, _hasFittedCircle(false)
{
}

FitCanvas::~FitCanvas()
{
}

void FitCanvas::display()
{
    clear();
    if (_hasFittedCircle) {
        drawCircleWithLineWidth(
            _fitResult.center.x, _fitResult.center.y, _fitResult.radius,
            kFitCircleRed, kFitCircleGreen, kFitCircleBlue, kFitCircleLineWidth);
    }

    // Draw the points last so the fitted outline never hides a selected point.
    drawGrid(_gridModel, _coordinateMapper);
    swapBuffers();
}

void FitCanvas::onMouseMotion(int x, int y)
{
    if (_leftButtonDown && _clickCandidate) {
        const double movement = GeometryUtils::euclideanDistance(
            _pressPosition.x, _pressPosition.y,
            static_cast<double>(x), static_cast<double>(y));
        if (movement > GridConstants::kClickMovementTolerancePixels) {
            _clickCandidate = false;
        }
    }
}

void FitCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON) {
        return;
    }

    if (state == GLUT_DOWN) {
        _pressPosition = CanvasPoint{
            static_cast<double>(x), static_cast<double>(y)
        };
        _leftButtonDown = true;
        _clickCandidate = true;
    } else if (state == GLUT_UP && _leftButtonDown) {
        const double releaseMovement = GeometryUtils::euclideanDistance(
            _pressPosition.x, _pressPosition.y,
            static_cast<double>(x), static_cast<double>(y));
        const bool isCleanClick = _clickCandidate
            && releaseMovement <= GridConstants::kClickMovementTolerancePixels;
        _leftButtonDown = false;
        _clickCandidate = false;
        if (isCleanClick) {
            toggleNearestPoint(_pressPosition.x, _pressPosition.y);
        }
        refresh();
    }
}

void FitCanvas::onKeyboard(unsigned char key, int, int)
{
    switch (key) {
    case 'g':
    case 'G':
        fitSelectedPoints();
        break;
    case 'c':
    case 'C':
        _gridModel.reset();
        _hasFittedCircle = false;
        _leftButtonDown = false;
        _clickCandidate = false;
        std::cout << "Selection and fitted circle cleared." << std::endl;
        refresh();
        break;
    case CanvasConstants::kEscapeKeyCode:
        std::exit(0);
        break;
    default:
        break;
    }
}

void FitCanvas::toggleNearestPoint(double x, double y)
{
    const double spacing = _coordinateMapper.gridSpacing(_width, _height);
    if (!std::isfinite(spacing) || spacing <= 0.0) {
        return;
    }
    const double selectionThreshold = spacing
        * GridConstants::kGridClickThresholdSpacingFraction;
    int nearestRow = -1;
    int nearestColumn = -1;
    double nearestDistance = 0.0;
    if (!_coordinateMapper.nearestGridPoint(
            x, y, _width, _height, nearestRow, nearestColumn, nearestDistance)
        || nearestDistance > selectionThreshold) {
        return;
    }

    _gridModel.toggleSelected(nearestRow, nearestColumn);
    _hasFittedCircle = false;
    refresh();
}

void FitCanvas::fitSelectedPoints()
{
    // Fit in canvas pixels so the result aligns with the rendered grid.
    std::vector<CanvasPoint> selectedPoints;
    selectedPoints.reserve(GridConstants::kGridPointCount);
    for (const GridPoint& point : _gridModel.points()) {
        if (point.selected) {
            selectedPoints.push_back(_coordinateMapper.gridToCanvas(
                point.row, point.col, _width, _height));
        }
    }

    _fitResult = _circleFitter.fit(selectedPoints);
    _hasFittedCircle = _fitResult.success;
    if (!_fitResult.success) {
        std::cout << "Circle fit failed: "
                  << fitErrorMessage(_fitResult.error) << "." << std::endl;
    } else {
        std::cout << "Circle fit succeeded: center=("
                  << _fitResult.center.x << ", " << _fitResult.center.y
                  << "), radius=" << _fitResult.radius << std::endl;
    }
    refresh();
}
