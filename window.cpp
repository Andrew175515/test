// 确保正确处理UTF-8字符串
//#pragma execution_character_set("utf-8") //使用的宽字符，不需要这个

#include "window.h"
#include "game.h"
#include <stdio.h>
#include <math.h>

// 全局变量
static HWND g_hWnd = NULL;
static HDC g_hdc = NULL;
static int g_board[BOARD_SIZE][BOARD_SIZE] = {0};
static int g_windowWidth = MIN_WINDOW_WIDTH;
static int g_windowHeight = MIN_WINDOW_HEIGHT;

// 不同数字方块的颜色定义
const COLORREF EMPTY_COLOR = RGB(205, 193, 180);
const COLORREF BACKGROUND_COLOR = RGB(187, 173, 160);
const COLORREF TEXT_COLOR = RGB(119, 110, 101);

const COLORREF TILE_COLORS[] = {
    RGB(238, 228, 218),  // 2
    RGB(237, 224, 200),  // 4
    RGB(242, 177, 121),  // 8
    RGB(245, 149, 99),   // 16
    RGB(246, 124, 95),   // 32
    RGB(246, 94, 59),    // 64
    RGB(237, 207, 114),  // 128
    RGB(237, 204, 97),   // 256
    RGB(237, 200, 80),   // 512
    RGB(237, 197, 63),   // 1024
    RGB(237, 194, 46)    // 2048
};

// 根据数字值获取对应的方块颜色
COLORREF get_tile_color(int value) {
    if (value == 0) return EMPTY_COLOR;
    int index = (int)(log2(value)) - 1;
    if (index < 0) index = 0;
    if (index >= sizeof(TILE_COLORS) / sizeof(TILE_COLORS[0]))
        index = sizeof(TILE_COLORS) / sizeof(TILE_COLORS[0]) - 1;
    return TILE_COLORS[index];
}

// 绘制圆角矩形
void draw_rounded_rect(HDC hdc, int x, int y, int w, int h, int radius, COLORREF color) {
    HBRUSH brush = CreateSolidBrush(color);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
    HPEN pen = CreatePen(PS_SOLID, 1, color);
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);

    RoundRect(hdc, x, y, x + w, y + h, radius, radius);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

