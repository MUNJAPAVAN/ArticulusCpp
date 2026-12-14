
#include "MyCanvas.h"
#include "GeometryUtils.h"
#include <iostream>
#include <cmath>

namespace
{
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
    for (const GridPoint& point : _gridModel.points()) {
        const CanvasPoint canvasPoint = _coordinateMapper.gridToCanvas(
            point.row, point.col, _width, _height);
        const GLubyte red = point.selected ? GridConstants::kSelectedPointRed
                                           : GridConstants::kUnselectedPointGray;
        const GLubyte green = point.selected ? GridConstants::kSelectedPointGreen
                                             : GridConstants::kUnselectedPointGray;
        const GLubyte blue = point.selected ? GridConstants::kSelectedPointBlue
                                            : GridConstants::kUnselectedPointGray;
        drawPoint(static_cast<GLint>(std::lround(canvasPoint.x)),
                  static_cast<GLint>(std::lround(canvasPoint.y)),
                  red, green, blue);
    }

    if (_isDragging) {
        if (GeometryUtils::isDrawableCircleRadius(_previewRadius)) {
            drawCircleWithLineWidth(_circleCenter, _previewRadius,
                                    kCircleBlue[0], kCircleBlue[1], kCircleBlue[2],
                                    kThinCircleLineWidth);
        }
    } else if (_hasOriginalCircle) {
        drawCircleWithLineWidth(_circleCenter, _circleRadius,
                                kCircleBlue[0], kCircleBlue[1], kCircleBlue[2],
                                kThickCircleLineWidth);
        if (_hasInnerOuterCircles) {
            drawCircleWithLineWidth(_circleCenter, _innerRadius,
                                    kCircleRed[0], kCircleRed[1], kCircleRed[2],
                                    kThinCircleLineWidth);
            drawCircleWithLineWidth(_circleCenter, _outerRadius,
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

void MyCanvas::drawCircleWithLineWidth(
    const CanvasPoint& center, double radius,
    GLubyte red, GLubyte green, GLubyte blue, GLfloat lineWidth)
{
    GLfloat previousLineWidth = 0.0f;
    glGetFloatv(GL_LINE_WIDTH, &previousLineWidth);
    glLineWidth(lineWidth);
    drawCircle(center.x, center.y, radius, red, green, blue);
    glLineWidth(previousLineWidth);
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    // Process keyboard events.
    std::cout << "Canvas::onKeyboard: '" << key << "', " << x << ", " << y << std::endl;
    switch (key) {
    case 27: // ESC
        exit(0);
        break;
    default:
        break;
    }
    refresh();
}
