# Sudoku Solver

A modern, interactive, and visually stunning console-based **Sudoku Solver** implemented in C++ using a backtracking algorithm. The application features a beautifully formatted CLI grid with ANSI colors, live step-by-step visual solving, validation checks, preset puzzles, and support for custom user-input puzzles.

---

## Features

- **Backtracking Solver**: Fully solves any valid 9x9 Sudoku grid recursively.
- **Interactive Visualizer**: Watch the backtracking algorithm solve the puzzle in real-time with customizable animation speeds (Fast, Medium, Slow).
- **Rule Validation**: Automatically detects if the starting board violates any Sudoku rules (rows, columns, or 3x3 subgrids) and alerts the user.
- **Preset Puzzles**: Includes pre-loaded puzzles categorized by difficulty (**Easy**, **Medium**, and **Hard**).
- **Custom Input Mode**: Allows users to input their own puzzles row-by-row using standard terminal console input.
- **Premium CLI Presentation**: Uses elegant Unicode box-drawing characters and ANSI color sequences (Blue for given numbers, Green for solved values, and a Red highlighting cursor during visualization).

---

## Technical Design

- **Grid Representation**: Represented as a `9x9` matrix using `std::vector<std::vector<int>>`.
- **Constraint Satisfaction**: Checks three main constraints before placing a number:
  1. Row uniqueness.
  2. Column uniqueness.
  3. 3x3 subgrid uniqueness.
- **Platform Compatibility**: Supports modern Windows terminals (Command Prompt, PowerShell, Windows Terminal) by enabling Virtual Terminal Processing for ANSI escape codes, as well as Linux/macOS standard terminals.

---

## How to Build and Run

### Prerequisites
A modern C++ compiler supporting C++11 or higher (e.g., `g++` or `clang++`).

### Compilation
Open a terminal in the project directory and run the compilation command:

```bash
# Using clang++ (Recommended)
clang++ -std=c++17 main.cpp sudoku.cpp -o sudoku_solver

# Using g++
g++ -std=c++11 main.cpp sudoku.cpp -o sudoku_solver
```

### Execution
Run the compiled executable:

```bash
# On Windows
.\sudoku_solver.exe

# On macOS/Linux
./sudoku_solver
```

---

## Usage Guide

1. Upon starting, choose to solve a preset puzzle (Easy, Medium, Hard) or select **Enter a custom Sudoku puzzle**.
2. If entering a custom puzzle, input 9 numbers separated by spaces for each of the 9 rows. Use `0` or `.` to represent empty cells.
3. Choose your solving mode:
   - **Solve Instantly**: Solves the puzzle immediately and displays the solution along with the time elapsed in milliseconds.
   - **Visual Solver**: Watches the backtracking algorithm traverse cells, try digits, and backtrack live on screen.

