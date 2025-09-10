#ifndef CONSOLE_GUI_H__
#define CONSOLE_GUI_H__


#include <string>
#include <vector>
#include "ConsoleGUI.h"
#include <windows.h>

// 控制台颜色定义
enum ConsoleColor {
    BLACK = 0,
    BLUE = 1,
    GREEN = 2,
    CYAN = 3,
    RED = 4,
    MAGENTA = 5,
    BROWN = 6,
    LIGHTGRAY = 7,
    DARKGRAY = 8,
    LIGHTBLUE = 9,
    LIGHTGREEN = 10,
    LIGHTCYAN = 11,
    LIGHTRED = 12,
    LIGHTMAGENTA = 13,
    YELLOW = 14,
    WHITE = 15
};

// 控制台图形界面类
class ConsoleGUI {
private:
    HANDLE hConsole;
    int width, height;

public:
    ConsoleGUI(int w, int h);

    // 设置光标位置
    void setCursorPosition(int x, int y);

    // 设置文本颜色
    void setTextColor(ConsoleColor textColor, ConsoleColor bgColor = BLACK);

    // 绘制矩形
    void drawRect(int x, int y, int w, int h, char c = '#', ConsoleColor color = WHITE);

    // 填充矩形
    void fillRect(int x, int y, int w, int h, char c = ' ', ConsoleColor color = WHITE, ConsoleColor bgColor = BLUE);

    // 绘制文本
    void drawText(int x, int y, const std::string& text, ConsoleColor color = WHITE, ConsoleColor bgColor = BLACK);

    // 绘制进度条
    void drawProgressBar(int x, int y, int width, int progress, int maxProgress, ConsoleColor fillColor = GREEN, ConsoleColor bgColor = DARKGRAY);

    // 绘制菜单
    int drawMenu(int x, int y, const std::vector<std::string>& items,
        ConsoleColor normalColor = WHITE, ConsoleColor highlightColor = YELLOW, ConsoleColor bgColor = BLUE, ConsoleColor highlightBgColor = RED);

    // 清屏
    void clear();
};

#endif