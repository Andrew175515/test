#ifndef INC_2048_WINDOW_H
#define INC_2048_WINDOW_H

#include <windows.h>

#define BOARD_SIZE 4
#define CELL_SIZE 100
#define PADDING 10
#define BUTTON_HEIGHT 40
#define MIN_WINDOW_WIDTH (BOARD_SIZE * CELL_SIZE + (BOARD_SIZE + 1) * PADDING)
#define MIN_WINDOW_HEIGHT (MIN_WINDOW_WIDTH + BUTTON_HEIGHT + 3 * PADDING)

// 按钮ID定义
#define ID_RESET_BUTTON 1001
#define ID_EXIT_BUTTON 1002

#ifdef __cplusplus
extern "C" {
#endif

// 初始化游戏窗口
int init_window(HINSTANCE hInstance, int nCmdShow);

// 渲染4x4游戏棋盘
void render_board(int board[BOARD_SIZE][BOARD_SIZE]);

// 获取窗口句柄
HWND get_window_handle();

// 清理资源
void cleanup_window();

#ifdef __cplusplus
}
#endif

#endif //INC_2048_WINDOW_H
