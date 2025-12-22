/*****************
 * 
 * Includes
 * 
 *****************/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <pthread.h>
#include <stdatomic.h>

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
int setSolutionBoard(int[9][9], int);
void* checkIfSolutionIsCorrectWithThreadsCancel(void*);
void* checkIfSolutionIsCorrectWithThreadsExit(void*);

/***********************
 * 
 * Global variables
 * 
 ***********************/


_Atomic int counter = 0;
_Atomic pthread_t threadIDList[81] = {0};
_Atomic bool isInCancellationStatus = false;
_Atomic bool errorDetected = false;
bool stopCreatingThreads = false;
int createdThreads = 0;
const int threads = 4;


/*******************
 * 
 * Struct to be able to pass the board as a void*
 * 
 *******************/

struct sudokuBoard {
    int board[9][9];
};

/******************
 * 
 * Functions
 * 
 ******************/

int main(int agrc, char** argv){

    struct sudokuBoard solutionBoard;

    void* solutionBoardPtr = &solutionBoard;

    char* choice = "";

    printf("Do you want to check your own solution (1), or use a hardcoded solution (2) ?");
    fgets(choice, 2, stdin);
    atoi(choice);

    setSolutionBoard(solutionBoard.board, choice);


    if(threads > ((sizeof(solutionBoard.board[0])/sizeof(solutionBoard.board[0][0]))*(sizeof(solutionBoard.board)/sizeof(solutionBoard.board[0])))){
        printf("The number of threads exceeds the amount of numbers in the sudoku\n");
    }


    pthread_t* threadptr[threads];


    clock_t start = clock();

    for(int i = 0; i < threads; i++){
        if(!stopCreatingThreads){
            pthread_t thread;
            threadptr[i] = &thread;
            pthread_create(&thread, NULL, checkIfSolutionIsCorrectWithThreadsExit, solutionBoardPtr);
            printf("Created a thread with ID: %lu\n", thread);
            createdThreads++;
        }
    }

    for(int i = 0; i < createdThreads; i++){
        pthread_join(*threadptr[i], NULL);
    }

    clock_t difference = clock() - start;
    

    printf("Counter: %d\n", atomic_load(&counter));

    if(!errorDetected){
        printf("The solution is correct, it took %f ms to calculate with threads\n", (((float)difference*1000)/CLOCKS_PER_SEC));
    }else{
        printf("An error was detected and the solution is not correct\n");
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

int setSolutionBoard(int sudokuBoard[9][9], int choice){

    if(choice == 1){
        char* tempBoard = "";
        printf("Type your custom board underneath, type each number followed by a space from left to right (Do not press enter):\n");
        fgets(tempBoard, 162, stdin); // CONTINUE HERE
        
    }else if(choice == 2){
        int tempBoard[] = { 4, 3, 5, 7, 6, 8, 9, 1, 2, 
                            2, 6, 9, 1, 3, 5, 4, 7, 8, 
                            7, 8, 1, 2, 4, 9, 3, 5, 6, 
                            1, 2, 3, 4, 5, 6, 7, 8, 9, 
                            5, 9, 4, 8, 7, 1, 6, 2, 3, 
                            6, 7, 8, 3, 9, 2, 1, 4, 5, 
                            8, 5, 7, 9, 1, 3, 2, 6, 4, 
                            9, 1, 2, 6, 8, 4, 5, 3, 7, 
                            3, 4, 6, 5, 2, 7, 8, 9, 1 };
    }else{
        printf("Wrong argument into setSolutionBoard function\n");
        return -1;
    }
    int counter = 0;
    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            sudokuBoard[i][j] = tempBoard[counter];
            counter++;
        }
    }

    return 0;   
}

void* checkIfSolutionIsCorrectWithThreadsCancel(void* solutionBoardPtr){

    pthread_t thisThread = pthread_self();

    bool IDstored = false;
    int localCounter = 0;

    do{
        pthread_t availableSpot = 0;

        if(atomic_compare_exchange_weak(&threadIDList[localCounter], &availableSpot, thisThread)){
            printf("Thread ID is stored\n");
            IDstored = true;
        }
        localCounter++;
    }while(!IDstored);

    int current = 0;
    bool status = false;
    bool errorDetectedStatus = false;

    while((current = atomic_load(&counter)) < 81){
        if(atomic_load(&errorDetected)){
            printf("ID: %lu Another thread detected an error, waiting to be cancelled...\n", thisThread);
        }else if(atomic_compare_exchange_weak(&counter, &current, current + 1)){
            //printf("ThreadID: %lu added 1 to counter: %d\n", (unsigned long)thisThread, atomic_load(&counter));
            if(!(checkIfSolutionIsCorrect(((struct sudokuBoard*)solutionBoardPtr) -> board))){
                if(atomic_compare_exchange_weak(&isInCancellationStatus, &status, true)){
                    if(atomic_compare_exchange_weak(&errorDetected, &errorDetectedStatus, true));
                    printf("Cancellation status: %d\n", isInCancellationStatus);
                    printf("ThreadID: %lu detected a mistake, stopping all threads.\n", (unsigned long)thisThread);
                    stopCreatingThreads = true;
                    localCounter = 0;
                    do{
                        for(int i = 0; i < 81; i++){
                            if((!(threadIDList[i] == thisThread)) && (threadIDList[i] != 0)){
                                printf("Thread: %lu is going to cancel: %lu\n", thisThread, threadIDList[i]);
                                pthread_cancel(threadIDList[i]);
                                localCounter++;
                            }
                        }
                    }while(localCounter < threads-1);
                    printf("Exiting... : %lu\n", thisThread);
                    pthread_exit(NULL);
                }else{
                    printf("Another thread is in the cancellation procedure, going to sleep to be killed\n");
                }
            }
        }
    }



    return NULL;
}

void* checkIfSolutionIsCorrectWithThreadsExit(void* solutionBoardPtr){

    pthread_t thisThread = pthread_self();

    bool IDstored = false;
    int localCounter = 0;

    do{
        pthread_t availableSpot = 0;

        if(atomic_compare_exchange_weak(&threadIDList[localCounter], &availableSpot, thisThread)){
            printf("Thread ID is stored\n");
            IDstored = true;
        }
        localCounter++;
    }while(!IDstored);

    int current = 0;
    bool status = false;
    bool errorDetectedStatus = false;

    while((current = atomic_load(&counter)) < 81){
        if(atomic_load(&errorDetected)){
            printf("Error detected, exiting... ID: %lu\n", thisThread);
            pthread_exit(NULL);
        }else if(atomic_compare_exchange_weak(&counter, &current, current + 1)){
            if(!(checkIfSolutionIsCorrect(((struct sudokuBoard*)solutionBoardPtr) -> board))){
                if(atomic_compare_exchange_weak(&isInCancellationStatus, &status, true)){
                    if(atomic_compare_exchange_weak(&errorDetected, &errorDetectedStatus, true));
                    printf("Cancellation status: %d\n", isInCancellationStatus);
                    printf("ThreadID: %lu detected a mistake, stopping all threads.\n", (unsigned long)thisThread);
                    stopCreatingThreads = true;
                    printf("Exiting... : %lu\n", thisThread);
                    pthread_exit(NULL);
                }else{
                    printf("Another thread is in the cancellation procedure, going to sleep to be killed\n");
                }
            }
        }
    }

    return NULL;
}