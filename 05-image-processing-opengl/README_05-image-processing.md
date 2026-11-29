# Image Processing (C, OpenGL/GLUT)

A program that loads a 24-bit image, processes it and shows the original and the result side by side in an OpenGL window.

## Image format
A simple custom format: 2 bytes width, 2 bytes height, then `width * height` pixels of 3 bytes each (blue, green, red order). The program loads `P26.G24` and saves the result to `P26_out.g24`.

## Operations

### Point operations with lookup tables (`LUT.c`)
Negative, brightness, contrast, auto-contrast, gamma correction, posterization. A 256-entry table is filled once and then applied to every pixel.

### Linear filters (`LINFIL.c`)
`PicFilter` applies a 3 x 3 convolution. For every pixel and every colour channel the 3 x 3 neighbourhood is multiplied by the filter matrix, the products are summed, divided by `Frac`, shifted by `Bias` and clamped to the range 0-255. Pixels outside the image are taken with wrap-around (`PicGet`).

The filters are stored in the `Filters[]` table as `FILTER` structures (name, matrix, divisor, bias). There are 14 of them:

| Index | Filter | Index | Filter |
|-------|--------|-------|--------|
| 0 | Copy | 7 | Laplass big |
| 1 | Negate | 8 | Laplass small |
| 2 | Blur Box | 9 | Embossing small NW |
| 3 | Small Blur box | 10 | Embossing big NW |
| 4 | Gauss Blur | 11 | Embossing big NE |
| 5 | Hi-pass big (sharpening) | 12 | Embossing big E |
| 6 | Hi-pass small (sharpening) | 13 | Embossing big SE |

To add a new filter, append a line to the `Filters[]` table; `NumOfFilters` is calculated automatically.

### Non-linear filters (`NLFIL.c`)
Roberts and Sobel edge detection, and a median filter that sorts every N x N window with a custom QuickSort.

## Choosing the operation
The operation to run is selected in `main` in `T27DPIC.c`; the other calls are commented out. For example, to apply a linear filter, use

```c
PicFilter(&p2, &p1, &Filters[4]);   /* Gauss Blur */
```

instead of the active `PicFilterSobel` line.

## Files
| File | Purpose |
|------|---------|
| `T27DPIC.c` | window, drawing and entry point |
| `PIC.h`, `PIC.c` | `PIC` structure: create, load, save, draw, free, pixel access |
| `LUT.c` | lookup-table operations |
| `LINFIL.c` | 3 x 3 convolution (`PicFilter`) and the table of 14 linear filters |
| `NLFIL.c` | Roberts, Sobel and median filters |

## Build
Visual Studio, C console project. Requires GLUT (or freeglut) and an input image `P26.G24` in the working directory.
