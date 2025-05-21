#pragma once
#include "tetromino.h"
#include "board.h"

class Game {
public:
    Game();
    ~Game();
    void run();

private:
    void processInput();
    void update();
    void render();
    void spawnTetromino();

    Board board;
    Tetromino current;
    Tetromino next;
    bool isRunning;
    float timer;
    float delay;
    int score;
};