#pragma once

#include "raylib.h"
#include "AssetManager.hpp"
#include "RenderUtils.hpp"
#include "UIState.hpp"
#include "../GameDatabase.hpp"
#include "../Item.hpp"
#include "../Player.hpp"
#include "../palette.hpp"
#include <optional>
#include <algorithm>
#include <string>
#include <vector>


class MarketRenderer {
private:
    int screenWidth;
    int screenHeight;
    

    struct RowEntry {
        ItemType type;
        std::string subtitle;
        const char* buttonText;
        bool canExecute;
    };


    Rectangle getPanelRect() const;
    Rectangle getRowRect(int rowIdx) const;
    Rectangle getCloseButtonRect() const;
    Rectangle getTabRect(MarketTab tab) const;
    Rectangle getActionButtonRect(int rowIdx) const;

    std::vector<RowEntry> buildRows(const Player& player, MarketTab tab) const;

public:
    MarketRenderer(int screenWidth, int screenHeight);

    bool isAtCloseButton(Vector2 mousePos) const;
    bool isInsidePanel(Vector2 mousePos) const;
    std::optional<MarketTab> getTabAt(Vector2 mousePos) const;
    std::optional<ItemType> getActionItemAt(Vector2 mousePos, const Player& player, MarketTab tab) const;

    void draw(const Player& player, const AssetManager& assets, MarketTab tab) const;
};
