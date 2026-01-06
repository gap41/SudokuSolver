/********
 * 
 * This program also includes a sudokusolver and a sudoku checker, the program only checks a solution, but the functions allow for a sudoku to be solved
 * 
 ********/


/*****************
 * 
 * Includes
 * 
 *****************/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

/*****************
 * 
 * Prototypes
 * 
 *****************/

int setBoardEasy(int[9][9]);
int setBoardMedium(int[9][9]);
int setBoardHard(int[9][9]);
int printBoard(int[9][9]);
bool solveSudokuBoard(int[9][9]);
bool findEmptyLocation(int[9][9], int*, int*);
bool checkIfValid(int[9][9], int, int, int);
bool checkIfSolutionIsCorrect(int[9][9]);
int setSolutionBoard(int[9][9]);

/******************
 * 
 * Functions
 * 
 ******************/

int main(int agrc, char** argv){
    
    //Initializing the board and sets it to zero's
    int sudokuBoard[9][9] = {0};

    setSolutionBoard(sudokuBoard);

    //Storing the amount returned by clock()
    clock_t start = clock();
    if(checkIfSolutionIsCorrect(sudokuBoard)){
        clock_t difference = clock() - start; //Using the difference in the return of clock() to determine the time used
        printf("The solution is correct, it took %f ms to check\n", (((float)difference*1000)/CLOCKS_PER_SEC));
    }else{
        printf("The solution is not correct\n");
    }

    return 0;
}

int printBoard(int sudokuBoard[9][9]){

    for(int row = 0; row < 9; row++){
        if((row%3) == 0){
            printf("+-------+-------+-------+\n");
        }
        for(int col = 0; col < 9; col++){
            if((col%3) == 0){
                printf("| ");
            }
            printf("%d ", sudokuBoard[row][col]);
        }
        printf("|\n");
    }
    printf("+-------+-------+-------+\n");

    return 0;
}

int setBoardEasy(int sudokuBoard[9][9]){
    int tempBoard[] = { 5, 3, 0, 0, 7, 0, 0, 0, 0,
                        6, 0, 0, 1, 9, 5, 0, 0, 0,
                        0, 9, 8, 0, 0, 0, 0, 6, 0,
                        8, 0, 0, 0, 6, 0, 0, 0, 3,
                        4, 0, 0, 8, 0, 3, 0, 0, 1,
                        7, 0, 0, 0, 2, 0, 0, 0, 6,
                        0, 6, 0, 0, 0, 0, 2, 8, 0,
                        0, 0, 0, 4, 1, 9, 0, 0, 5,
                        0, 0, 0, 0, 8, 0, 0, 7, 9};


    int counter = 0;
    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            sudokuBoard[i][j] = tempBoard[counter];
            counter++;
        }
    }

    return 0;
}

int setBoardMedium(int sudokuBoard[9][9]){
    int tempBoard[] = { 0, 6, 0, 1, 0, 4, 0, 5, 0,
                        0, 0, 8, 3, 0, 5, 6, 0, 0,
                        2, 0, 0, 0, 0, 0, 0, 0, 1,
                        8, 0, 0, 4, 0, 7, 0, 0, 6,
                        0, 0, 6, 0, 0, 0, 3, 0, 0,
                        7, 0, 0, 9, 0, 1, 0, 0, 4,
                        5, 0, 0, 0, 0, 0, 0, 0, 2,
                        0, 0, 7, 2, 0, 6, 9, 0, 0,
                        0, 4, 0, 5, 0, 8, 0, 7, 0};
    int counter = 0;
    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            sudokuBoard[i][j] = tempBoard[counter];
            counter++;
        }
    }

    return 0;
}

int setBoardHard(int sudokuBoard[9][9]){
    int tempBoard[] = { 0, 0, 0, 0, 0, 0, 0, 1, 2,
                        0, 0, 0, 0, 3, 5, 0, 0, 0,
                        0, 0, 1, 0, 0, 0, 0, 0, 0,
                        0, 0, 0, 0, 0, 0, 0, 0, 0,
                        0, 0, 0, 0, 7, 0, 0, 0, 0,
                        0, 0, 0, 0, 0, 0, 0, 0, 0,
                        0, 0, 0, 0, 0, 0, 2, 0, 0,
                        0, 0, 0, 6, 0, 0, 0, 0, 0,
                        3, 4, 0, 0, 0, 0, 0, 0, 0};
    int counter = 0;
    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            sudokuBoard[i][j] = tempBoard[counter];
            counter++;
        }
    }

    return 0;
}

