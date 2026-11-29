# Mandelbrot and Julia Fractals (C, OpenGL/GLUT)

A program that draws the Mandelbrot set and the Julia set in an OpenGL window.

## How it works
- `CMPL.c` is a small complex-number library: create, add, multiply and take the modulus.
- For every pixel the program maps the screen position to a point of the complex plane and iterates `z = z*z + c` up to 255 times. The pixel brightness depends on how many steps it took for `|z|` to exceed 2.
- Mandelbrot set: the point is `c`, `z` starts at 0. Julia set: `c` is a constant (-0.777 + 0.27777i) and the point is the starting `z`.
- **Left mouse button** zooms in around the cursor, **right mouse button** zooms out. The picture is recalculated when the window is resized.
- The set to display is chosen in `main` (`displayJulia` or `displayMandelbrot`).

## Files
| File | Purpose |
|------|---------|
| `T25MANDL.c` | drawing, mouse and window handling, entry point |
| `CMPL.h`, `CMPL.c` | complex-number functions |

## Build
Visual Studio, C console project. Requires GLUT (or freeglut).
