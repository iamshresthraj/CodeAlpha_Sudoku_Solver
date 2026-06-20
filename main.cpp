#include "sudoku.h"
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <chrono>
#include <limits>

#ifdef _WIN32
#include <windows.h>
void enableVirtualTerminalProcessing() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;
    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return;
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
#else
void enableVirtualTerminalProcessing() {}
#endif

// Beautiful console printing constants
const std::string RESET = "\033[0m";
const std::string BOLD = "\033[1m";
const std::string RED = "\033[91m";
const std::string GREEN = "\033[92m";
const std::string YELLOW = "\033[93m";
const std::string CYAN = "\033[96m";
const std::string MAGENTA = "\033[95m";

void clearScreen() {
    std::cout << "\033[2J\033[H";
}

void printHeader() {
    std::cout << CYAN << BOLD;
    std::cout << "=========================================================\n";
    std::cout << "               S U D O K U   S O L V E R                 \n";
    std::cout << "=========================================================\n" << RESET;
}

void displayMenu() {
    std::cout << "\nChoose an option:\n";
    std::cout << "  " << GREEN << "1." << RESET << " Solve Preset Puzzle: " << YELLOW << "Easy" << RESET << "\n";
    std::cout << "  " << GREEN << "2." << RESET << " Solve Preset Puzzle: " << YELLOW << "Medium" << RESET << "\n";
    std::cout << "  " << GREEN << "3." << RESET << " Solve Preset Puzzle: " << YELLOW << "Hard" << RESET << "\n";
    std::cout << "  " << GREEN << "4." << RESET << " Enter a custom Sudoku puzzle\n";
    std::cout << "  " << RED << "5. Exit\n\n";
    std::cout << "Enter your choice (1-5): ";
}

std::vector<std::vector<int>> getCustomPuzzle() {
    std::vector<std::vector<int>> board(9, std::vector<int>(9, 0));
    std::cout << "\nEnter your Sudoku grid row by row. Use " << CYAN << "0" << RESET << " or " << CYAN << "." << RESET << " for empty cells.\n";
    std::cout << "Separate numbers with spaces (e.g., " << YELLOW << "5 3 0 0 7 0 0 0 0" << RESET << ").\n\n";

    for (int r = 0; r < 9; ++r) {
        while (true) {
            std::cout << "Row " << r + 1 << ": ";
            std::string line;
            std::getline(std::cin, line);
            
            // Trim leading/trailing whitespace
            std::stringstream ss(line);
            std::vector<int> rowValues;
            std::string token;
            bool validRow = true;

            while (ss >> token) {
                if (token == "." || token == "0") {
                    rowValues.push_back(0);
                } else {
                    try {
                        int val = std::stoi(token);
                        if (val >= 1 && val <= 9) {
                            rowValues.push_back(val);
                        } else {
                            validRow = false;
                            break;
                        }
                    } catch (...) {
                        validRow = false;
                        break;
                    }
                }
            }

            if (validRow && rowValues.size() == 9) {
                board[r] = rowValues;
                break;
            } else {
                std::cout << RED << "Invalid input. Please enter exactly 9 numbers between 0 and 9 (or . for empty).\n" << RESET;
            }
        }
    }
    return board;
}

