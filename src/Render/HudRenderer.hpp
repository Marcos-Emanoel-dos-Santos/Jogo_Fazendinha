#pragma once

#include "raylib.h"
#include "AssetManager.hpp"
#include "RenderUtils.hpp"
#include "../Player.hpp"
#include "../palette.hpp"


class HudRenderer {
private:
    int screenWidth;
    // int screenHeight; NÃO USADO
    int slotSize;
    int gap;

    Rectangle getHotbarSlotRect(int idx, const Player& player) const;
    void drawCoins(const Player& player) const;
    void drawHotbar(const Player& player, const AssetManager& assets) const;

public:
    HudRenderer(int screenWidth, int slotSize = 44, int gap = 0);

    std::optional<int> getHotbarSlotAt(Vector2 mousePos, const Player& player) const;
    void draw(const Player& player, const AssetManager& assets) const;
};

