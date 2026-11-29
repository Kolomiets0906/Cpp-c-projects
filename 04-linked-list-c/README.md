# Doubly Linked List of Strings (C)

A menu-driven console program built around a doubly linked list of strings.

## Features
- Add an element to the front, to the back or at a given index
- Delete from the front, from the back or by index
- A movable "current" element, marked with `(*)` when the list is printed
- Clear the whole list
- Two stress tests ("gremlin tests"): add 100 random strings at random positions, delete 100 random positions
- Memory-leak checking with the Visual C++ CRT debug tools in Debug builds

## Files
| File | Purpose |
|------|---------|
| `LIST2.h` | `LIST` structure and function prototypes |
| `LIST.c` | list implementation |
| `T29LIST.c` | menu and entry point |

## Build
Visual Studio, C console project.
