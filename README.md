# Expression Calculator (C++)

A console program that evaluates arithmetic expressions typed by the user.

## Features
- Operators `+  -  *  /  %  ^`, parentheses, decimal numbers and unary minus
- Error handling: division by zero, mismatched parentheses, not enough operands, unknown characters
- Prints the token list, the expression in Reverse Polish Notation and the result

Example: `2 + 3 * (4 - 1)` gives `Result: 11`.

## How it works
1. **Scanner** (`scanner.h`) splits the input string into number and operator tokens.
2. **Parser** (`Calc.h`) converts the tokens to Reverse Polish Notation with the shunting-yard algorithm, using a finite-state machine (prefix / suffix states) to tell unary minus from subtraction.
3. **Evaluator** (`Calc.h`) computes the result with a stack.

The containers are written from scratch in `qust.h`: a template singly linked list with `queue<T>` and `stack<T>` built on top of it.

## Files
| File | Purpose |
|------|---------|
| `t39expr.cpp` | program entry point |
| `scanner.h` | `Token` and `Scanner` classes |
| `Calc.h` | `Calc` class: parser and evaluator |
| `qust.h` | template `list`, `queue`, `stack`, `error` class, debug memory hooks |

## Build
Visual Studio, C++ console project.
