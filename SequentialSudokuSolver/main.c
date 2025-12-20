#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>


int setBoardEasy(int[9][9]);
int setBoardMedium(int[9][9]);
int setBoardHard(int[9][9]);
int printBoard(int[9][9]);
bool solveSudokuBoard(int[9][9]);
bool findEmptyLocation(int[9][9], int*, int*);
bool checkIfValid(int[9][9], int, int, int);
bool checkIfSolutionIsCorrect(int[9][9]);
int setSolutionBoard(int[9][9]);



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

    /*
    setBoardHard(sudokuBoard);
    printf("Original board:\n");
    printBoard(sudokuBoard);

    clock_t start = clock();
    if(solveSudokuBoard(sudokuBoard)){
        clock_t difference = clock() - start;
        float msec = ((difference * 1000) / CLOCKS_PER_SEC);
        printf("The sudoku board is solved!:\n");
        printBoard(sudokuBoard);
        printf("Time to solve: %f, ticks: %ld\n", msec, (long)difference);
    }else{
        printf("The board could not be solved\n");
    }
    */

    setSolutionBoard(sudokuBoard);
    clock_t start = clock();
    if(checkIfSolutionIsCorrect(sudokuBoard)){
        clock_t difference = clock() - start;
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
        if((!i == col)){
            if(sudokuBoard[row][i] == num){
                return false;
            }
        }
    }

    //Check column
    for(int i = 0; i < 9; i++){
        if((!i == row)){
            if(sudokuBoard[i][col] == num){
                return false;
            }
        }
    }

    //Check the 3x3
    int startRow = row - row % 3;
    int startCol = col - col % 3;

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
    int counter = 0;
    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            sudokuBoard[i][j] = tempBoard[counter];
            counter++;
        }
    }

    return 0;   
}