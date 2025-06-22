#include "board.h"
#include "blocks.h"
#include "utils.h"
#include <raylib.h>
#include <fstream>
#include <algorithm>

Board::Board() {
    reset();
}

/* ---------- reset ---------- */
void Board::reset() {
    grid.assign(GRID_HEIGHT, std::vector<int>(GRID_WIDTH, 0));
    next = GetRandomShape(nextCol);
    spawn();
    score = level = lines = 0;
    speed = 0.8f;
    timer = 0.f;
    gameOver = false;
}

/* ---------- kolizje ---------- */
bool Board::coll(int nx, int ny, const Shape& s) const {
    for (int y = 0; y < 4; ++y)
        for (int x = 0; x < 4; ++x)
            if (s[y][x]) {
                int gx = nx + x, gy = ny + y;
                if (gx < 0 || gx >= GRID_WIDTH || gy >= GRID_HEIGHT) return true;
                if (gy >= 0 && grid[gy][gx]) return true;
            }
    return false;
}

/* ---------- rotacja ---------- */
Shape Board::rotCW(const Shape& s) const {
    Shape r{};
    for (int y = 0; y < 4; ++y)
        for (int x = 0; x < 4; ++x)
            r[x][3 - y] = s[y][x];
    return r;
}

/* ---------- blokada ---------- */
void Board::lock() {
    for (int y = 0; y < 4; ++y)
        for (int x = 0; x < 4; ++x)
            if (cur[y][x]) {
                int gy = cy + y;
                if (gy >= 0) grid[gy][cx + x] = curCol;
            }
    clear();
    spawn();
    if (coll(cx, cy, cur)) gameOver = true;
}

/* ---------- nowy klocek ---------- */
void Board::spawn() {
    cur = next;
    curCol = nextCol;
    next = GetRandomShape(nextCol);
    cx = GRID_WIDTH / 2 - 2;
    cy = -1;
}

/* ---------- czyszczenie linii ---------- */
void Board::clear() {
    int cleared = 0;
    for (int y = GRID_HEIGHT - 1; y >= 0; --y) {
        bool full = std::all_of(grid[y].begin(), grid[y].end(), [](int v) { return v != 0; });
        if (full) {
            grid.erase(grid.begin() + y);
            grid.insert(grid.begin(), std::vector<int>(GRID_WIDTH, 0));
            ++cleared;
            ++y;
        }
    }
    if (cleared) {
        lines += cleared;
        score += (cleared * cleared) * 100 * (level + 1);
        level = lines / 10;
        speed = std::max(0.1f, 0.8f - level * 0.007f);
    }
}

/* ---------- update ---------- */
void Board::update(float dt, const std::string& nick) {
    if (gameOver) {
        if (IsKeyPressed(KEY_ENTER)) {
            SaveScore("scores.txt", nick, score);
            reset();
        }
        return;
    }

    timer += dt;
    if (timer >= speed || IsKeyPressed(KEY_DOWN)) {
        if (!coll(cx, cy + 1, cur)) ++cy; else lock();
        timer = 0.f;
    }
    if (IsKeyPressed(KEY_LEFT) && !coll(cx - 1, cy, cur)) --cx;
    if (IsKeyPressed(KEY_RIGHT) && !coll(cx + 1, cy, cur)) ++cx;
    if (IsKeyPressed(KEY_UP)) {
        Shape r = rotCW(cur);
        if (!coll(cx, cy, r)) cur = r;
    }
    if (IsKeyPressed(KEY_SPACE)) {
        while (!coll(cx, cy + 1, cur)) ++cy;
        lock();
    }
}

/* ---------- draw ---------- */
void Board::draw(const std::string& nick) const {
    ClearBackground(BLACK);

    /* — plansza — */
    DrawRectangleLines(GRID_OFFSET_X, GRID_OFFSET_Y,
        GRID_WIDTH * BLOCK_SIZE, GRID_HEIGHT * BLOCK_SIZE, WHITE);

    for (int y = 0; y < GRID_HEIGHT; ++y)
        for (int x = 0; x < GRID_WIDTH; ++x)
            if (grid[y][x])
                DrawRectangle(GRID_OFFSET_X + x * BLOCK_SIZE,
                    GRID_OFFSET_Y + y * BLOCK_SIZE,
                    BLOCK_SIZE - 1, BLOCK_SIZE - 1,
                    COLORS[grid[y][x]]);

    /* — aktualny klocek — */
    for (int y = 0; y < 4; ++y)
        for (int x = 0; x < 4; ++x)
            if (cur[y][x]) {
                int gy = cy + y;
                if (gy >= 0)
                    DrawRectangle(GRID_OFFSET_X + (cx + x) * BLOCK_SIZE,
                        GRID_OFFSET_Y + gy * BLOCK_SIZE,
                        BLOCK_SIZE - 1, BLOCK_SIZE - 1,
                        COLORS[curCol]);
            }

    /* — PODGLĄD NASTĘPNEGO KLOCKA — */
    const int previewX = SCREEN_WIDTH - 190;
    const int previewY = 120;
    const int boxW = BLOCK_SIZE * 4 + 10;
    const int boxH = BLOCK_SIZE * 4 + 10;

    DrawText("NEXT:", previewX, previewY - 40, 22, WHITE);
    DrawRectangleLines(previewX - 5, previewY - 5, boxW, boxH, GRAY);

    for (int y = 0; y < 4; ++y)
        for (int x = 0; x < 4; ++x)
            if (next[y][x]) {
                DrawRectangle(previewX + x * BLOCK_SIZE,
                    previewY + y * BLOCK_SIZE,
                    BLOCK_SIZE - 1, BLOCK_SIZE - 1,
                    COLORS[nextCol]);
            }

    /* — HUD — */
    DrawText(TextFormat("NICK: %s", nick.c_str()), 20, 10, 20, WHITE);
    DrawText(TextFormat("SCORE: %d", score), 20, 40, 20, WHITE);
    DrawText(TextFormat("LEVEL: %d", level), 20, 70, 20, WHITE);
    DrawText(TextFormat("LINES: %d", lines), 20, 100, 20, WHITE);

    /* — GAME OVER overlay — */
    if (gameOver) {
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, { 0, 0, 0, 200 });
        DrawText("GAME OVER",
            SCREEN_WIDTH / 2 - MeasureText("GAME OVER", 50) / 2,
            SCREEN_HEIGHT / 2 - 40, 50, RED);
        DrawText("ENTER = restart",
            SCREEN_WIDTH / 2 - MeasureText("ENTER = restart", 20) / 2,
            SCREEN_HEIGHT / 2 + 20, 20, WHITE);
    }
}