//Solve the sudoku with recursion
bool solveSudokuBoard(int sudokuBoard[9][9]){
    int row, col;

    if(!findEmptyLocation(sudokuBoard, &row, &col)){
        return true; // The board is solved
    }

    for(int num = 1; num < 10; num++){
        if(checkIfValid(sudokuBoard, row, col, num)){
            sudokuBoard[row][col] = num;
            if (solveSudokuBoard(sudokuBoard)){
                return true;
            }

            sudokuBoard[row][col] = 0;
        }
    }

    return false;

}

//Find the location of an empty space, marked as 0 on the board
bool findEmptyLocation(int sudokuBoard[9][9], int* row, int* col){
    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            if(sudokuBoard[i][j] == 0){
                *row = i;
                *col = j;
                return true;
            }
        }
    }
    return false;
}
//Check if the row, column and 3x3 grid contains the same number as the one being passed
bool checkIfValid(int sudokuBoard[9][9], int row, int col, int num){

    //Check row
    for(int i = 0; i < 9; i++){
        if((!(i == col))){
            if(sudokuBoard[row][i] == num){
                return false;
            }
        }
    }

    //Check column
    for(int i = 0; i < 9; i++){
        if((!(i == row))){
            if(sudokuBoard[i][col] == num){
                return false;
            }
        }
    }

    //Calculate the location of the beginning of the grid
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    //Check the 3x3 grid
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            if(!((i + startRow) == row && (j + startCol) == col)){
                if(sudokuBoard[i + startRow][j + startCol] == num){
                    return false;
                }
            }
        }
    }

    return true;


}

bool checkIfSolutionIsCorrect(int solutionBoard[9][9]){
    int temp = 0;
    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            temp = solutionBoard[i][j];
            if(!checkIfValid(solutionBoard, i, j, temp)){
                printf("Not correct at row: %d col: %d number: %d\n", i, j, temp);
                return false;
            }
        }
    }
    return true;
}

int setSolutionBoard(int sudokuBoard[9][9]){
    int tempBoard[] = { 4, 3, 5, 7, 6, 8, 9, 1, 2, 
                        2, 6, 9, 1, 3, 5, 4, 7, 8, 
                        7, 8, 1, 2, 4, 9, 3, 5, 6, 
                        1, 2, 3, 4, 5, 6, 7, 8, 9, 
                        5, 9, 4, 8, 7, 1, 6, 2, 3, 
                        6, 7, 8, 3, 9, 2, 1, 4, 5, 
                        8, 5, 7, 9, 1, 3, 2, 6, 4, 
                        9, 1, 2, 6, 8, 4, 5, 3, 7, 
                        3, 4, 6, 5, 2, 7, 8, 9, 1 };

    
    int tempBoard2[] = {9, 6, 3, 1, 7, 4, 2, 5, 8,
                        1, 7, 8, 3, 2, 5, 6, 4, 9,
                        2, 5, 4, 6, 8, 9, 7, 3, 1,
                        8, 2, 1, 4, 3, 7, 5, 9, 6,
                        4, 9, 6, 8, 5, 2, 3, 1, 7,
                        7, 3, 5, 9, 6, 1, 8, 2, 4,
                        5, 8, 9, 7, 1, 3, 4, 6, 2,
                        3, 1, 7, 2, 4, 6, 9, 8, 5,
                        6, 4, 2, 5, 9, 8, 1, 7, 3};
                        
    int tempBoard3[] = {5, 3, 4, 6, 7, 8, 9, 1, 2, 
                        6, 7, 2, 1, 9, 5, 3, 4, 8, 
                        1, 9, 8, 3, 4, 2, 5, 6, 7, 
                        8, 5, 9, 7, 6, 1, 4, 2, 3, 
                        4, 2, 6, 8, 5, 3, 7, 9, 1, 
                        7, 1, 3, 9, 2, 4, 8, 5, 6, 
                        9, 6, 1, 5, 3, 7, 2, 8, 4, 
                        2, 8, 7, 4, 1, 9, 6, 3, 5, 
                        3, 4, 5, 2, 8, 6, 1, 7, 9};

    int counter = 0;

    //Sets the board
    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            sudokuBoard[i][j] = tempBoard[counter]; // Change this to switch between hardcoded solutions
            counter++;
        }
    }

    return 0;   
}