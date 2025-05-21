#include "board.h"
#include "raylib.h"

Board::Board() {
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x)
            grid[y][x] = 0;
}

void Board::draw(const Tetromino& current) {
    const int cellSize = 30;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (grid[y][x] != 0)
                DrawRectangle(x * cellSize, y * cellSize, cellSize - 1, cellSize - 1, GRAY);
        }
    }
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (current.shape[i][j]) {
                int px = current.x + j;
                int py = current.y + i;
                DrawRectangle(px * cellSize, py * cellSize, cellSize - 1, cellSize - 1, current.getColor());
            }
        }
    }
}

bool Board::move(Tetromino& t, int dx, int dy) {
    t.x += dx;
    t.y += dy;
    if (!isValidPosition(t)) {
        t.x -= dx;
        t.y -= dy;
        return false;
    }
    return true;
}

void Board::lock(const Tetromino& t) {
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            if (t.shape[i][j]) {
                int x = t.x + j;
                int y = t.y + i;
                if (y >= 0 && y < height && x >= 0 && x < width)
                    grid[y][x] = 1;
            }
}

void Board::clearLines() {
    for (int y = height - 1; y >= 0; --y) {
        bool full = true;
        for (int x = 0; x < width; ++x) {
            if (grid[y][x] == 0) {
                full = false;
                break;
            }
        }
        if (full) {
            for (int row = y; row > 0; --row)
                for (int x = 0; x < width; ++x)
                    grid[row][x] = grid[row - 1][x];
            for (int x = 0; x < width; ++x)
                grid[0][x] = 0;
            y++;
        }
    }
}

bool Board::isValidPosition(const Tetromino& t) const {
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            if (t.shape[i][j]) {
                int x = t.x + j;
                int y = t.y + i;
                if (x < 0 || x >= width || y >= height)
                    return false;
                if (y >= 0 && grid[y][x])
                    return false;
            }
    return true;
}