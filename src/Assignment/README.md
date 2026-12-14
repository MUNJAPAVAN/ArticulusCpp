# Articulus C++ Assignment: Circle Rasterization and Best-Fit Circle

**Candidate:** Pavan Munja

## Environment

- Windows
- Visual Studio Build Tools 2022 with MSVC v143
- Win32 / x86 target
- Windows SDK 10.0.26100.0
- The project files originate from a Visual Studio 2013 (v120) project and are retargeted to v143 and the installed SDK at build time.

## Dependencies

The only provided third-party dependency is the GLUT bundle: `glut.h`, `glut32.lib`, and `glut32.dll`. Windows OpenGL/GLU headers and libraries come from the Windows SDK.

## Projects and building

There are two independent runnable projects:

- `Assignment.vcxproj` builds Problem 1.
- `Problem2.vcxproj` builds Problem 2.

From the workspace root, use the PowerShell build script:

```powershell
.\src\Assignment\build.ps1 -Project Problem1
.\src\Assignment\build.ps1 -Project Problem2
```

The script discovers MSBuild and the newest installed Windows 10 SDK, builds Debug | Win32 with v143, places each build in a unique timestamped folder under `build\Win32`, copies `glut32.dll` beside the executable, and prints its path. Add `-Launch` to build and start the selected program.

Alternatively, run MSBuild from `src\Assignment` in a Visual Studio Developer PowerShell where `msbuild` is on `PATH`:

```powershell
msbuild .\Assignment.vcxproj /t:Build /p:Configuration=Debug /p:Platform=Win32 /p:PlatformToolset=v143 /p:WindowsTargetPlatformVersion=10.0.26100.0 /p:OutDir=build\Win32\Debug-Manual-Problem1\ /p:IntDir=build\obj\Win32\Debug-Manual-Problem1\
Copy-Item .\glut32.dll .\build\Win32\Debug-Manual-Problem1\

msbuild .\Problem2.vcxproj /t:Build /p:Configuration=Debug /p:Platform=Win32 /p:PlatformToolset=v143 /p:WindowsTargetPlatformVersion=10.0.26100.0 /p:OutDir=build\Win32\Debug-Manual-Problem2\ /p:IntDir=build\obj\Win32\Debug-Manual-Problem2\
Copy-Item .\glut32.dll .\build\Win32\Debug-Manual-Problem2\
```

To build in Visual Studio 2022, choose **File > Open > Project/Solution** and open either project file. Select **Debug** and **Win32**. If prompted to retarget, choose the v143 toolset and Windows SDK 10.0.26100.0. The output folder must contain `glut32.dll` next to the executable.

When building directly in Visual Studio, copy `glut32.dll` from the project folder into the executable's output folder before running it. The PowerShell script handles this copy automatically.

## Running and controls

Run the executable path printed by `build.ps1`. From the workspace root, a printed Problem 2 output such as `.\build\Win32\Debug-<timestamp>-Problem2\Problem2.exe` is reached as:

```powershell
.\src\Assignment\build\Win32\Debug-<timestamp>-Problem2\Problem2.exe
```

### Problem 1

- Hold the left mouse button and drag to preview a thin blue circle over the gray grid.
- Release to rasterize the circle: selected grid points become blue, the original circle is thick blue, and the inner/outer circles are thin red.
- A new left-button press clears the previous result and starts another circle.
- Press **Esc** to exit.

### Problem 2

- A clean left click toggles the nearest grid point between gray and blue. Clicks outside the spacing-based selection threshold do nothing; dragging does not toggle.
- Press **G** to fit and draw a green best-fit circle through the selected points.
- Press **C** to clear the selection and fitted circle.
- Press **Esc** to exit.
- Run `Problem2.exe --selftest` to run the console checks without opening a window.

## Algorithms

### Problem 1: rasterizing a circle onto the grid

Each grid point owns a square nearest-neighbor cell centered on that point, with side length equal to the grid spacing. For center-to-point offsets `dx = |cx - px|`, `dy = |cy - py|`, and half-spacing `h`, the cell's nearest and farthest distances from the circle center are:

