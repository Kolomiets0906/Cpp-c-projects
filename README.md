# C and C++ Projects

A collection of small programming projects in C and C++: data structures, algorithms, parsing, data compression, image processing and fractal graphics. Each project is in its own folder with its own README.

| # | Project | Language | Topics |
|---|---------|----------|--------|
| 1 | [Expression Calculator](01-expression-calculator) | C++ | tokenizer, shunting-yard algorithm, Reverse Polish Notation, templates, stack and queue |
| 2 | [Huffman Compression](02-huffman-compression) | C++ | Huffman tree, prefix codes, bit-level file I/O |
| 3 | [Self-Learning Expert System](03-expert-system) | C++ | binary decision tree, recursion, binary serialization |
| 4 | [Doubly Linked List](04-linked-list-c) | C | dynamic memory, pointers, doubly linked list |
| 5 | [Image Processing](05-image-processing-opengl) | C, OpenGL/GLUT | lookup tables, Roberts and Sobel edge detection, median filter |
| 6 | [Mandelbrot and Julia Fractals](06-fractals-opengl) | C, OpenGL/GLUT | complex numbers, escape-time algorithm, mouse zoom |

## Building

The projects were written and tested in Microsoft Visual Studio on Windows (some of them use `<conio.h>` and the Visual C++ debug heap `<crtdbg.h>`). To build a project, create an empty console project in Visual Studio, add all files from the project folder and build it. Projects 5 and 6 additionally need the GLUT (or freeglut) library.
