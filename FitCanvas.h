#ifndef FitCanvas_h
#define FitCanvas_h

#include "Canvas.h"
#include "CircleFitter.h"
#include "CoordinateMapper.h"
#include "GridModel.h"

class FitCanvas : public Canvas
{
public:
    FitCanvas();
    virtual ~FitCanvas();

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseMotion(int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;

private:
    void toggleNearestPoint(double x, double y);
    void fitSelectedPoints();

    GridModel _gridModel;
    CoordinateMapper _coordinateMapper;
    CircleFitter _circleFitter;
    CircleFitResult _fitResult;
    CanvasPoint _pressPosition;
    bool _leftButtonDown;
    bool _clickCandidate;
    bool _hasFittedCircle;
};

#endif // FitCanvas_h
