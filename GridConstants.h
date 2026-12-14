#ifndef GridConstants_h
#define GridConstants_h

namespace GridConstants
{
    constexpr int kGridColumns = 20;
    constexpr int kGridRows = 20;
    constexpr int kGridPointCount = kGridColumns * kGridRows;

    // The margin is kept on every edge of the centered square grid.
    constexpr double kGridMarginPixels = 20.0;
    constexpr double kGridPointSizePixels = 10.0;
    constexpr double kGridClickThresholdSpacingFraction = 0.4;
    constexpr double kClickMovementTolerancePixels = 3.0;

    constexpr unsigned char kUnselectedPointGray = 127;
    constexpr unsigned char kSelectedPointRed = 0;
    constexpr unsigned char kSelectedPointGreen = 0;
    constexpr unsigned char kSelectedPointBlue = 255;
}

#endif // GridConstants_h
