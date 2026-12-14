#ifndef CanvasConstants_h
#define CanvasConstants_h

//! Rendering constants shared by both canvas programs.
namespace CanvasConstants
{
    // Aligns rendered geometry with the center of a pixel.
    constexpr double kPixelCenterOffset = 0.5;
    // Keeps the canvas background opaque white.
    constexpr double kWhiteBackgroundChannel = 1.0;
    // Provides a visible default width for canvas outlines.
    constexpr double kInitialLineWidth = 1.3;
    // Number of straight segments used to approximate each displayed circle.
    constexpr int kCircleSegmentCount = 72;
    // GLUT keyboard code for Escape.
    constexpr unsigned char kEscapeKeyCode = 27;
}

#endif // CanvasConstants_h
