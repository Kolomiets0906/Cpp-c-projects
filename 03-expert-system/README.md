# Self-Learning Expert System (C++)

An interactive yes/no guessing game that learns new objects while you play.

## How it works
- Knowledge is stored in a binary decision tree: every node holds a question or an answer, with a "Yes" branch and a "No" branch. The tree starts with a single object, "Piggy".
- During a session the program walks down the tree following your answers. If its final guess is wrong, it asks for the correct answer and for a question that distinguishes it from the old one, then inserts them into the tree.
- The tree can be saved to a binary file and loaded back (recursive pre-order serialization), so the knowledge survives between runs.
- `DrawTree` prints the tree turned on its side: the "Yes" branch above, the "No" branch below, every level indented by three spaces.

## Menu
`0` exit, `1` play a session, `2` draw the tree, `3` save, `4` load.

## Files
| File | Purpose |
|------|---------|
| `t35furp.cpp` | menu and entry point |
| `furp.h` | `tree` struct: session, drawing, saving and loading |

## Build
Visual Studio, C++ console project (uses `<conio.h>`, so Windows only).
