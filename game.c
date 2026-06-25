#include "game.h"
#include <stdlib.h>
#include <time.h>

#define WIN_VALUE 2048

// 前向声明
static void check_game_state();

static int board[BOARD_SIZE][BOARD_SIZE];
static bool game_over = false;
static bool won = false;

// 初始化游戏
void game_init() {
    srand(time(NULL));
    game_reset();
}

// 重置游戏
void game_reset() {
    game_over = false;
    won = false;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }
    add_random_tile();
    add_random_tile();
}

// 添加随机数字
void add_random_tile() {
    int empty[BOARD_SIZE*BOARD_SIZE][2];
    int count = 0;
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                empty[count][0] = i;
                empty[count][1] = j;
                count++;
            }
        }
    }
    
    if (count > 0) {
        int pos = rand() % count;
        board[empty[pos][0]][empty[pos][1]] = (rand() % 10 == 0) ? 4 : 2;
    }
}

// 处理输入
void game_process_input(Direction dir) {
    if (game_over || won) return;
    
    bool moved = false;
    switch (dir) {
        case UP:    moved = move_up(); break;
        case DOWN:  moved = move_down(); break;
        case LEFT:  moved = move_left(); break;
        case RIGHT: moved = move_right(); break;
    }
    
    if (moved) {
        add_random_tile();
        check_game_state();
    }
}

// 向上移动
bool move_up() {
    bool moved = false;
    for (int j = 0; j < BOARD_SIZE; j++) {
        for (int i = 1; i < BOARD_SIZE; i++) {
            if (board[i][j] != 0) {
                int k = i;
                while (k > 0 && board[k-1][j] == 0) {
                    board[k-1][j] = board[k][j];
                    board[k][j] = 0;
                    k--;
                    moved = true;
                }
                if (k > 0 && board[k-1][j] == board[k][j]) {
                    board[k-1][j] *= 2;
                    board[k][j] = 0;
                    moved = true;
                    if (board[k-1][j] == WIN_VALUE) won = true;
                }
            }
        }
    }
    return moved;
}

// 向下移动
bool move_down() {
    bool moved = false;
    for (int j = 0; j < BOARD_SIZE; j++) {
        for (int i = BOARD_SIZE-2; i >= 0; i--) {
            if (board[i][j] != 0) {
                int k = i;
                while (k < BOARD_SIZE-1 && board[k+1][j] == 0) {
                    board[k+1][j] = board[k][j];
                    board[k][j] = 0;
                    k++;
                    moved = true;
                }
                if (k < BOARD_SIZE-1 && board[k+1][j] == board[k][j]) {
                    board[k+1][j] *= 2;
                    board[k][j] = 0;
                    moved = true;
                    if (board[k+1][j] == WIN_VALUE) won = true;
                }
            }
        }
    }
    return moved;
}

// 向左移动
bool move_left() {
    bool moved = false;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 1; j < BOARD_SIZE; j++) {
            if (board[i][j] != 0) {
                int k = j;
                while (k > 0 && board[i][k-1] == 0) {
                    board[i][k-1] = board[i][k];
                    board[i][k] = 0;
                    k--;
                    moved = true;
                }
                if (k > 0 && board[i][k-1] == board[i][k]) {
                    board[i][k-1] *= 2;
                    board[i][k] = 0;
                    moved = true;
                    if (board[i][k-1] == WIN_VALUE) won = true;
                }
            }
        }
    }
    return moved;
}

// 向右移动
bool move_right() {
    bool moved = false;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = BOARD_SIZE-2; j >= 0; j--) {
            if (board[i][j] != 0) {
                int k = j;
                while (k < BOARD_SIZE-1 && board[i][k+1] == 0) {
                    board[i][k+1] = board[i][k];
                    board[i][k] = 0;
                    k++;
                    moved = true;
                }
                if (k < BOARD_SIZE-1 && board[i][k+1] == board[i][k]) {
                    board[i][k+1] *= 2;
                    board[i][k] = 0;
                    moved = true;
                    if (board[i][k+1] == WIN_VALUE) won = true;
                }
            }
        }
    }
    return moved;
}

// 检查游戏状态
static void check_game_state() {
    if (won) return;
    
    // 检查空格
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) return;
        }
    }
    
    // 检查可合并
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i < BOARD_SIZE-1 && board[i][j] == board[i+1][j]) ||
                (j < BOARD_SIZE-1 && board[i][j] == board[i][j+1])) {
                return;
            }
        }
    }
    
    game_over = true;
}


// 获取当前棋盘状态
void game_get_board(int out_board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            out_board[i][j] = board[i][j];
        }
    }
}

// 游戏状态检查
bool game_is_over() { return game_over; }
bool game_is_won() { return won; }
