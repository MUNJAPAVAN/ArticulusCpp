#ifndef CoordinateMapper_h
#define CoordinateMapper_h

struct CanvasPoint
{
    double x;
    double y;
};

class CoordinateMapper
{
public:
    // Window dimensions are supplied for every conversion so resizing cannot leave
    // the mapper using stale geometry. Canvas y coordinates increase downward.
    CanvasPoint gridToCanvas(int row, int column,
                             double windowWidth, double windowHeight) const;
    double gridSpacing(double windowWidth, double windowHeight) const;
    bool nearestGridPoint(double x, double y, double windowWidth, double windowHeight,
                          int& row, int& column, double& distance) const;
    bool canvasToGrid(double x, double y, double windowWidth, double windowHeight,
                      int& row, int& column) const;

private:
    struct GridLayout
    {
        double firstX;
        double firstY;
        double spacing;
    };

    GridLayout layoutFor(double windowWidth, double windowHeight) const;
};

#endif // CoordinateMapper_h
