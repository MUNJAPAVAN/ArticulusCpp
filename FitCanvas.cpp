#include "FitCanvas.h"
#include "GeometryUtils.h"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>

namespace
{
    const GLfloat kFitCircleLineWidth = 2.5f;
    const GLubyte kFitCircleRed = 0;
    const GLubyte kFitCircleGreen = 220;
    const GLubyte kFitCircleBlue = 0;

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
        GLfloat previousLineWidth = 0.0f;
        glGetFloatv(GL_LINE_WIDTH, &previousLineWidth);
        glLineWidth(kFitCircleLineWidth);
        drawCircle(_fitResult.center.x, _fitResult.center.y, _fitResult.radius,
                   kFitCircleRed, kFitCircleGreen, kFitCircleBlue);
        glLineWidth(previousLineWidth);
    }

    for (const GridPoint& point : _gridModel.points()) {
        const CanvasPoint pixel = _coordinateMapper.gridToCanvas(
            point.row, point.col, _width, _height);
        const GLubyte color = point.selected
            ? GridConstants::kSelectedPointBlue
            : GridConstants::kUnselectedPointGray;
        drawPoint(static_cast<GLint>(std::lround(pixel.x)),
                  static_cast<GLint>(std::lround(pixel.y)),
                  color, color, color);
    }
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
    case 27:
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
    double nearestDistance = (std::numeric_limits<double>::max)();
    int nearestRow = -1;
    int nearestColumn = -1;

    for (const GridPoint& point : _gridModel.points()) {
        const CanvasPoint pixel = _coordinateMapper.gridToCanvas(
            point.row, point.col, _width, _height);
        const double distance = GeometryUtils::euclideanDistance(
            x, y, pixel.x, pixel.y);
        if (distance < nearestDistance) {
            nearestDistance = distance;
            nearestRow = point.row;
            nearestColumn = point.col;
        }
    }

    if (nearestRow < 0 || nearestDistance > selectionThreshold) {
        return;
    }

    const bool newSelection = !_gridModel.pointAt(nearestRow, nearestColumn).selected;
    _gridModel.setSelected(nearestRow, nearestColumn, newSelection);
    _hasFittedCircle = false;
    refresh();
}

void FitCanvas::fitSelectedPoints()
{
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
