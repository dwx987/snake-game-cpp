#include "snake_game.h"
#include <windows.h>
#include <conio.h>
#include <time.h>
#include <algorithm>

namespace SnakeGame {

SnakeGame::SnakeGame() {
    menuOptions = {"开始游戏", "退出游戏"};
    game.width = 40;
    game.height = 20;
}

void SnakeGame::HideCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

void SnakeGame::PrintWithColor(const std::string& text, int colorCode) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, colorCode);
    std::cout << text;
    SetConsoleTextAttribute(h, 0x07);
}

void SnakeGame::Initial() {
    game.gameOver = false;
    game.dir = GameState::RIGHT;
    game.dirx = game.width / 2;
    game.diry = game.height / 2;

    auto isValidFruitPosition = [&](int x, int y) {
        if (x == game.dirx && y == game.diry) return false;
        for (int i = 0; i < game.nTail; ++i) {
            if (game.tailX[i] == x && game.tailY[i] == y) return false;
        }
        return true;
    };

    do {
        game.fruitx = 1 + rand() % (game.width - 2);
        game.fruity = 1 + rand() % (game.height - 2);
    } while (!isValidFruitPosition(game.fruitx, game.fruity));

    game.score = 0;
    game.nTail = 0;
    game.tailX.clear();
    game.tailY.clear();
}

void SnakeGame::Draw() {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD topLeft = {0, 0};
    SetConsoleCursorPosition(h, topLeft);

    // 绘制上边界
    PrintWithColor(std::string(game.width + 2, '#') + "\n", 0x06);

    for (int i = 0; i < game.height; i++) {
        PrintWithColor("#", 0x06);
        for (int j = 0; j < game.width; j++) {
            bool printed = false;

            if (i == game.diry && j == game.dirx) {
                PrintWithColor("O", 0x0A);
                printed = true;
            } else if (i == game.fruity && j == game.fruitx) {
                PrintWithColor("※", 0x0C);
                printed = true;
            } else {
                for (int k = 0; k < game.nTail; k++) {
                    if (game.tailX[k] == j && game.tailY[k] == i) {
                        PrintWithColor("o", 0x02);
                        printed = true;
                        break;
                    }
                }
            }
            if (!printed) std::cout << " ";
        }
        PrintWithColor("#\n", 0x06);
    }

    // 下边界
    PrintWithColor(std::string(game.width + 2, '#') + "\n", 0x06);

    std::cout << "得分: " << game.score << std::endl;
    std::cout << "控制: W(上) A(左) S(下) D(右) X(退出)" << std::endl;

    HideCursor();
}

void SnakeGame::Input() {
    if (_kbhit()) {
        switch (_getch()) {
            case 'a': case 'A': if (game.dir != GameState::RIGHT) game.dir = GameState::LEFT; break;
            case 'd': case 'D': if (game.dir != GameState::LEFT) game.dir = GameState::RIGHT; break;
            case 'w': case 'W': if (game.dir != GameState::DOWN) game.dir = GameState::UP; break;
            case 's': case 'S': if (game.dir != GameState::UP) game.dir = GameState::DOWN; break;
            case 'x': case 'X': game.gameOver = true; break;
        }
    }
}

void SnakeGame::Logic() {
    if (game.nTail > 0) {
        int prevX = game.tailX[0];
        int prevY = game.tailY[0];
        game.tailX[0] = game.dirx;
        game.tailY[0] = game.diry;

        for (int i = 1; i < game.nTail; i++) {
            std::swap(game.tailX[i], prevX);
            std::swap(game.tailY[i], prevY);
        }
    }

    switch (game.dir) {
        case GameState::LEFT: game.dirx--; break;
        case GameState::RIGHT: game.dirx++; break;
        case GameState::UP: game.diry--; break;
        case GameState::DOWN: game.diry++; break;
    }

    // 撞墙检测
    if (game.dirx < 0 || game.dirx >= game.width || game.diry < 0 || game.diry >= game.height) {
        game.gameOver = true;
        return;
    }

    // 撞自身检测
    for (int i = 0; i < game.nTail; i++) {
        if (game.tailX[i] == game.dirx && game.tailY[i] == game.diry) {
            game.gameOver = true;
            return;
        }
    }

    // 吃果实
    if (game.dirx == game.fruitx && game.diry == game.fruity) {
        game.score += 10;
        game.nTail++;
        game.tailX.push_back(0);
        game.tailY.push_back(0);

        auto isValidFruitPosition = [&](int x, int y) {
            if (x == game.dirx && y == game.diry) return false;
            for (int i = 0; i < game.nTail; i++) {
                if (game.tailX[i] == x && game.tailY[i] == y) return false;
            }
            return true;
        };

        do {
            game.fruitx = 1 + rand() % (game.width - 2);
            game.fruity = 1 + rand() % (game.height - 2);
        } while (!isValidFruitPosition(game.fruitx, game.fruity));
    }
}

void SnakeGame::RunGame() {
    Initial();
    while (!game.gameOver) {
        Draw();
        Input();
        Logic();
        Sleep(100);
    }

    PrintWithColor("==========================\n", 0x0C);
    PrintWithColor("       游戏结束!         \n", 0x0C);
    std::cout << "     最终得分: " << game.score << "      \n";
    PrintWithColor("==========================\n", 0x0C);
    std::cout << "按任意键返回主菜单...";
    fflush(stdin);
    _getch();
}

void SnakeGame::ShowMenu() {
    int choice;
    while (true) {
        system("cls");
        PrintWithColor("==========================\n", 0x0E);
        PrintWithColor("       贪吃蛇游戏        \n", 0x0E);
        PrintWithColor("==========================\n", 0x0E);

        // 使用折叠表达式打印菜单项（C++17）
        auto printMenu = [&](auto&&... options) {
            int index = 1;
            ((std::cout << "        " << index++ << ". " << options << "       \n"), ...);
        };
        printMenu(menuOptions[0], menuOptions[1]);

        PrintWithColor("==========================\n", 0x0E);
        std::cout << "请选择 (1-2): ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            fflush(stdin);
            std::cout << "输入错误,请输入数字1或2!\n";
            Sleep(1000);
            continue;
        }

        fflush(stdin);

        if (choice == 1 || choice == 2) {
            if (choice == 1) RunGame();
            else {
                std::cout << "谢谢游玩！再见！\n";
                return;
            }
        } else {
            std::cout << "无效选择,请输入1或2!\n";
            Sleep(1000);
        }
    }
}

void SnakeGame::Run() {
    srand(time(NULL));
    ShowMenu();
}

} // namespace SnakeGame