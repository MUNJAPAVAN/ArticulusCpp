
#include "MyCanvas.h"
#include "CanvasConstants.h"
#include "GeometryUtils.h"
#include <cstdlib>

namespace
{
    // Problem 1 outline colors and widths.
    const GLfloat kThinCircleLineWidth = 1.3f;
    const GLfloat kThickCircleLineWidth = 3.0f;
    const GLubyte kCircleBlue[3] = { 0, 0, 255 };
    const GLubyte kCircleRed[3] = { 255, 0, 0 };
}

MyCanvas::MyCanvas()
: _isDragging(false)
, _hasOriginalCircle(false)
, _hasInnerOuterCircles(false)
, _circleCenter()
, _previewRadius(0.0)
, _circleRadius(0.0)
, _innerRadius(0.0)
, _outerRadius(0.0)
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();
    drawGrid(_gridModel, _coordinateMapper);

    if (_isDragging) {
        if (GeometryUtils::isDrawableCircleRadius(_previewRadius)) {
            drawCircleWithLineWidth(_circleCenter.x, _circleCenter.y, _previewRadius,
                                    kCircleBlue[0], kCircleBlue[1], kCircleBlue[2],
                                    kThinCircleLineWidth);
        }
    } else if (_hasOriginalCircle) {
        drawCircleWithLineWidth(_circleCenter.x, _circleCenter.y, _circleRadius,
                                kCircleBlue[0], kCircleBlue[1], kCircleBlue[2],
                                kThickCircleLineWidth);
        if (_hasInnerOuterCircles) {
            drawCircleWithLineWidth(_circleCenter.x, _circleCenter.y, _innerRadius,
                                    kCircleRed[0], kCircleRed[1], kCircleRed[2],
                                    kThinCircleLineWidth);
            drawCircleWithLineWidth(_circleCenter.x, _circleCenter.y, _outerRadius,
                                    kCircleRed[0], kCircleRed[1], kCircleRed[2],
                                    kThinCircleLineWidth);
        }
    }

    swapBuffers();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (_isDragging) {
        _previewRadius = GeometryUtils::euclideanDistance(
            _circleCenter.x, _circleCenter.y,
            static_cast<double>(x), static_cast<double>(y));
        refresh();
    }
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON) {
        return;
    }

    if (state == GLUT_DOWN) {
        // A new press replaces all prior circle and selection state.
        _circleCenter = CanvasPoint{
            static_cast<double>(x), static_cast<double>(y)
        };
        _isDragging = true;
        _hasOriginalCircle = false;
        _hasInnerOuterCircles = false;
        _previewRadius = 0.0;
        _circleRadius = 0.0;
        _innerRadius = 0.0;
        _outerRadius = 0.0;
        _gridModel.reset();
    } else if (state == GLUT_UP && _isDragging) {
        _isDragging = false;
        _previewRadius = 0.0;
        _circleRadius = GeometryUtils::euclideanDistance(
            _circleCenter.x, _circleCenter.y,
            static_cast<double>(x), static_cast<double>(y));

        const CircleRasterizationResult result = _circleRasterizer.rasterize(
            _gridModel, _coordinateMapper, _circleCenter, _circleRadius,
            _width, _height);
        _hasOriginalCircle = GeometryUtils::isDrawableCircleRadius(_circleRadius);
        _hasInnerOuterCircles = result.hasSelectedPoints();
        for (const GridPoint& point : result.selectedPoints) {
            _gridModel.setSelected(point.row, point.col, true);
        }
        if (_hasInnerOuterCircles) {
            _innerRadius = result.innerRadius;
            _outerRadius = result.outerRadius;
        }
    } else {
        return;
    }

    refresh();
}

void MyCanvas::onKeyboard(unsigned char key, int, int)
{
    if (key == CanvasConstants::kEscapeKeyCode) {
        std::exit(0);
    }
    refresh();
}
