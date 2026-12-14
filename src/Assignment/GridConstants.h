#ifndef GridConstants_h
#define GridConstants_h

//! Grid dimensions, interaction thresholds, and shared point colors.
namespace GridConstants
{
    // Logical grid dimensions and initial canvas size.
    constexpr int kGridColumns = 20;
    constexpr int kGridRows = 20;
    constexpr int kGridPointCount = kGridColumns * kGridRows;
    constexpr unsigned int kInitialWindowWidth = 400;
    constexpr unsigned int kInitialWindowHeight = 400;

    // Layout and interaction settings are expressed in canvas pixels or spacing fractions.
    constexpr double kGridMarginPixels = 20.0;
    constexpr double kGridPointSizePixels = 10.0;
    constexpr double kGridClickThresholdSpacingFraction = 0.4;
    constexpr double kClickMovementTolerancePixels = 3.0;

    // RGB values used by the shared grid renderer.
    constexpr unsigned char kUnselectedPointGray = 127;
    constexpr unsigned char kSelectedPointRed = 0;
    constexpr unsigned char kSelectedPointGreen = 0;
    constexpr unsigned char kSelectedPointBlue = 255;
}

#endif // GridConstants_h
