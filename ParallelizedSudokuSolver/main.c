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

    //Initializing the board
    struct sudokuBoard solutionBoard;

    //Has to create a pointer to the board since pthread only accepts pointers as arguments which lets all the threads work from the same sudokuboard and use less memory
    void* solutionBoardPtr = &solutionBoard;

    //Planned on implementing giving the user the choice to give a board or use a predefined
    char* choice = malloc(2 * sizeof(char));
    int choiceNum = 0;

    printf("Do you want to check your own solution (1), or use a hardcoded solution (2) ?\nUse option 2 since using your own solution is not implemented yet\n");
    fgets(choice, 2, stdin);
    choiceNum = atoi(choice); //Convert the choice from string to integer

    setSolutionBoard(solutionBoard.board, choiceNum);   //The board is being set with numbers

    //Checks if the number of threads exceeds the amount of numbers in the board
    if(threads > ((sizeof(solutionBoard.board[0])/sizeof(solutionBoard.board[0][0]))*(sizeof(solutionBoard.board)/sizeof(solutionBoard.board[0])))){
        printf("The number of threads exceeds the amount of numbers in the sudoku\n");
    }

    //Initializing a pointer array to store the pointer ID to later join the threads
    pthread_t* threadptr[threads];

    //Storing the amount returned by clock()
    clock_t start = clock();

    //Loop for starting the threads
    for(int i = 0; i < threads; i++){
        if(!stopCreatingThreads){
            pthread_t thread; //Declaring a thread variable to be used in thread creation
            threadptr[i] = &thread;
            pthread_create(&thread, NULL, checkIfSolutionIsCorrectWithThreadsExit, solutionBoardPtr);   //Creating the thread passing the function name and the pointer to the sudokuboard
            printf("Created a thread with ID: %lu\n", thread);
            createdThreads++;
        }
    }

    for(int i = 0; i < createdThreads; i++){
        pthread_join(*threadptr[i], NULL); //Joining the threads using the ID of each thread stored earlier
    }

    clock_t difference = clock() - start; //Using the difference in the return of clock() to determine the time used

    if(!errorDetected){
        printf("The solution is correct, it took %f ms to calculate with threads\n", (((float)difference*1000)/CLOCKS_PER_SEC));
    }else{
        printf("An error was detected and the solution is not correct\n");
    }

    printBoard(solutionBoard.board);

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
    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            if(!checkIfValid(solutionBoard, i, j, solutionBoard[i][j])){
                printf("Not correct at row: %d col: %d number: %d\n", i, j, solutionBoard[i][j]);
                return false;
            }
        }
    }
    return true;
}

int setSolutionBoard(int sudokuBoard[9][9], int choice){

    //Choice 1 is to let the user set the board
    if(choice == 1){
        printf("Option to be implemented, please use option 2 to use a predefined board\n");
        char* tempBoard = malloc(162 * sizeof(char));
        printf("Type your custom board underneath, type each number followed by a space from left to right (Do not press enter):\n");
        fgets(tempBoard, 162, stdin); // CONTINUE HERE FOR IMPLEMENTATION

    //Choice 2 is to set a predefined board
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

        int localCounter = 0;

        //Sets the board
        for(int i = 0; i < 9; i++){
            for(int j = 0; j < 9; j++){
                sudokuBoard[i][j] = tempBoard[localCounter]; // Change this to switch between hardcoded solutions
                localCounter++;
            }
        }
    }else{
        printf("Wrong argument into setSolutionBoard function\n");
        return -1;
    }

    return 0;   
}

//Created two approaches, one where the thread that detects an error cancels the other threads and one where the thread that detects an error sets a flag and the other threads exits
//I have found that the best and cleanest approach is the one where the threads exits themselves.

