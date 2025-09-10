#include "CustomUI.h"

void MainUI()
{
	 // 创建80x25的控制台界面
     ConsoleGUI gui(80, 25);

     // 绘制边框
     gui.drawRect(0, 0, 80, 25, '#', LIGHTBLUE);

     // 绘制标题
     gui.fillRect(1, 1, 78, 3, ' ', WHITE, BLUE);
     gui.drawText(30, 2, "Console GUI Demo", WHITE, BLUE);

     // 绘制进度条
     gui.drawText(10, 6, "Progress Bar Demo:", YELLOW);
     gui.drawProgressBar(10, 7, 60, 75, 100);

     // 绘制一些文本
     gui.drawText(10, 10, "This is a simple console graphical interface demo", LIGHTGREEN);
     gui.drawText(10, 11, "Can draw text, rectangles, progress bars and menus", LIGHTGREEN);

     // 绘制菜单
     gui.drawText(10, 14, "Please select an option:", YELLOW);
     std::vector<std::string> menuItems = {
         "Option 1 - New",
         "Option 2 - Open",
         "Option 3 - Save",
         "Option 4 - Exit"
     };

     int selected = gui.drawMenu(10, 15, menuItems);

     // 清屏并显示选择结果
     gui.clear();
     gui.drawText(10, 10, "You selected: " + menuItems[selected], LIGHTCYAN);
     gui.drawText(10, 12, "Press any key to exit...", LIGHTGRAY);

     _getwch(); // 等待按键
}