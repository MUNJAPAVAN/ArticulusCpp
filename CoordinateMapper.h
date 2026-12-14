#ifndef CoordinateMapper_h
#define CoordinateMapper_h

struct CanvasPoint
{
    //! Horizontal canvas coordinate in pixels.
    double x;
    //! Vertical canvas coordinate in pixels; the starter canvas y-axis points down.
    double y;
};

//! Converts between logical grid indices and pixels in the current window.
class CoordinateMapper
{
public:
    //! Maps a valid row and column to its pixel center using current window dimensions.
    //! \param row          Zero-based logical row.
    //! \param column       Zero-based logical column.
    //! \param windowWidth  Current window width in pixels.
    //! \param windowHeight Current window height in pixels.
    //! \return The grid point's pixel center.
    CanvasPoint gridToCanvas(int row, int column,
                             double windowWidth, double windowHeight) const;
    //! Returns the current center-to-center grid spacing in pixels.
    //! \param windowWidth  Current window width in pixels.
    //! \param windowHeight Current window height in pixels.
    double gridSpacing(double windowWidth, double windowHeight) const;
    //! Finds the closest grid point to a canvas coordinate.
    //! Returns false if the current window is too small to lay out the grid.
    //! \param x, y         Canvas coordinate to query.
    //! \param windowWidth  Current window width in pixels.
    //! \param windowHeight Current window height in pixels.
    //! \param row, column  Receive the nearest zero-based grid indices.
    //! \param distance     Receives the distance to the nearest point in pixels.
    bool nearestGridPoint(double x, double y, double windowWidth, double windowHeight,
                          int& row, int& column, double& distance) const;

private:
    //! Layout values computed from the current window dimensions.
    struct GridLayout
    {
        double firstX;
        double firstY;
        double spacing;
    };

    //! Computes a centered square grid layout from the current window size.
    GridLayout layoutFor(double windowWidth, double windowHeight) const;
};

#endif // CoordinateMapper_h
