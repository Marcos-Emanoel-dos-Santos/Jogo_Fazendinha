#pragma once

#include "raylib.h"
#include "Farm.hpp"
#include "Player.hpp"
#include <optional>


class GameRenderer {
private:
    int screenWidth;
    int screenHeight;
    int tileSize;
    int gap;

    Rectangle getPlotRect(int idx, const Farm& farm) const;
    Rectangle getHotbarSlotRect(int idx, const Player& player) const;

public:
    GameRenderer(int screenWidth, int screenHeight, int tileSize = 64, int gap = 8);

    std::optional<int> getPlotIndexAt(Vector2 mousePos, const Farm& farm) const;
    void draw(const Farm& farm, const Player& player) const;
};
