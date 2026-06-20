#include "sudoku.h"
#include <iostream>
#include <string>
#include <thread>
#include <chrono>

SudokuSolver::SudokuSolver() {
    clear();
}

SudokuSolver::SudokuSolver(const std::vector<std::vector<int>>& initialGrid) {
    setBoard(initialGrid);
}

void SudokuSolver::clear() {
    grid = std::vector<std::vector<int>>(9, std::vector<int>(9, 0));
    original = std::vector<std::vector<bool>>(9, std::vector<bool>(9, false));
}

void SudokuSolver::setBoard(const std::vector<std::vector<int>>& newGrid) {
    grid = newGrid;
    original = std::vector<std::vector<bool>>(9, std::vector<bool>(9, false));
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            if (grid[r][c] != 0) {
                original[r][c] = true;
            }
        }
    }
}

void SudokuSolver::setCell(int r, int c, int val, bool isOrig) {
    if (r >= 0 && r < 9 && c >= 0 && c < 9) {
        grid[r][c] = val;
        original[r][c] = (val != 0 && isOrig);
    }
}

int SudokuSolver::getCell(int r, int c) const {
    if (r >= 0 && r < 9 && c >= 0 && c < 9) {
        return grid[r][c];
    }
    return 0;
}

bool SudokuSolver::findEmptyCell(int& row, int& col) const {
    for (row = 0; row < 9; ++row) {
        for (col = 0; col < 9; ++col) {
            if (grid[row][col] == 0) {
                return true;
            }
        }
    }
    return false;
}

bool SudokuSolver::isValidPlacement(int row, int col, int num) const {
    // Check row constraint
    for (int c = 0; c < 9; ++c) {
        if (grid[row][c] == num) {
            return false;
        }
    }

    // Check column constraint
    for (int r = 0; r < 9; ++r) {
        if (grid[r][col] == num) {
            return false;
        }
    }

    // Check 3x3 subgrid constraint
    int startRow = (row / 3) * 3;
    int startCol = (col / 3) * 3;
    for (int r = startRow; r < startRow + 3; ++r) {
        for (int c = startCol; c < startCol + 3; ++c) {
            if (grid[r][c] == num) {
                return false;
            }
        }
    }

    return true;
}

bool SudokuSolver::solve() {
    int row, col;
    if (!findEmptyCell(row, col)) {
        return true; // No empty cells left, solved!
    }

    for (int num = 1; num <= 9; ++num) {
        if (isValidPlacement(row, col, num)) {
            grid[row][col] = num;

            if (solve()) {
                return true;
            }

            // Backtrack
            grid[row][col] = 0;
        }
    }

    return false; // Triggers backtracking
}

bool SudokuSolver::solveWithVisualization(int delayMs) {
    int row, col;
    if (!findEmptyCell(row, col)) {
        return true; // Solved!
    }

    for (int num = 1; num <= 9; ++num) {
        if (isValidPlacement(row, col, num)) {
            grid[row][col] = num;

            // Move cursor to home position and reprint grid
            std::cout << "\033[H";
            printBoard(true, row, col);
            std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));

            if (solveWithVisualization(delayMs)) {
                return true;
            }

            // Backtrack
            grid[row][col] = 0;

            std::cout << "\033[H";
            printBoard(true, row, col);
            std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
        }
    }

    return false; // Triggers backtracking
}

bool SudokuSolver::isBoardValid() const {
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            int val = grid[r][c];
            if (val != 0) {
                // Check row
                for (int col = 0; col < 9; ++col) {
                    if (col != c && grid[r][col] == val) {
                        return false;
                    }
                }
                // Check column
                for (int row = 0; row < 9; ++row) {
                    if (row != r && grid[row][c] == val) {
                        return false;
                    }
                }
                // Check 3x3 subgrid
                int startRow = (r / 3) * 3;
                int startCol = (c / 3) * 3;
                for (int row = startRow; row < startRow + 3; ++row) {
                    for (int col = startCol; col < startCol + 3; ++col) {
                        if ((row != r || col != c) && grid[row][col] == val) {
                            return false;
                        }
                    }
                }
            }
        }
    }
    return true;
}

void SudokuSolver::printBoard(bool highlightChanges, int cursorRow, int cursorCol) const {
    // Colors
    const std::string RESET = "\033[0m";
    const std::string BOLD = "\033[1m";
    const std::string BLUE = "\033[94m";  // Original numbers
    const std::string GREEN = "\033[92m"; // Solved numbers
    const std::string GRAY = "\033[90m";  // Empty cells (dots)
    const std::string RED_BG = "\033[41;97;1m"; // Active/Cursor cell (White text on Red background)

    // Top border
    std::cout << "  ╔═══╤═══╤═══╦═══╤═══╤═══╦═══╤═══╤═══╗\n";

    for (int r = 0; r < 9; ++r) {
        std::cout << "  ║";
        for (int c = 0; c < 9; ++c) {
            int val = grid[r][c];

            // Print cell value with appropriate coloring
            if (r == cursorRow && c == cursorCol) {
                if (val == 0) {
                    std::cout << RED_BG << " . " << RESET;
                } else {
                    std::cout << RED_BG << " " << val << " " << RESET;
                }
            } else if (val == 0) {
                std::cout << GRAY << " · " << RESET;
            } else if (original[r][c]) {
                std::cout << BLUE << BOLD << " " << val << " " << RESET;
            } else {
                std::cout << GREEN << BOLD << " " << val << " " << RESET;
            }

            // Cell separator
            if (c == 8) {
                std::cout << "║\n";
            } else if (c % 3 == 2) {
                std::cout << "║";
            } else {
                std::cout << "│";
            }
        }

        // Row separator
        if (r == 8) {
            std::cout << "  ╚═══╧═══╧═══╩═══╧═══╧═══╩═══╧═══╧═══╝\n";
        } else if (r % 3 == 2) {
            std::cout << "  ╠═══╪═══╪═══╬═══╪═══╪═══╬═══╪═══╪═══╣\n";
        } else {
            std::cout << "  ╟───┼───┼───╫───┼───┼───╫───┼───┼───╢\n";
        }
    }
}
