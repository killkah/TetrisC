#include <stdio.h>

#define HEIGHT 20
#define WIDTH 10

void drawBoard(const int board[HEIGHT][WIDTH]){
    printf("+----------+");
    printf("\n");
    for (int i = 0; i < HEIGHT; i++){
        printf("|");
        for (int j = 0; j < WIDTH; j++){
            if (board[i][j] == 0){
                printf(".");
            }
            else{
                printf("#");
            }
        }
        printf("|");
        printf("\n");
    }
    printf("+----------+");
    printf("\n");
}

int main(){

    int board[HEIGHT][WIDTH] = {0};
    drawBoard(board);
    return 0;
}
