#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "CircleRasterizer.h"
#include "CoordinateMapper.h"
#include "GridModel.h"

//! Problem 1 input state and rendering for circle rasterization.
class MyCanvas : public Canvas
{
public:
    //! Creates an unselected grid and empty circle state.
    MyCanvas();
    virtual ~MyCanvas();
    //! Draws the gray grid, preview or final circles, and selected cells.
    void display() override;
    //! Exits on Escape.
    void onKeyboard(unsigned char key, int x, int y) override;
    //! Updates the temporary radius while the left button is held.
    void onMouseMotion(int x, int y) override;
    //! Starts a new circle on press and rasterizes it on release.
    void onMouseButton(int button, int state, int x, int y) override;

private:
    bool _isDragging;
    bool _hasOriginalCircle;
    bool _hasInnerOuterCircles;
    CanvasPoint _circleCenter;
    double _previewRadius;
    double _circleRadius;
    double _innerRadius;
    double _outerRadius;
    GridModel _gridModel;
    CoordinateMapper _coordinateMapper;
    CircleRasterizer _circleRasterizer;
};

#endif // MyCanvas_h
