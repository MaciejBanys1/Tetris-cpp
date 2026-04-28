#pragma once
#include "blocks.h"
#include <vector>
#include <string>


class Board {
public:
    Board();    
    void reset();
    void update(float dt, const std::string& nick);
    void draw(const std::string& nick) const;
    bool isGameOver() const { return gameOver; }
private:
    std::vector<std::vector<int>> grid;
    Shape cur{}, next{};
    int cx{}, cy{};
    int curCol{}, nextCol{};
    int score{}, level{}, lines{};
    float speed{ 0.8f }, timer{ 0.f };
    bool gameOver{ false };
    // helpers
    bool coll(int nx, int ny, const Shape& s) const;
    Shape rotCW(const Shape& s) const;
    void lock();
    void spawn();
    void clear();
};