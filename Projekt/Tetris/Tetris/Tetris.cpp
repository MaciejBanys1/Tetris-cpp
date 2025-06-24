#include <raylib.h>
#include <regex>
#include <cctype>
#include <string>
#include <vector>
#include <fstream>
#include <chrono>
#include <future>

#include "board.h"
#include "utils.h"

constexpr int MAX_NAME_LEN = 16;

enum class GameState { MENU, NAME_INPUT, GAME, CONTROLS, LEADERBOARD, EXIT };

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Tetris – menu");
    SetTargetFPS(60);

    std::string nick;
    std::regex re("^[A-Za-z0-9]+$");
    bool nameTaken = false;
    Board board;

    GameState state = GameState::MENU;
    int menuIndex = 0;
    auto last = std::chrono::high_resolution_clock::now();

    const char* menuItems[] = { "GRAJ", "STEROWANIE", "LEADERBOARD", "WYJDZ" };
    const int menuCount = 4;

    // leaderboard future
    std::future<std::vector<std::pair<std::string, int>>> futureTop;
    std::vector<std::pair<std::string, int>> topScores;
    bool loadingStarted = false;

    while (!WindowShouldClose()) {
        auto now = std::chrono::high_resolution_clock::now();
        float dt = std::chrono::duration<float>(now - last).count();
        last = now;

        BeginDrawing();
        ClearBackground(BLACK);

        switch (state) {
        case GameState::MENU: {
            DrawText("TETRIS", SCREEN_WIDTH / 2 - MeasureText("TETRIS", 60) / 2, 80, 60, WHITE);
            for (int i = 0; i < menuCount; ++i) {
                Color col = (i == menuIndex) ? YELLOW : GRAY;
                DrawText(menuItems[i], SCREEN_WIDTH / 2 - MeasureText(menuItems[i], 30) / 2, 180 + i * 50, 30, col);
            }

            if (IsKeyPressed(KEY_UP)) menuIndex = (menuIndex - 1 + menuCount) % menuCount;
            if (IsKeyPressed(KEY_DOWN)) menuIndex = (menuIndex + 1) % menuCount;
            if (IsKeyPressed(KEY_ENTER)) {
                switch (menuIndex) {
                case 0: state = GameState::NAME_INPUT; nick.clear(); nameTaken = false; break;
                case 1: state = GameState::CONTROLS; break;
                case 2: state = GameState::LEADERBOARD; topScores.clear(); loadingStarted = false; break;
                case 3: state = GameState::EXIT; break;
                }
            }
            break;
        }

        case GameState::NAME_INPUT: {
            int ch = GetCharPressed();
            while (ch > 0) {
                if (nick.size() < MAX_NAME_LEN && std::isalnum(ch)) nick.push_back((char)ch);
                ch = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE) && !nick.empty()) nick.pop_back();

            if (IsKeyPressed(KEY_ENTER) && std::regex_match(nick, re)) {
                auto all = LoadTopScores("scores.txt", 1000);
                nameTaken = std::ranges::any_of(all, [&](const auto& p) { return p.first == nick; });
                if (!nameTaken) state = GameState::GAME;
            }

            DrawText("PODAJ NICK (A-Z0-9):", 260, 200, 30, WHITE);
            std::string disp = nick + ((GetTime() * 2 - (int)(GetTime() * 2) < 0.5) ? "_" : " ");
            DrawText(disp.c_str(), SCREEN_WIDTH / 2 - MeasureText(disp.c_str(), 40) / 2, 260, 40, YELLOW);

            if (nameTaken)
                DrawText("Ten nick jest zajety!", SCREEN_WIDTH / 2 - 110, 320, 20, RED);
            else
                DrawText("ENTER aby zaczac", SCREEN_WIDTH / 2 - 90, 330, 20, GRAY);
            break;
        }

        case GameState::GAME: {
            board.update(dt, nick);
            board.draw(nick);
            if (board.isGameOver() && IsKeyPressed(KEY_ESCAPE))
                state = GameState::MENU;
            break;
        }

        case GameState::CONTROLS: {
            DrawText("STEROWANIE:", 100, 100, 30, WHITE);
            DrawText("LEWO/PRAWO - ruch", 100, 150, 20, GRAY);
            DrawText("GORA - obrot", 100, 180, 20, GRAY);
            DrawText("DOL - szybsze opadanie", 100, 210, 20, GRAY);
            DrawText("SPACJA - drop", 100, 240, 20, GRAY);
            if (DrawBackButton()) state = GameState::MENU;
            break;
        }

        case GameState::LEADERBOARD: {
            DrawText("TOP 10 WYNIKOW:", SCREEN_WIDTH / 2 - 150, 80, 30, WHITE);

            if (!loadingStarted) {
                futureTop = std::async(std::launch::async, LoadTopScores, "scores.txt", 10);

                loadingStarted = true;
            }

            if (futureTop.valid() && futureTop.wait_for(std::chrono::milliseconds(0)) == std::future_status::ready) {
                topScores = futureTop.get();
            }

            if (!topScores.empty()) {
                for (size_t i = 0; i < topScores.size(); ++i) {
                    std::string line = std::to_string(i + 1) + ". " + topScores[i].first + " - " + std::to_string(topScores[i].second);
                    DrawText(line.c_str(), SCREEN_WIDTH / 2 - 120, 130 + static_cast<int>(i) * 30, 20, GRAY);
                }
            }
            else {
                DrawText("Ladowanie wynikow...", SCREEN_WIDTH / 2 - 110, 130, 20, GRAY);
            }

            if (DrawBackButton()) {
                state = GameState::MENU;
                loadingStarted = false;
                topScores.clear();
            }

            break;
        }

        case GameState::EXIT:
            CloseWindow(); return 0;
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
