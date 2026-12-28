#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <conio.h>


#define HEIGHT 20
#define WIDTH 10


#include <windows.h>

int score = 0;
static void resetCursor(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = {0, 0};
    SetConsoleCursorPosition(h, pos);
}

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

void rowsCheck(int board[HEIGHT][WIDTH]){
    for (int i = 0; i < HEIGHT; i++){
        int r = 0;
        for (int j = 0; j < WIDTH; j++){
            if (board[i][j] == 1){
                r++;
            }
        }
        if (r == WIDTH){
            score+=10;
            for (int p = 0; p < WIDTH; p++){
                board[i][p] = 0;
            }
        }
    }
}


void lockPiece(int board[HEIGHT][WIDTH], const struct Piece *piece) {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (piece->shape[r][c] == 0) {
                continue;
            }

            int row = piece->row + r;
            int col = piece->col + c;

            if (row >= 0 && row < HEIGHT && col >= 0 && col < WIDTH) {
                board[row][col] = piece->shape[r][c];
            }
        }
    }
    rowsCheck(board);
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

int canMove(const int board[HEIGHT][WIDTH], const struct Piece *piece, int dRow, int dCol) {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (piece->shape[r][c] == 0) {
                continue;
            }

            int nextRow = piece->row + r + dRow;
            int nextCol = piece->col + c + dCol;

            if (nextCol < 0 || nextCol >= WIDTH || nextRow >= HEIGHT) {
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
   

    const int TICK_MS = 30;
    const int FALL_EVERY_TICKS = 10; // падение примерно каждые 300 мс
    int fallTimer = 0;

    int board[HEIGHT][WIDTH] = {0};
    struct Piece current;
    spawnPiece(&current);

    system("cls");
    while (1) {
        while (_kbhit()) {
            int ch = _getch();

            if (ch == 0 || ch == 224) {
                int ext = _getch();
                if (ext == 75 && canMove(board, &current, 0, -1)) {       // влево
                    current.col--;
                } else if (ext == 77 && canMove(board, &current, 0, 1)) { // вправо
                    current.col++;
                } else if (ext == 80 && canMove(board, &current, 1, 0)) { // вниз
                    current.row++;
                    fallTimer = 0;
                }
            } else {
                if ((ch == 'a' || ch == 'A') && canMove(board, &current, 0, -1)) {
                    current.col--;
                } else if ((ch == 'd' || ch == 'D') && canMove(board, &current, 0, 1)) {
                    current.col++;
                } else if ((ch == 's' || ch == 'S') && canMove(board, &current, 1, 0)) {
                    current.row++;
                    fallTimer = 0;
                } else if (ch == 27) { // Esc — выход
                    goto done;
                }
            }
        }

        resetCursor();
        drawBoard(board, &current);
        fflush(stdout);

        Sleep(TICK_MS);
        fallTimer++;

        if (fallTimer >= FALL_EVERY_TICKS) {
            fallTimer = 0;
            if (canMove(board, &current, 1, 0)) {
                current.row++;
            } else {
                lockPiece(board, &current);
                spawnPiece(&current);
                if (!canMove(board, &current, 0, 0)) {
                    break; // новая фигура уже не влезает — конец игры
                }
            }
        }
        }
    done:
    printf("\n");
}
