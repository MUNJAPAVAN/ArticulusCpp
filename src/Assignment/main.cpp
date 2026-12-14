#include "MyCanvas.h"
#include "GridConstants.h"

//! Starts the Problem 1 GLUT canvas and transfers its lifetime to Canvas.
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    MyCanvas* canvas = new MyCanvas();
    canvas->create(GridConstants::kInitialWindowWidth,
                   GridConstants::kInitialWindowHeight,
                   "C++ Coding Challenge");
    glutMainLoop();
    return 0;
}
