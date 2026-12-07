#pragma once

#include "raylib.h"
#include "Farm.hpp"
#include "Player.hpp"
#include <optional>
#include <unordered_map>


struct PlantTextures {
    Texture seed{};
    Texture sprout{};
    Texture ripe{};
};


class GameRenderer {
private:
    int screenWidth;
    int screenHeight;
    int tileSize;
    int gap;

    std::unordered_map<PlantType, PlantTextures> plantTextures;
    std::unordered_map<ItemType, Texture2D> itemTextures;

    Texture2D texEmptyPlot{};
    Texture2D texPlantedPlot{};

    Rectangle getPlotRect(int idx, const Farm& farm) const;
    Rectangle getHotbarSlotRect(int idx, const Player& player) const;
    void drawTextureInRect(Texture2D texture, Rectangle dest) const;
    void drawSpriteOnPlot(Texture2D texture, Rectangle dest) const;

public:
    GameRenderer(int screenWidth, int screenHeight, int tileSize = 64, int gap = 0);

    void loadAssets();
    void unloadAssets();

    std::optional<int> getPlotIndexAt(Vector2 mousePos, const Farm& farm) const;
    void draw(const Farm& farm, const Player& player) const;
};