int main() {
    enableVirtualTerminalProcessing();

    // Standard preset puzzles
    std::vector<std::vector<int>> easyPuzzle = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    std::vector<std::vector<int>> mediumPuzzle = {
        {0, 0, 0, 2, 6, 0, 7, 0, 1},
        {6, 8, 0, 0, 7, 0, 0, 9, 0},
        {1, 9, 0, 0, 0, 4, 5, 0, 0},
        {8, 2, 0, 1, 0, 0, 0, 4, 0},
        {0, 0, 4, 6, 0, 2, 9, 0, 0},
        {0, 5, 0, 0, 0, 3, 0, 2, 8},
        {0, 0, 9, 3, 0, 0, 0, 7, 4},
        {0, 4, 0, 0, 5, 0, 0, 3, 6},
        {7, 0, 3, 0, 1, 8, 0, 0, 0}
    };

    std::vector<std::vector<int>> hardPuzzle = {
        {0, 0, 0, 6, 0, 0, 4, 0, 0},
        {7, 0, 0, 0, 0, 3, 6, 0, 0},
        {0, 0, 0, 0, 9, 1, 0, 8, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 5, 0, 1, 8, 0, 0, 0, 3},
        {0, 0, 0, 3, 0, 6, 0, 4, 5},
        {0, 4, 0, 2, 0, 0, 0, 6, 0},
        {9, 0, 3, 0, 0, 0, 0, 0, 0},
        {0, 2, 0, 0, 0, 0, 1, 0, 0}
    };

    SudokuSolver solver;

    while (true) {
        clearScreen();
        printHeader();
        displayMenu();

        int choice = 0;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 5) {
            std::cout << "\n" << GREEN << "Thank you for using Sudoku Solver. Goodbye!" << RESET << "\n";
            break;
        }

        std::vector<std::vector<int>> selectedBoard;
        switch (choice) {
            case 1: selectedBoard = easyPuzzle; break;
            case 2: selectedBoard = mediumPuzzle; break;
            case 3: selectedBoard = hardPuzzle; break;
            case 4: selectedBoard = getCustomPuzzle(); break;
            default:
                std::cout << RED << "Invalid choice. Press Enter to continue..." << RESET;
                std::cin.get();
                continue;
        }

        solver.setBoard(selectedBoard);

        // Check if initial board violates Sudoku rules
        if (!solver.isBoardValid()) {
            clearScreen();
            printHeader();
            std::cout << RED << "\n[Error] The initial board configuration is invalid (rule violations detected).\n" << RESET;
            std::cout << "Here is the input board:\n\n";
            solver.printBoard(false);
            std::cout << "\nPress Enter to return to the menu...";
            std::cin.get();
            continue;
        }

        clearScreen();
        printHeader();
        std::cout << "\nInitial Board State:\n\n";
        solver.printBoard(false);

        std::cout << "\nChoose solving mode:\n";
        std::cout << "  " << GREEN << "1." << RESET << " Solve Instantly\n";
        std::cout << "  " << GREEN << "2." << RESET << " Visual Solver (Slow-motion Animation)\n";
        std::cout << "Enter your choice (1-2): ";

        int solveMode = 1;
        if (std::cin >> solveMode) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        } else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            solveMode = 1;
        }

        bool solved = false;
        long long durationMs = 0;

        if (solveMode == 2) {
            std::cout << "\nChoose visual speed:\n";
            std::cout << "  " << GREEN << "1." << RESET << " Fast (10ms delay)\n";
            std::cout << "  " << GREEN << "2." << RESET << " Medium (30ms delay)\n";
            std::cout << "  " << GREEN << "3." << RESET << " Slow (100ms delay)\n";
            std::cout << "Enter speed choice (1-3) [default Medium]: ";
            
            int speedChoice = 2;
            if (std::cin >> speedChoice) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            } else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                speedChoice = 2;
            }

            int delayMs = 30;
            if (speedChoice == 1) delayMs = 10;
            else if (speedChoice == 3) delayMs = 100;

            clearScreen();
            printHeader();
            std::cout << "\nSolving with visualization...\n\n";
            // Print initial board space so solver can overwrite it using ANSI home cursor
            solver.printBoard(false);
            
            auto start = std::chrono::high_resolution_clock::now();
            solved = solver.solveWithVisualization(delayMs);
            auto end = std::chrono::high_resolution_clock::now();
            durationMs = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        } else {
            auto start = std::chrono::high_resolution_clock::now();
            solved = solver.solve();
            auto end = std::chrono::high_resolution_clock::now();
            durationMs = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        }

        clearScreen();
        printHeader();

        if (solved) {
            std::cout << GREEN << "\nSuccess! Sudoku solved successfully." << RESET;
            if (solveMode == 1) {
                std::cout << " (Time taken: " << durationMs << " ms)\n\n";
            } else {
                std::cout << "\n\n";
            }
            solver.printBoard(false);
        } else {
            std::cout << RED << "\nFailed! No solution exists for this Sudoku configuration.\n\n" << RESET;
            solver.printBoard(false);
        }

        std::cout << "\nPress Enter to return to main menu...";
        std::cin.get();
    }

    return 0;
}
