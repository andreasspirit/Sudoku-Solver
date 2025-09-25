//G21252783

#include <iostream>
#include <fstream>
#define SIZE 9  //define the size for rows and columns

using namespace std;
//structure that presents the Stack data structure and it is used for backtracking
template <typename T>
struct Stack {
    T _data[SIZE * SIZE];
    unsigned int _top = 0;

    bool isEmpty() {
        return _top == 0;
    }

    bool isFull() {
        return _top == SIZE * SIZE;
    }

    void push(T newVal) {
        if (!isFull()) {
            _data[_top++] = newVal;
        }
    }

    void pop() {
        if (!isEmpty()) {
            _top--;
        }
    }

    T top() {
        if (!isEmpty()) {
            return _data[_top - 1];
        }
    }

    //function that prints the stack
    void print() {
        if (!isEmpty()) {
            cout << "Printing stack from the top\n";
            for (int i = _top - 1; i >= 0; i--) {
                cout << _data[i] << "\n";
            }
            cout << "-----------\n\n";
        }
        else cout << "Stack is empty\n\n";
    }
};

struct Coordinates {
    unsigned short x;  //Row index
    unsigned short y;   //Column index
    unsigned short num;  // Number placed at the position
};

//stores the sudoku puzzle data
struct SudokuPuzzle {
    unsigned short row;
    unsigned short col;
    unsigned short grid[SIZE][SIZE]; //Sudoku grid
    bool locked[SIZE][SIZE]; //Fixed numbers
    unsigned short missingnum; //Count of missing numbers
    Coordinates firstmiss; //Position of the first missing number
    Coordinates lastmiss;  //Position of the last missing number


    //Constructor //to define the variables of the function
    SudokuPuzzle() {
        missingnum = 0;
        row = SIZE;
        col = SIZE;
        for (size_t i = 0; i < SIZE; i++) {
            for (size_t j = 0; j < SIZE; j++) {
                grid[i][j] = 0;
                locked[i][j] = false;
            }
        }
    }
};
//fuction to print the puzzle
void printSudoku(SudokuPuzzle& sudoku) {
    for (unsigned short i = 0; i < SIZE; i++) {
        for (unsigned short j = 0; j < SIZE; j++) {
            cout << sudoku.grid[i][j] << " ";
        }
        cout << endl;
    }
}
//Implement 3 functions for the 3 sudoku Constrains

//Row constraint Check:ensures that are no duplicate numbers in a row
bool rowcon(SudokuPuzzle& sudoku, unsigned short row, unsigned short num) {
    for (unsigned short col = 0; col < SIZE; col++) {
        if (sudoku.grid[row][col] == num) {
            return false;
        }
    }
    return true;

}

//Column constraint Check: ensures that are no duplicate numbers in a column
bool colcon(SudokuPuzzle& sudoku, unsigned short col, unsigned short num) {
    for (unsigned short row = 0; row < SIZE; row++) {
        if (sudoku.grid[row][col] == num) {
            return false;
        }
    }
    return true;
}


//Box constraint Check:ensures that are no duplicate numbers in a 3x3 sub-grid
bool boxcon(SudokuPuzzle& sudoku, unsigned short row, unsigned short col, unsigned short num) {
    unsigned short startrow = row - row % 3;
    unsigned short startcol = col - col % 3;
    for (unsigned short i = startrow; i < startrow + 3; i++) {
        for (unsigned short j = startcol; j < startcol + 3; j++) {
            if (sudoku.grid[i][j] == num) {
                return false;
            }
        }
    }
    return true;
}


//stores the solving sudoku
struct SudokuSolver {
    SudokuPuzzle puzzle;
    Stack < Coordinates > backtrackStack;

    //Function to solve the sudoku puzzle
    void Solver(SudokuPuzzle& puzzle) {
        for (unsigned short i = 0; i < SIZE; i++) {
            for (unsigned short j = 0; j < SIZE; j++) {
                if (puzzle.locked[i][j]) continue; //Skip fixed numbers
                for (unsigned short num = 1; num <= 9; num++) {
                    //check the constraints if the number can be placed in 
                    if (rowcon(puzzle, i, num) && colcon(puzzle, j, num) && boxcon(puzzle, i, j, num)) {
                        backtrackStack.push({ i,j,num });//push coordinates and number into the stack
                        puzzle.grid[i][j] = num;//place number in the grid 
                        break;//move to the next cell
                    }
                    else {
                        //checks if the number is not valid and we have tried all numbers
                        if (num == 9) {
                            if (backtrackStack.isEmpty()) {
                                cout << "No solution is found" << endl;
                                return;
                            }
                            //pop the top coordinates from the stack
                            Coordinates coordinates = backtrackStack.top();
                            backtrackStack.pop();
                            //continue backtracking until a cell has less than 9
                            while (!backtrackStack.isEmpty() && coordinates.num == 9) {
                                //reset the cell to 0
                                puzzle.grid[coordinates.x][coordinates.y] = 0;
                                //pop the next coordinates from the stack
                                coordinates = backtrackStack.top();
                                backtrackStack.pop();
                            }
                            //set current position to the backtracked coordinates
                            i = coordinates.x;
                            j = coordinates.y;
                            num = coordinates.num;
                            puzzle.grid[coordinates.x][coordinates.y] = 0;
                        }
                    }
                }
            }

        }

    }
};


//function to load the puzzle from a file
void loadPuzzle(string filename, SudokuPuzzle& sudoku) {
    ifstream puzzle(filename);
    if (!puzzle) {
        cout << "Error:Could not open " << filename << endl; //if the file cant open print an error message
    }
    puzzle >> sudoku.row;
    puzzle >> sudoku.col;
    bool firstmissloc = false;
    for (unsigned short i = 0; i < SIZE; i++) {
        for (unsigned short j = 0; j < SIZE; j++) {
            puzzle >> sudoku.grid[i][j];
            if (sudoku.grid[i][j] == 0) {
                sudoku.locked[i][j] = false;
                sudoku.missingnum++;
                if (!firstmissloc) {
                    sudoku.firstmiss = { i,j };
                    firstmissloc = true;
                }
                sudoku.lastmiss = { i,j };
            }
            else {
                sudoku.locked[i][j] = true;
            }
        }
    }

}



int main() {
    SudokuPuzzle sudoku;
    loadPuzzle("puzzle.txt", sudoku); //loads the puzzle
    cout << "Sudoku puzzle loaded successfully\n";
    cout << "This is the sudoku puzzle:" << endl;
    printSudoku(sudoku);//print the unsolved puzzle
    cout << "Number of missing numbers:" << sudoku.missingnum << endl;
    cout << "First missing number: (" << sudoku.firstmiss.x << "," << sudoku.firstmiss.y << ")\n";
    cout << "Last missing number: (" << sudoku.lastmiss.x << "," << sudoku.lastmiss.y << ")\n";
    SudokuSolver solver;
    solver.Solver(sudoku);//Solve the puzzle
    cout << "Solved Sudoku puzzle:" << endl;
    printSudoku(sudoku);
    return 0;
}