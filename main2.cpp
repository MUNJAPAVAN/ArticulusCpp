#include "FitCanvas.h"
#include "CircleFitterSelfTest.h"
#include <cstring>

int main(int argc, char** argv)
{
    if (argc > 1 && std::strcmp(argv[1], "--selftest") == 0) {
        return RunCircleFitterSelfTests();
    }

    glutInit(&argc, argv);
    FitCanvas* canvas = new FitCanvas();
    canvas->create(400, 400, "Problem 2 - Best-Fit Circle");
    glutMainLoop();
    return 0;
}
