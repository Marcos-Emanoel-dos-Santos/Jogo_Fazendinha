#pragma once

#include "raylib.h"
#include "AssetManager.hpp"
#include "RenderUtils.hpp"
#include "../palette.hpp"
#include "../Farm.hpp"
#include <optional>
#include <algorithm>


class FarmRenderer {
private:
    int screenWidth;
    int screenHeight;
    int tileSize;
    int gap;

    Rectangle getPlotRect(int idx, const Farm& farm) const;
    void drawSpriteOnPlot(Texture2D texture, Rectangle dest, int baseTileWidth) const;
    void drawPlotProgressBar(const Rectangle& plotRect, const std::optional<Plant>& crop) const;
    void drawPlotReadyFruitsQty(const Rectangle& plotRect, const std::optional<Plant>& crop) const;

public:
    FarmRenderer(int screenWidth, int screenHeight, int tileSize = 64, int gap = 0);

    std::optional<int> getPlotIndexAt(Vector2 mousePos, const Farm& farm) const;
    void draw(const Farm& farm, const AssetManager& assets) const;
};

