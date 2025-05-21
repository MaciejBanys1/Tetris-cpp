#include "tetromino.h"
#include <random>

Tetromino::Tetromino(TetrominoType t)
    : type(t), shape(getShape(t)), x(3), y(0) {}

Tetromino Tetromino::getRandom() {
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, 6);
    return Tetromino(static_cast<TetrominoType>(dist(rng)));
}

void Tetromino::rotate() {
    std::array<std::array<int, 4>, 4> rotated{};
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            rotated[i][j] = shape[3 - j][i];
    shape = rotated;
}

Color Tetromino::getColor() const {
    switch (type) {
    case TetrominoType::I: return SKYBLUE;
    case TetrominoType::O: return YELLOW;
    case TetrominoType::T: return PURPLE;
    case TetrominoType::S: return GREEN;
    case TetrominoType::Z: return RED;
    case TetrominoType::J: return BLUE;
    case TetrominoType::L: return ORANGE;
    default: return WHITE;
    }
}

std::array<std::array<int, 4>, 4> Tetromino::getShape(TetrominoType type) {
    switch (type) {
    case TetrominoType::I:
        return { {{0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0}} };
    case TetrominoType::O:
        return { {{0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}} };
    case TetrominoType::T:
        return { {{0,1,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}} };
    case TetrominoType::S:
        return { {{0,1,1,0}, {1,1,0,0}, {0,0,0,0}, {0,0,0,0}} };
    case TetrominoType::Z:
        return { {{1,1,0,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}} };
    case TetrominoType::J:
        return { {{1,0,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}} };
    case TetrominoType::L:
        return { {{0,0,1,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}} };
    default:
        return { {{0}} };
    }
}
