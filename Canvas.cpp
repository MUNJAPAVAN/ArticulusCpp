
#include "Canvas.h"
#include "CanvasConstants.h"
#include "CoordinateMapper.h"
#include "GridConstants.h"
#include "GridModel.h"
#include <cmath>

std::unique_ptr<Canvas> Canvas::_instance;

namespace
{
    // Forwards the GLUT display event to the active canvas.
    void displayCallback()
    {
        Canvas::GetInstance().display();
    }

    // Forwards the current window size to the active canvas.
    void reshapeCallback(int width, int height)
    {
        Canvas::GetInstance().reshape(width, height);
    }

    // Forwards mouse-button input to the active canvas.
    void mouseButtonCallback(int button, int state, int x, int y)
    {
        Canvas::GetInstance().onMouseButton(button, state, x, y);
    }

    // Forwards keyboard input to the active canvas.
    void keyboardCallback(unsigned char key, int x, int y)
    {
        Canvas::GetInstance().onKeyboard(key, x, y);
    }

    // Forwards active mouse motion to the active canvas.
    void mouseMotionCallback(int x, int y)
    {
        Canvas::GetInstance().onMouseMotion(x, y);
    }
}

Canvas::Canvas()
: _width(0)
, _height(0)
{
}

Canvas::~Canvas()
{
}

void Canvas::clear()
{
    glClear(GL_COLOR_BUFFER_BIT);
}

void Canvas::swapBuffers()
{
    glutSwapBuffers();
}

void Canvas::drawGrid(
    const GridModel& gridModel, const CoordinateMapper& coordinateMapper)
{
    for (const GridPoint& point : gridModel.points()) {
        const CanvasPoint pixel = coordinateMapper.gridToCanvas(
            point.row, point.col, _width, _height);
        const GLubyte red = point.selected
            ? GridConstants::kSelectedPointRed
            : GridConstants::kUnselectedPointGray;
        const GLubyte green = point.selected
            ? GridConstants::kSelectedPointGreen
            : GridConstants::kUnselectedPointGray;
        const GLubyte blue = point.selected
            ? GridConstants::kSelectedPointBlue
            : GridConstants::kUnselectedPointGray;
        drawPoint(static_cast<GLint>(std::lround(pixel.x)),
                  static_cast<GLint>(std::lround(pixel.y)),
                  red, green, blue);
    }
}

void Canvas::drawPoint(GLint cx, GLint cy, GLubyte red, GLubyte green, GLubyte blue)
{
    cy = _height - cy;
    glColor3ub(red, green, blue);
    glBegin(GL_POINTS);
    const GLfloat pixelCenterOffset =
        static_cast<GLfloat>(CanvasConstants::kPixelCenterOffset);
    glVertex2f(cx + pixelCenterOffset, cy + pixelCenterOffset);
    glEnd();
}

void Canvas::drawCircle(
    GLdouble cx, GLdouble cy, GLdouble radius,
    GLubyte red, GLubyte green, GLubyte blue)
{
    static const GLdouble kPi = std::atan2(0.0, -1.0);
    static const GLdouble kDeltaAngle =
        2.0 * kPi / CanvasConstants::kCircleSegmentCount;
    cy = _height - cy;
    glColor3ub(red, green, blue);
    glBegin(GL_LINE_LOOP);
    GLdouble angle = 0.0;
    for (int i = 0; i < CanvasConstants::kCircleSegmentCount; ++i, angle += kDeltaAngle) {
        glVertex2d(cx + CanvasConstants::kPixelCenterOffset
                       + radius * std::cos(angle),
                   cy + CanvasConstants::kPixelCenterOffset
                       + radius * std::sin(angle));
    }
    glEnd();
}

void Canvas::drawCircleWithLineWidth(
    GLdouble cx, GLdouble cy, GLdouble radius,
    GLubyte red, GLubyte green, GLubyte blue, GLfloat lineWidth)
{
    GLfloat previousLineWidth = 0.0f;
    glGetFloatv(GL_LINE_WIDTH, &previousLineWidth);
    glLineWidth(lineWidth);
    drawCircle(cx, cy, radius, red, green, blue);
    glLineWidth(previousLineWidth);
}

void Canvas::refresh()
{
    glutPostRedisplay();
}

void Canvas::reshape(GLuint width, GLuint height)
{
    _width = width;
    _height = height;
    glViewport(0, 0, _width, _height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, _width, 0, _height);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void Canvas::onMouseMotion(int, int)
{
}

Canvas& Canvas::GetInstance()
{
    return *_instance.get();
}

void Canvas::SetInstance(Canvas* instance)
{
    _instance.reset(instance);
}

void Canvas::create(GLuint width, GLuint height, const std::string& title)
{
    const GLfloat whiteChannel =
        static_cast<GLfloat>(CanvasConstants::kWhiteBackgroundChannel);
    _width = width;
    _height = height;
    glutInitWindowSize(_width, _height);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE);
    glutCreateWindow(title.c_str());
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glClearColor(whiteChannel, whiteChannel, whiteChannel, whiteChannel);
    glEnable(GL_POINT_SMOOTH);
    glPointSize(static_cast<GLfloat>(GridConstants::kGridPointSizePixels));
    glEnable(GL_LINE_SMOOTH);
    glLineWidth(static_cast<GLfloat>(CanvasConstants::kInitialLineWidth));
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glutDisplayFunc(displayCallback);
    glutReshapeFunc(reshapeCallback);
    glutKeyboardFunc(keyboardCallback);
    glutMouseFunc(mouseButtonCallback);
    glutMotionFunc(mouseMotionCallback);
    Canvas::SetInstance(this);
}