```text
dmin = hypot(max(dx - h, 0), max(dy - h, 0))
dmax = hypot(dx + h, dy + h)
```

The point is selected exactly when `dmin <= r <= dmax`. The regular grid's nearest-neighbor cells cover the plane without gaps; testing the inclusive interval also counts a circle that touches a cell boundary. The inner and outer circles use the minimum and maximum distances from the original center to the selected point centers. With `N` grid points, rasterization takes **O(N)** time and stores **O(K)** selected points, where `K` is the number selected.

### Problem 2: best-fit circle

The fitter first shifts coordinates by their centroid and scales them to improve numerical conditioning. It builds the 3x3 normal equations for `x^2 + y^2 + A*x + B*y + C = 0` from sums of the centered coordinates and solves them with Gaussian elimination and partial pivoting. The algebraic solution is only an initial estimate: algebraic residuals are not geometric distances.

Up to 20 Gauss-Newton iterations refine the center and radius by minimizing the sum of squared radial residuals `(distance(point, center) - radius)^2`. A point at zero distance uses a safe zero center derivative. The fitter rejects fewer than three points, non-finite inputs/results, near-collinear or singular data, and non-positive or non-finite radius squared.

- Centroid, scaling, covariance, and normal-equation sums: **O(N)** each.
- 3x3 pivoted solve: **O(1)**.
- Gauss-Newton refinement: **O(I*N)** for `I <= 20`, therefore **O(N)** with this fixed limit.
- Working storage: **O(N)**.

## Design and file responsibilities

- `Canvas` owns the GLUT singleton, forwards callbacks, and shares point, grid, circle, and line-width drawing helpers.
- `CanvasConstants.h` and `GridConstants.h` hold shared rendering and grid settings.
- `GridModel` owns the 20x20 logical points and selection flags.
- `CoordinateMapper` computes current-window grid spacing and maps points between logical indices and canvas pixels.
- `GeometryUtils` provides shared double-precision geometry helpers.
- `MyCanvas` owns Problem 1 input and circle state; `CircleRasterizer` applies the nearest-neighbor cell test without OpenGL.
- `FitCanvas` owns Problem 2 click/fit state; `CircleFitter` performs the numerical fit without OpenGL.
- `main.cpp` and `main2.cpp` launch their respective programs. `CircleFitterSelfTest.cpp` provides Problem 2's `--selftest`.
- `build.ps1` selects a project, discovers MSBuild/SDK, creates an isolated output folder, and copies the runtime DLL.

## Known limitations

- The grid is fixed at 20x20 points. At window sizes no larger than twice the margin, spacing becomes zero and the points overlap.
- Displayed circles are approximated by a 72-segment line loop.
- Problem 1 classifies only the finite set of grid cells; a circle outside the grid may select no points.
- Problem 2 uses least squares and is sensitive to outliers. Near-collinear data is intentionally rejected by a covariance threshold; click selection uses a fixed fraction of current grid spacing.
- The GLUT event loop is single-threaded, and mouse positions arrive as integer pixels.

## Testing

Both projects are built with `build.ps1` as Debug | Win32. The Problem 2 `--selftest` reports **8/8 PASS**:

1. Three points on a known circle.
2. Eight points on a circle with tiny noise.
3. Collinear points rejected.
4. Nearly collinear points rejected.
5. Repeated points rejected.
6. Fewer than three points rejected.
7. All 400 grid points toggle selected and back to gray.
8. Nearest-point lookup returns the correct row and column for every grid point.

Manual UI checks:

- Problem 1: verify the gray grid, blue drag preview, blue final circle, red inner/outer circles, reset on a new press, and Escape exit.
- Problem 2: verify all points start gray, a clean click toggles a point blue and back, dragging does not toggle, **G** fits or reports insufficient/degenerate data, **C** clears, and Escape exits.

GitHub Copilot was used as a coding assistant.
