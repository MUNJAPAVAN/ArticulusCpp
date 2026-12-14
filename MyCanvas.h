#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "CircleRasterizer.h"
#include "CoordinateMapper.h"
#include "GridModel.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseMotion(int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;

private:
    void drawCircleWithLineWidth(const CanvasPoint& center, double radius,
                                 GLubyte red, GLubyte green, GLubyte blue,
                                 GLfloat lineWidth);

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
