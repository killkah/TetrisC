#include <stdio.h>
#include <string.h>
#include <windows.h>

#define HEIGHT 20
#define WIDTH 10

struct Piece
{
    int shape[4][4];
    int row;
    int col;
};


void drawBoard(const int board[HEIGHT][WIDTH], const struct Piece *piece){

    
    printf("+----------+");
    printf("\n");
    for (int i = 0; i < HEIGHT; i++){
        printf("|");
        for (int j = 0; j < WIDTH; j++){
            int r = i - piece->row;
            int c = j - piece->col;
    
            int isPieceCell = 0;
            int hasPiece = (piece != NULL && r >= 0 && r < 4 && c >= 0 && c < 4 && piece->shape[r][c] != 0);
            if (hasPiece || board[i][j] != 0) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("|\n");
        
    }
    printf("+----------+\n");
    
}

void spawnPiece(struct Piece *piece){
    memset(piece->shape, 0, sizeof(piece->shape));
    piece->shape[0][0] = 1;
    piece->shape[0][1] = 1;
    piece->shape[1][0] = 1;
    piece->shape[1][1] = 1;
    piece->row = 0;
    piece->col = WIDTH / 2 - 1;
}

int canMove(const int board[HEIGHT][WIDTH], const struct Piece *piece, int dRow, int dCol){
    for(int r = 0; r < 4; r++){
        for(int c = 0; c < 4; c++){
            int nextRow = piece->row + r + dRow;
            int nextCol = piece->col + c + dCol;

            if (nextCol < 0 || nextCol >= WIDTH || nextRow >= HEIGHT){
                return 0;
            }
            if (nextRow >= 0 && board[nextRow][nextCol] != 0) {
                return 0;
            }
        }
    }
    return 1;
}

int main(){

    int board[HEIGHT][WIDTH] = {0};
    struct Piece current = {0};

    while (1) {
        COORD pos = {0, 0};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
        drawBoard(board, &current);
        Sleep(300);

        if (canMove(board, &current, 1, 0)) {
        current.row++;
        } else {
            spawnPiece(&current);
        }
    }
}
