#include "game.h"
#include "raylib.h"
#include <string>

Game::Game()
    : current(Tetromino::getRandom()), next(Tetromino::getRandom()), isRunning(true), timer(0.0f), delay(0.5f), score(0) {
    InitWindow(400, 600, "Tetris in Raylib");
    SetTargetFPS(60);
}

Game::~Game() {
    CloseWindow();
}

void Game::run() {
    while (!WindowShouldClose() && isRunning) {
        float deltaTime = GetFrameTime();
        timer += deltaTime;

        processInput();

        if (timer >= delay) {
            if (!board.move(current, 0, 1)) {
                board.lock(current);
                board.clearLines();
                score += 100;
                spawnTetromino();
                if (!board.isValidPosition(current)) isRunning = false;
            }
            timer = 0.0f;
        }

        render();
    }
}

void Game::processInput() {
    if (IsKeyPressed(KEY_LEFT)) board.move(current, -1, 0);
    if (IsKeyPressed(KEY_RIGHT)) board.move(current, 1, 0);
    if (IsKeyPressed(KEY_DOWN)) board.move(current, 0, 1);
    if (IsKeyPressed(KEY_UP)) current.rotate();
}

void Game::render() {
    BeginDrawing();
    ClearBackground(BLACK);

    board.draw(current);

    DrawText("Score:", 310, 50, 20, WHITE);
    DrawText(std::to_string(score).c_str(), 310, 80, 20, YELLOW);

    DrawText("Next:", 310, 130, 20, WHITE);
    const int cellSize = 20;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (next.shape[i][j]) {
                DrawRectangle(310 + j * cellSize, 160 + i * cellSize, cellSize - 1, cellSize - 1, next.getColor());
            }
        }
    }

    EndDrawing();
}

void Game::spawnTetromino() {
    current = next;
    next = Tetromino::getRandom();
}