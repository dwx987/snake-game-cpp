#ifndef SNAKE_GAME_H
#define SNAKE_GAME_H

#include <iostream>
#include <vector>
#include <string>
#include <functional>

namespace SnakeGame {

// 基础游戏类
class BaseGame {
public:
    virtual ~BaseGame() = default;
    virtual void Run() = 0;
    virtual void ShowMenu() = 0;
};

// 贪吃蛇游戏类
class SnakeGame : public BaseGame {
public:
    SnakeGame();
    void Run() override;
    void ShowMenu() override;

private:
    struct GameState {
        bool gameOver;
        int width, height;
        int dirx, diry, fruitx, fruity, score;
        enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
        eDirection dir;
        std::vector<int> tailX, tailY;
        int nTail;
    };

    GameState game;
    std::vector<std::string> menuOptions;

    void Initial();
    void Draw();
    void Input();
    void Logic();
    void RunGame();
    void PrintWithColor(const std::string& text, int colorCode);
    void HideCursor();
};

} // namespace SnakeGame

#endif