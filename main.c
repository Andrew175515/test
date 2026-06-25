#include "game.h"
#include "window.h"
#include <windows.h>

// 游戏主函数，处理游戏初始化、渲染、用户输入和游戏结束逻辑
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // 初始化游戏
    game_init();

    // 初始化窗口
    if (!init_window(hInstance, nCmdShow)) {
        MessageBox(NULL, "初始化窗口失败！", "错误", MB_OK | MB_ICONERROR);
        return 1;
    }

    // 获取初始棋盘状态并渲染
    int board[BOARD_SIZE][BOARD_SIZE];
    game_get_board(board);
    render_board(board);

    // 消息循环
    MSG msg = {0};
    while (msg.message != WM_QUIT) {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);

            // 处理键盘输入
            if (msg.message == WM_KEYDOWN) {
                bool moved = false;
                switch (msg.wParam) {
                    case VK_UP:    game_process_input(UP); moved = true; break;
                    case VK_DOWN:  game_process_input(DOWN); moved = true; break;
                    case VK_LEFT:  game_process_input(LEFT); moved = true; break;
                    case VK_RIGHT: game_process_input(RIGHT); moved = true; break;
                    case 'R':      game_reset(); moved = true; break;
                    case 'Q':      PostQuitMessage(0); break;
                    default: break;
                }

                if (moved) {
                    game_get_board(board);
                    render_board(board);

                    if (game_is_over() || game_is_won()) {
                        Sleep(2000);
                        PostQuitMessage(0);
                    }
                }
            }
        } else {
            // 空闲处理
            Sleep(1);
        }
    }

    cleanup_window();
    return 0;
}
