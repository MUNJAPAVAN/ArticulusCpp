
#include "MyCanvas.h"
#include <iostream>
#include <cmath>

MyCanvas::MyCanvas()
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
    swapBuffers();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    int row = 0;
    int column = 0;
    if (_coordinateMapper.canvasToGrid(x, y, _width, _height, row, column)) {
        _gridModel.selectPoint(row, column);
    } else {
        _gridModel.reset();
    }
    refresh();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    // Process mouse button events.
    switch (button) {
    case GLUT_LEFT_BUTTON:
        std::cout << "Canvas::onMouseButton: " << state << ", " << x << ", " << y << std::endl;
        break;
    default:
        break;
    }
    refresh();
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