// 在矩形中居中绘制文本
void draw_centered_text(HDC hdc, int x, int y, int w, int h, const char* text, COLORREF color) {
    SetTextColor(hdc, color);
    SetBkMode(hdc, TRANSPARENT);

    // 根据文本长度选择字体大小
    int fontSize = 36;
    if (strlen(text) > 3) fontSize = 28;
    if (strlen(text) > 4) fontSize = 24;

    HFONT font = CreateFont(fontSize, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                           DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                           DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Arial");
    HFONT oldFont = (HFONT)SelectObject(hdc, font);

    RECT rect = {x, y, x + w, y + h};
    DrawText(hdc, text, -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    SelectObject(hdc, oldFont);
    DeleteObject(font);
}

// 更新按钮位置
void update_button_positions(HWND hWnd) {
    HWND resetBtn = GetDlgItem(hWnd, ID_RESET_BUTTON);
    HWND exitBtn = GetDlgItem(hWnd, ID_EXIT_BUTTON);
    
    int btnY = g_windowHeight - BUTTON_HEIGHT - PADDING;
    int centerX = g_windowWidth / 2;
    
    SetWindowPos(resetBtn, NULL, centerX - 150, btnY, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
    SetWindowPos(exitBtn, NULL, centerX + 30, btnY, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_SIZE: {
            // 更新窗口尺寸
            g_windowWidth = LOWORD(lParam);
            g_windowHeight = HIWORD(lParam);
            
            // 更新按钮位置
            update_button_positions(hWnd);
            
            // 强制重绘
            InvalidateRect(hWnd, NULL, TRUE);
            break;
        }
        case WM_GETMINMAXINFO: {
            // 设置窗口最小尺寸
            LPMINMAXINFO lpMMI = (LPMINMAXINFO)lParam;
            lpMMI->ptMinTrackSize.x = MIN_WINDOW_WIDTH;
            lpMMI->ptMinTrackSize.y = MIN_WINDOW_HEIGHT;
            break;
        }
        case WM_COMMAND: {
            // 处理按钮点击事件
            switch (LOWORD(wParam)) {
                case ID_RESET_BUTTON:
                    game_reset();
                    int board[BOARD_SIZE][BOARD_SIZE];
                    game_get_board(board);
                    render_board(board);
                    break;
                case ID_EXIT_BUTTON:
                    PostMessage(hWnd, WM_CLOSE, 0, 0);
                    break;
            }
            break;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);

            // 绘制背景
            HBRUSH bgBrush = CreateSolidBrush(BACKGROUND_COLOR);
            FillRect(hdc, &ps.rcPaint, bgBrush);
            DeleteObject(bgBrush);

            // 计算棋盘起始位置(居中显示)
            int boardTotalWidth = BOARD_SIZE * CELL_SIZE + (BOARD_SIZE - 1) * PADDING;
            int boardTotalHeight = BOARD_SIZE * CELL_SIZE + (BOARD_SIZE - 1) * PADDING;
            int startX = (g_windowWidth - boardTotalWidth) / 2;
            int startY = (g_windowHeight - BUTTON_HEIGHT - 3 * PADDING - boardTotalHeight) / 2;

            // 绘制4x4棋盘网格
            for (int i = 0; i < BOARD_SIZE; i++) {
                for (int j = 0; j < BOARD_SIZE; j++) {
                    int x = startX + j * (CELL_SIZE + PADDING);
                    int y = startY + i * (CELL_SIZE + PADDING);

                    // 绘制方块背景
                    COLORREF cellColor = get_tile_color(g_board[i][j]);
                    draw_rounded_rect(hdc, x, y, CELL_SIZE, CELL_SIZE, 8, cellColor);

                    // 如果方块不为空，绘制数字
                    if (g_board[i][j] != 0) {
                        char text[10];
                        sprintf(text, "%d", g_board[i][j]);
                        draw_centered_text(hdc, x, y, CELL_SIZE, CELL_SIZE, text, TEXT_COLOR);
                    }
                }
            }

            EndPaint(hWnd, &ps);
            break;
        }
        case WM_KEYDOWN: {
            // 键盘事件由主消息循环处理
            break;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

int init_window(HINSTANCE hInstance, int nCmdShow) {
    // 注册窗口类
    const wchar_t CLASS_NAME[] = L"GameWindow2048";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = CreateSolidBrush(BACKGROUND_COLOR);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClassW(&wc);

    // 计算初始窗口尺寸(包括边框和标题栏)
    RECT rect = {0, 0, MIN_WINDOW_WIDTH, MIN_WINDOW_HEIGHT};
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;

    // 创建窗口
    g_hWnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        width, height,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    if (!g_hWnd) {
        printf("创建窗口失败！\n");
        return 0;
    }

    // 创建按钮(位置将在WM_SIZE中调整)
    CreateWindowW(
        L"BUTTON",
        L"重置游戏",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        0, 0, 120, BUTTON_HEIGHT,
        g_hWnd,
        (HMENU)ID_RESET_BUTTON,
        hInstance,
        NULL
    );

    CreateWindowW(
        L"BUTTON",
        L"退出游戏",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        0, 0, 120, BUTTON_HEIGHT,
        g_hWnd,
        (HMENU)ID_EXIT_BUTTON,
        hInstance,
        NULL
    );

    // 显示窗口
    ShowWindow(g_hWnd, nCmdShow);
    UpdateWindow(g_hWnd);

    return 1;
}

void render_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    // 更新棋盘数据
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            g_board[i][j] = board[i][j];
        }
    }

    // 强制窗口重绘
    InvalidateRect(g_hWnd, NULL, TRUE);
    UpdateWindow(g_hWnd);
}

HWND get_window_handle() {
    return g_hWnd;
}

void cleanup_window() {
    if (g_hWnd) {
        DestroyWindow(g_hWnd);
        g_hWnd = NULL;
    }
}
