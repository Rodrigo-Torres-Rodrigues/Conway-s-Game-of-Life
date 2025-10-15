/*Conway's game of life recreated in C language

07/10/2025 | 10:30*/

#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>

int askSizeBoard();
void initializeAllFalse(int sizeBoard, bool (*board)[sizeBoard]);
void showBoard(int size, bool board[][size]);
void initializeGameWithUser(int size, bool (*board)[size]);
void simulate(int size, bool (*board)[size], bool (*boardCopy)[size]);
bool cellIsDeadOrAlive(int size, bool board[size][size], int i, int j);
void copyBoardCopyIntoOriginalBoard(int size, bool (*board)[size], bool boardCopy[size][size]);

int main(){
    int sizeBoard = askSizeBoard();
    bool gameBoard[sizeBoard][sizeBoard], gameBoardCopy[sizeBoard][sizeBoard];

    initializeAllFalse(sizeBoard, gameBoard);

    initializeGameWithUser(sizeBoard, gameBoard);

    do{
    system("clear || cls");
    showBoard(sizeBoard, gameBoard);
    simulate(sizeBoard, gameBoard, gameBoardCopy);
    copyBoardCopyIntoOriginalBoard(sizeBoard, gameBoard, gameBoardCopy);

    }while(true);


    return 0;
}

int askSizeBoard(){
    int size;

    printf("Type the size that you want the board to be: ");
    scanf("%d", &size);

    return size;
}

void initializeAllFalse(int sizeBoard, bool (*board)[sizeBoard]){
    int i, j;

    for(i = 0; i < sizeBoard; i++){
        for(j = 0; j < sizeBoard; j++){

            *(board[i] + j) = false;
            
        }
    }

}

void showBoard(int size, bool board[][size]){
    int i, j;

    printf("\n\n    ");

    for(i = 0; i < size; i++){
        printf("%d ", i + 1);
    }

    printf("\n    ");

    for(i = 0; i < size; i++){
        printf("- ");
    }

    for(i = 0; i < size; i++){

        printf("\n%d | ", i + 1);

        for(j = 0; j < size; j++){

            printf("%d ", board[i][j]);

        }

    }
}

void initializeGameWithUser(int size, bool (*board)[size]){
    int cordX = 0, cordY = 0;

    do{

        if(*(board[cordX - 1] + cordY - 1) == false){
            *(board[cordX - 1] + cordY - 1) = true;

        }else{
            *(board[cordX - 1] + cordY - 1) = false;

        }

        system("clear || cls");
        showBoard(size, board);

        printf("\nType the coordinates that you want to change the value in the board (separate with space).\nOR type '0 0' if you want to start the simulation:\n");
        scanf("%d %d", &cordX, &cordY);

    }while(cordX != 0 || cordY != 0);
}

void simulate(int size, bool (*board)[size], bool (*boardCopy)[size]){
    int i, j;

    for(i = 0; i < size; i++){
        for(j = 0; j < size; j++){
            *(boardCopy[i] + j) = cellIsDeadOrAlive(size, board, i, j);
        }
    }

    printf("\n\nDo you want to continue the simulation (press enter):");
    getchar();

}

bool cellIsDeadOrAlive(int size, bool board[size][size], int i, int j){
    int neighbors = board[i - 1][j - 1] + board[i - 1][j] + board[i - 1][j + 1] +
                    board[i][j - 1]              +          board[i][j + 1] + 
                    board[i + 1][j -1]  + board[i + 1][j] + board[i + 1][j + 1];

    if(board[i][j] == true){

        switch(neighbors){
            case 2:
            return true;

            case 3:
            return true;

            default:
            return false;
        }

    }else{

        switch(neighbors){
            case 3:
            return true;

            default:
            return false;
        }
    }
}

void copyBoardCopyIntoOriginalBoard(int size, bool (*board)[size], bool boardCopy[size][size]){
    int i, j;

    for(i = 1; i < size; i++){
        for(j = 1; j < size; j++){
            *(board[i] + j) = boardCopy[i][j];
        }
    }

}