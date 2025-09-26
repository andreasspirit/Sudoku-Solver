Sudoku Solver (C++ with Backtracking)
This project implements a Sudoku puzzle solver in C++ using a stack-based backtracking algorithm.
It loads an unsolved Sudoku puzzle from a file, validates placements using Sudoku constraints, and outputs the solved grid.


📌 Features:

Custom stack data structure implementation (non-recursive backtracking).

Enforces Sudoku constraints:
Row uniqueness,
Column uniqueness
and 3×3 sub-grid uniqueness

Reads puzzles from text files.

Displays:
Loaded Sudoku puzzle,
Missing numbers count,
First & last missing number positions and
Solved Sudoku puzzle


⚙️ How It Works:

Load Puzzle:
Reads puzzle grid from puzzle.txt.
Tracks fixed vs. missing cells.
Finds first and last missing positions.

Solve Puzzle:
Uses backtracking with a custom stack (Stack<Coordinates>).
Pushes valid moves into the stack.
If stuck, pops until a new valid move is found.

Output:
Prints unsolved grid.
Prints solved grid after the algorithm completes.
