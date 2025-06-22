#pragma once
#include <array>
#include <raylib.h>

constexpr int GRID_WIDTH = 10;
constexpr int GRID_HEIGHT = 20;
constexpr int BLOCK_SIZE = 30;
constexpr int SCREEN_WIDTH = 800;
constexpr int SCREEN_HEIGHT = 600;
constexpr int GRID_OFFSET_X = (SCREEN_WIDTH - GRID_WIDTH * BLOCK_SIZE) / 2;
constexpr int GRID_OFFSET_Y = SCREEN_HEIGHT - GRID_HEIGHT * BLOCK_SIZE;

extern const Color COLORS[8];
using Shape = std::array<std::array<int, 4>, 4>;
extern const std::array<Shape, 7> SHAPES;

Shape GetRandomShape(int& colorOut);
