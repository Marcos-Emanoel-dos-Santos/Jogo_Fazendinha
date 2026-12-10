#pragma once

#include "raylib.h"
#include "AssetManager.hpp"
#include "RenderUtils.hpp"
#include "../GameDatabase.hpp"
#include "../Item.hpp"
#include "../Player.hpp"
#include "../palette.hpp"
#include <optional>
#include <algorithm>


class MarketRenderer {
private:
    int screenWidth;
    int screenHeight;

    Rectangle getPanelRect() const;
    Rectangle getRowRect(int rowIdx) const;
    Rectangle getCloseButtonRect() const;
    Rectangle getBuyButtonRect(int rowIdx) const;

public:
    MarketRenderer(int screenWidth, int screenHeight);

    bool isAtCloseButton(Vector2 mousePos) const;
    bool isInsidePanel(Vector2 mousePos) const;
    std::optional<ItemType> getBuyItemAt(Vector2 mousePos) const;

    void draw(const Player& player, const AssetManager& assets) const;
};
