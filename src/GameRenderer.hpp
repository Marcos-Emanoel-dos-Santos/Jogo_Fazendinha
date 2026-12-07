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

    Texture2D texEmptyPlot{};
    Texture2D texPlantedPlot{};
    Texture2D texCarrotSprout{};
    Texture2D texCarrotRipe{};
    Texture2D texCarrotSeed{};
    Texture2D texCarrotItem{};

    Rectangle getPlotRect(int idx, const Farm& farm) const;
    Rectangle getHotbarSlotRect(int idx, const Player& player) const;
    void drawTextureInRect(Texture2D texture, Rectangle dest) const;

public:
    GameRenderer(int screenWidth, int screenHeight, int tileSize = 64, int gap = 0);

    void loadAssets();
    void unloadAssets();

    std::optional<int> getPlotIndexAt(Vector2 mousePos, const Farm& farm) const;
    void draw(const Farm& farm, const Player& player) const;
};
