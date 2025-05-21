#pragma once
#include "tetromino.h"

class Board {
public:
    static constexpr int width = 10;
    static constexpr int height = 20;

    Board();
    void draw(const Tetromino& current);
    bool move(Tetromino& t, int dx, int dy);
    void lock(const Tetromino& t);
    void clearLines();
    bool isValidPosition(const Tetromino& t) const;

private:
    int grid[height][width];
};