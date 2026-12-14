#ifndef FitCanvas_h
#define FitCanvas_h

#include "Canvas.h"
#include "CircleFitter.h"
#include "CoordinateMapper.h"
#include "GridModel.h"

//! Problem 2 input state and rendering for selected points and best-fit circles.
class FitCanvas : public Canvas
{
public:
    //! Creates an empty point selection and no fitted circle.
    FitCanvas();
    virtual ~FitCanvas();

    //! Draws the fitted circle beneath all 400 grid points.
    void display() override;
    //! Fits on G, clears on C, and exits on Escape.
    void onKeyboard(unsigned char key, int x, int y) override;
    //! Cancels a click candidate if pointer movement becomes a drag.
    void onMouseMotion(int x, int y) override;
    //! Records a clean left click and toggles its nearest grid point on release.
    void onMouseButton(int button, int state, int x, int y) override;

private:
    //! Toggles a nearby point only when it is within the spacing-based threshold.
    void toggleNearestPoint(double x, double y);
    //! Fits the pixel positions of selected points and reports failures.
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
