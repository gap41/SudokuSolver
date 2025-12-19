#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


int setBoardEasy(int[9][9]);
int setBoardMedium(int[9][9]);
int setBoardHard(int[9][9]);
int printBoard(int[9][9]);
bool solveSudokuBoard(int[9][9]);
bool findEmptyLocation(int[9][9], int*, int*);
bool checkIfValid(int[9][9], int, int, int);



int main(int agrc, char** argv){

    /*
    int sudokuBoard[9][9] = {0};

    int r = 0;

    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            r = (rand() % 9)+1;
            sudokuBoard[i][j] = r;
        }
    }
        */

    int sudokuBoard[9][9] = {0};
    setBoardHard(sudokuBoard);

    printf("Original board:\n");
    printBoard(sudokuBoard);


    if(solveSudokuBoard(sudokuBoard)){
        printf("The sudoku board is solved!:\n");
        printBoard(sudokuBoard);
    }else{
        printf("The board could not be solved\n");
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

bool checkIfValid(int sudokuBoard[9][9], int row, int col, int num){

    //Check row
    for(int i = 0; i < 9; i++){
        if(sudokuBoard[row][i] == num){
            return false;
        }
    }

    //Check column
    for(int i = 0; i < 9; i++){
        if(sudokuBoard[i][col] == num){
            return false;
        }
    }

    //Check the 3x3
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            if(sudokuBoard[i + startRow][j + startCol] == num){
                return false;
            }
        }
    }


}