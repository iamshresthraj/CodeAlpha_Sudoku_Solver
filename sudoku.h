#ifndef SUDOKU_H
#define SUDOKU_H

#include <vector>
#include <iostream>

class SudokuSolver {
private:
    std::vector<std::vector<int>> grid;
    std::vector<std::vector<bool>> original; // To track pre-filled numbers for pretty-printing

    // Helper function to find the next empty cell
    bool findEmptyCell(int& row, int& col) const;

public:
    // Constructor initializes an empty 9x9 board
    SudokuSolver();

    // Constructor with an initial board setup
    SudokuSolver(const std::vector<std::vector<int>>& initialGrid);

    // Set the entire board
    void setBoard(const std::vector<std::vector<int>>& newGrid);

    // Get the current board state
    std::vector<std::vector<int>> getBoard() const { return grid; }

    // Check if a number can be placed at grid[row][col] safely
    bool isValidPlacement(int row, int col, int num) const;

    // Standard backtracking solver
    bool solve();

    // Visual backtracking solver with customizable step delay (in milliseconds)
    bool solveWithVisualization(int delayMs = 50);

    // Print the board to standard output with beautiful formatting
    void printBoard(bool highlightChanges = true, int cursorRow = -1, int cursorCol = -1) const;

    // Reset the board to empty
    void clear();

    // Set a single cell value and mark it as original or not
    void setCell(int r, int c, int val, bool isOrig = false);

    // Get a cell value
    int getCell(int r, int c) const;

    // Check if the initial grid is valid (no rule violations in initial state)
    bool isBoardValid() const;
};

#endif // SUDOKU_H
