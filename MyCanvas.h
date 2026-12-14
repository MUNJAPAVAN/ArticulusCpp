#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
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
    GridModel _gridModel;
    CoordinateMapper _coordinateMapper;
};

#endif // MyCanvas_h
