#pragma once
#include <array>
#include "raylib.h"

enum class TetrominoType { I, O, T, S, Z, J, L };

class Tetromino {
public:
    Tetromino(TetrominoType t);

    static Tetromino getRandom();
    void rotate();
    Color getColor() const;

    std::array<std::array<int, 4>, 4> shape;
    int x, y;

private:
    TetrominoType type;
    static std::array<std::array<int, 4>, 4> getShape(TetrominoType type);
};
