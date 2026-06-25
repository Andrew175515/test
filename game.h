#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

#define BOARD_SIZE 4

// 游戏方向枚举
typedef enum {
    UP,    // 上
    DOWN,  // 下
    LEFT,  // 左
    RIGHT  // 右
} Direction;

#ifdef __cplusplus
extern "C" {
#endif

// 游戏初始化
void game_init(void);

// 重置游戏
void game_reset(void);

// 添加随机数字(2或4)
void add_random_tile(void);

// 处理输入方向
void game_process_input(Direction dir);

// 向上移动
bool move_up(void);

// 向下移动
bool move_down(void);

// 向左移动
bool move_left(void);

// 向右移动
bool move_right(void);

// 渲染游戏(控制台版本)
void game_render(void);

// 获取当前4x4棋盘状态
void game_get_board(int board[BOARD_SIZE][BOARD_SIZE]);

// 检查游戏是否结束
bool game_is_over(void);

// 检查游戏是否胜利(达到2048)
bool game_is_won(void);

#ifdef __cplusplus
}
#endif

#endif // GAME_H