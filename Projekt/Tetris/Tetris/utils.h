#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include <ranges>
#include <filesystem>  // ✅ użycie std::filesystem
#include <raylib.h>

// Funkcja wczytująca top N wyników z pliku tekstowego
inline std::vector<std::pair<std::string, int>> LoadTopScores(const std::string& filename, int topN = 10) {
    std::vector<std::pair<std::string, int>> scores;

    // ✅ Sprawdzenie czy plik istnieje
    if (!std::filesystem::exists(filename))
        return scores;

    std::ifstream f(filename);
    std::string name;
    int score;

    while (f >> name >> score) {
        scores.emplace_back(name, score);
    }

    std::ranges::sort(scores, [](const auto& a, const auto& b) {
        return b.second < a.second;
        });

    if ((int)scores.size() > topN)
        scores.resize(topN);

    return scores;
}

// Dopisuje nowy wynik do pliku
inline void SaveScore(const std::string& filename, const std::string& name, int score) {
    std::ofstream fout(filename, std::ios::app);
    if (fout.is_open()) {
        fout << name << " " << score << "\n";
    }
}

// Rysuje przycisk "POWRÓT" i zwraca true, jeśli został kliknięty
inline bool DrawBackButton() {
    int btnWidth = 150;
    int btnHeight = 40;
    int btnX = SCREEN_WIDTH / 2 - btnWidth / 2;
    int btnY = SCREEN_HEIGHT - 70;

    Rectangle btn = { (float)btnX, (float)btnY, (float)btnWidth, (float)btnHeight };
    DrawRectangleRec(btn, DARKGRAY);
    DrawText("POWROT", btnX + 20, btnY + 10, 20, WHITE);

    return IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), btn);
}
