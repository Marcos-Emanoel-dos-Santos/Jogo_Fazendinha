#pragma once

#include "raylib.h"
#include "AssetManager.hpp"
#include "FarmRenderer.hpp"
#include "HudRenderer.hpp"
#include "MarketRenderer.hpp"
#include "UIState.hpp"
#include "RenderUtils.hpp"
#include "../palette.hpp"
#include <optional>


class GameRenderer {
private:
    AssetManager assets;
    FarmRenderer farmRenderer;
    HudRenderer hudRenderer;
    MarketRenderer marketRenderer;

public:
    GameRenderer(int screenWidth, int screenHeight, int tileSize = 64, int gap = 0);

    void loadAssets();
    void unloadAssets();

    std::optional<int> getPlotIndexAt(Vector2 mousePos, const Farm& farm) const;
    std::optional<int> getHotbarSlotAt(Vector2 mousePos, const Player& player) const;


    bool isAtMarketCloseButton(Vector2 mousePos) const;
    bool isInsideMarketPanel(Vector2 mousePos) const;
    std::optional<MarketTab> getMarketTabAt(Vector2 mousePos) const;
    std::optional<MarketArrowHit> getMarketAmountArrowAt(Vector2 mousePos, const Player& player, const MarketScreen& market) const;
    std::optional<ItemType> getMarketActionItemAt(Vector2 mousePos, const Player& player, const MarketScreen& market) const;
    
    void draw(const Farm& farm, const Player& player, const UIState& uiState) const;
};
