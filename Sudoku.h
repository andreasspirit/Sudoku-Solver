#define SIZE 9
#include <iostream>
#include <fstream>

using namespace std;
//structure that presents the Stack data structure and it is used for backtracking
template <typename T>
struct Stack {
    T _data[SIZE];
    unsigned int _top = 0;

    bool isEmpty() {
        return _top == 0;
    }

    bool isFull() {
        return _top == SIZE;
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
        return T();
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
    unsigned short x;
    unsigned short y;
};


struct SudokuPuzzle {
    unsigned short row;
    unsigned short col;
    unsigned short grid[SIZE][SIZE];
    bool locked[SIZE][SIZE];
    unsigned short missingnum;
    Coordinates firstmiss;
    Coordinates lastmiss;


    //Constructor //to define the variables of the function
    SudokuPuzzle() {
        row = SIZE;
        col = SIZE;
        missingnum = 0;

        for (size_t i = 0; i < SIZE; i++) {

            for (size_t j = 0; j < SIZE; i++) {
                grid[row][col] = 0;
                locked[row][col] = false;
            }
        }
    }
};

void printSudoku(SudokuPuzzle& sudoku) {
    for (unsigned short i = 0; i < SIZE; i++) {
        for (unsigned short j = 0; j < SIZE; j++) {
            cout << sudoku.grid[i][j] << " ";
        }
        cout << endl;
    }
}
    //Implement 3 functions for the 3 sudoku Constrains
    bool rowcon(SudokuPuzzle & sudoku, unsigned short row, unsigned short num) {
        for (unsigned short col = 0; col < SIZE; col++) {
            if (sudoku.grid[row][col] == num) {
                return false;
            }
        }
        return true;

    }
    bool colcon(SudokuPuzzle & sudoku, unsigned short col, unsigned short num) {
        for (unsigned short row = 0; row < SIZE; row++) {
            if (sudoku.grid[row][col] == num) {
                return false;
            }
        }
        return true;

    }
    bool boxcon(SudokuPuzzle & sudoku, unsigned short row, unsigned short col, unsigned short num) {
        int startrow = row - row % 3;
        int startcol = col - col % 3;
        for (unsigned short i = startrow; i < startrow+3; i++) {
            for (unsigned short j = startcol; j < startcol+3; j++) {
                if (sudoku.grid[i][j] == num) {
                    return false;
                }
            }
        }
        return true;
    }
    


    struct SudokuSolver {
        SudokuPuzzle puzzle;
        unsigned short steps = 0;
        Stack < Coordinates > backtrackStack;
    };