# Image Processing (C, OpenGL/GLUT)

A program that loads a 24-bit image, processes it and shows the original and the result side by side in an OpenGL window.

## Image format
A simple custom format: 2 bytes width, 2 bytes height, then `width * height` pixels of 3 bytes each (blue, green, red order). The program loads `P26.G24` and saves the result to `P26_out.g24`.

## Operations
**Point operations with lookup tables** (`LUT.c`): negative, brightness, contrast, auto-contrast, gamma correction, posterization.

**Neighbourhood filters** (`NLFIL.c`): Roberts and Sobel edge detection, and a median filter that sorts every N x N window with a custom QuickSort. Pixels outside the image are taken with wrap-around.

The operation to run is chosen in `main` in `T27DPIC.c` (the other calls are commented out).

## Files
| File | Purpose |
|------|---------|
| `T27DPIC.c` | window, drawing and entry point |
| `PIC.h`, `PIC.c` | `PIC` structure: create, load, save, draw, free, pixel access |
| `LUT.c` | lookup-table operations |
| `NLFIL.c` | Roberts, Sobel and median filters |

## Build
Visual Studio, C console project. Requires GLUT (or freeglut) and an input image `P26.G24` in the working directory.
