#include "FitCanvas.h"
#include "CircleFitterSelfTest.h"
#include "GridConstants.h"
#include <cstring>

//! Runs self-tests before GLUT initialization when --selftest is supplied.
int main(int argc, char** argv)
{
    if (argc > 1 && std::strcmp(argv[1], "--selftest") == 0) {
        return RunCircleFitterSelfTests();
    }

    glutInit(&argc, argv);
    FitCanvas* canvas = new FitCanvas();
    canvas->create(GridConstants::kInitialWindowWidth,
                   GridConstants::kInitialWindowHeight,
                   "Problem 2 - Best-Fit Circle");
    glutMainLoop();
    return 0;
}