void* checkIfSolutionIsCorrectWithThreadsCancel(void* solutionBoardPtr){

    pthread_t thisThread = pthread_self(); //Store their own thread ID

    bool IDstored = false;
    int localCounter = 0;

    do{
        pthread_t availableSpot = 0; // the number 0 marks an available spot in the thread ID list

        if(atomic_compare_exchange_weak(&threadIDList[localCounter], &availableSpot, thisThread)){ //Store the thread ID to the 
            printf("Thread ID is stored\n");
            IDstored = true;
        }
        localCounter++;
    }while((!IDstored) && (localCounter <= 81));

    if(localCounter > 81){
        printf("Thread %lu could not store the ID to threadIDList\n", thisThread);
        return NULL;
    }

    int current = 0;
    bool status = false;
    bool errorDetectedStatus = false;

    while((current = atomic_load(&counter)) < 81){
        if(atomic_load(&errorDetected)){ //Doesn't continue if a thread has detected an error
            printf("ID: %lu Another thread detected an error, waiting to be cancelled...\n", thisThread);
        }else if(atomic_compare_exchange_weak(&counter, &current, current + 1)){ //Increment the position of the board to be checked, if the counter is not what it expects it returns false
            if(!(checkIfSolutionIsCorrect(((struct sudokuBoard*)solutionBoardPtr) -> board))){ //Enters if the thread detects if the number is not correct for a solution
                if(atomic_compare_exchange_weak(&isInCancellationStatus, &status, true)){ //Sets cancellation status to true and enters if it was false
                    if(atomic_compare_exchange_weak(&errorDetected, &errorDetectedStatus, true)); //Sets error status to true and enters if it was false
                    printf("Cancellation status: %d\n", isInCancellationStatus);
                    printf("ThreadID: %lu detected a mistake, stopping all threads.\n", (unsigned long)thisThread);
                    stopCreatingThreads = true;
                    localCounter = 0;
                    do{
                        //Loop to cancel the other threads
                        for(int i = 0; i < 81; i++){
                            if((!(threadIDList[i] == thisThread)) && (threadIDList[i] != 0)){
                                printf("Thread: %lu is going to cancel: %lu\n", thisThread, threadIDList[i]);
                                pthread_cancel(threadIDList[i]); //This tells the other threads to cancel when it is safe to do so
                                localCounter++;
                            }
                        }
                    }while(localCounter < threads-1);
                    printf("Exiting... : %lu\n", thisThread);
                    pthread_exit(NULL);
                }else{
                    printf("Another thread is in the cancellation procedure, waiting to be killed\n");
                }
            }
        }
    }



    return NULL;
}

void* checkIfSolutionIsCorrectWithThreadsExit(void* solutionBoardPtr){

    pthread_t thisThread = pthread_self();  //Store their own thread ID

    bool IDstored = false;
    int localCounter = 0;

    do{
        pthread_t availableSpot = 0; // the number 0 marks an available spot in the thread ID list

        if(atomic_compare_exchange_weak(&threadIDList[localCounter], &availableSpot, thisThread)){ //Store the thread ID to the 
            printf("Thread ID is stored\n");
            IDstored = true;
        }
        localCounter++;
    }while((!IDstored) && (localCounter <= 81));

    if(localCounter > 81){
        printf("Thread %lu could not store the ID to threadIDList\n", thisThread);
        return NULL;
    }

    int current = 0;
    bool status = false;
    bool errorDetectedStatus = false;

    while((current = atomic_load(&counter)) < 81){
        if(atomic_load(&errorDetected)){ //Doesn't continue if a thread has detected an error
            printf("Error detected, exiting... ID: %lu\n", thisThread);
            pthread_exit(NULL); //Thread terminates
        }else if(atomic_compare_exchange_weak(&counter, &current, current + 1)){ //Increment the position of the board to be checked, if the counter is not what it expects it returns false
            if(!(checkIfSolutionIsCorrect(((struct sudokuBoard*)solutionBoardPtr) -> board))){ //Enters if the thread detects if the number is not correct for a solution
                if(atomic_compare_exchange_weak(&isInCancellationStatus, &status, true)){ //Sets cancellation status to true and enters if it was false
                    if(atomic_compare_exchange_weak(&errorDetected, &errorDetectedStatus, true));//Sets error status to true and enters if it was false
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