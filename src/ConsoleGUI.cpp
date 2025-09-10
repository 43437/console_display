#include "ConsoleGUI.h"
#include <iostream>

ConsoleGUI::ConsoleGUI(int w, int h) : width(w), height(h) {
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    // 设置控制台窗口大小
    COORD bufferSize = { static_cast<SHORT>(width), static_cast<SHORT>(height) };
    SetConsoleScreenBufferSize(hConsole, bufferSize);

    SMALL_RECT windowSize = { 0, 0, static_cast<SHORT>(width - 1), static_cast<SHORT>(height - 1) };
    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);

    // 隐藏光标
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hConsole, &cursorInfo);

    // 清屏
    system("cls");
}

void ConsoleGUI::setCursorPosition(int x, int y) {
    COORD coord = { static_cast<SHORT>(x), static_cast<SHORT>(y) };
    SetConsoleCursorPosition(hConsole, coord);
}

void ConsoleGUI::setTextColor(ConsoleColor textColor, ConsoleColor bgColor/* = BLACK*/) {
    SetConsoleTextAttribute(hConsole, textColor + (bgColor << 4));
}

void ConsoleGUI::drawRect(int x, int y, int w, int h, char c/* = '#'*/, ConsoleColor color/* = WHITE*/) {
    setTextColor(color);

    for (int i = 0; i < w; i++) {
        setCursorPosition(x + i, y);
        std::cout << c;
        setCursorPosition(x + i, y + h - 1);
        std::cout << c;
    }

    for (int i = 0; i < h; i++) {
        setCursorPosition(x, y + i);
        std::cout << c;
        setCursorPosition(x + w - 1, y + i);
        std::cout << c;
    }
}

void ConsoleGUI::fillRect(int x, int y, int w, int h, char c/* = ' '*/, ConsoleColor color/* = WHITE*/, ConsoleColor bgColor/* = BLUE*/) {
    setTextColor(color, bgColor);

    for (int j = 0; j < h; j++) {
        setCursorPosition(x, y + j);
        for (int i = 0; i < w; i++) {
            std::cout << c;
        }
    }
}

void ConsoleGUI::drawText(int x, int y, const std::string& text, ConsoleColor color/* = WHITE*/, ConsoleColor bgColor/* = BLACK*/) {
    setTextColor(color, bgColor);
    setCursorPosition(x, y);
    std::cout << text;
}

void ConsoleGUI::drawProgressBar(int x, int y, int width, int progress, int maxProgress,
    ConsoleColor fillColor/* = GREEN*/, ConsoleColor bgColor/* = DARKGRAY*/) {

    int fillWidth = static_cast<int>((static_cast<double>(progress) / maxProgress) * width);

    // 背景
    fillRect(x, y, width, 1, ' ', WHITE, bgColor);

    // 填充部分
    if (fillWidth > 0) {
        fillRect(x, y, fillWidth, 1, ' ', WHITE, fillColor);
    }

    // 百分比
    int percent = static_cast<int>((static_cast<double>(progress) / maxProgress) * 100);
    std::string percentText = std::to_string(percent) + "%";
    drawText(x + (width - percentText.length()) / 2, y, percentText, WHITE, (fillWidth > width / 2) ? fillColor : bgColor);
}

int ConsoleGUI::drawMenu(int x, int y, const std::vector<std::string>& items,
    ConsoleColor normalColor/* = WHITE*/, ConsoleColor highlightColor/* = YELLOW*/,
    ConsoleColor bgColor/* = BLUE*/, ConsoleColor highlightBgColor/* = RED*/) {

    int selected = 0;
    int maxWidth = 0;

    // 计算最大宽度
    for (const auto& item : items) {
        if (item.length() > maxWidth) {
            maxWidth = item.length();
        }
    }

    maxWidth += 4; // 添加边距

    bool running = true;
    while (running) {
        // 绘制菜单项
        for (int i = 0; i < items.size(); i++) {
            if (i == selected) {
                fillRect(x, y + i, maxWidth, 1, ' ', highlightColor, highlightBgColor);
                drawText(x + 2, y + i, items[i], highlightColor, highlightBgColor);
            }
            else {
                fillRect(x, y + i, maxWidth, 1, ' ', normalColor, bgColor);
                drawText(x + 2, y + i, items[i], normalColor, bgColor);
            }
        }

        // 处理键盘输入
        switch (_getwch()) {
        case 72: // 上箭头
            selected = (selected > 0) ? selected - 1 : items.size() - 1;
            break;
        case 80: // 下箭头
            selected = (selected < items.size() - 1) ? selected + 1 : 0;
            break;
        case 13: // 回车
            running = false;
            break;
        }
    }

    return selected;
}

void ConsoleGUI::clear() {
    system("cls");
}