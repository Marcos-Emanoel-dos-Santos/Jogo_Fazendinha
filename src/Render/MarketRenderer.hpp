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


struct MarketArrowHit {
    ItemType type;
    int delta;
};

inline int resolveMarketQuantity(
    const Player& player,
    MarketTab tab,
    ItemType type,
    MarketAmountOption option
) {
    switch (option) {
        case MarketAmountOption::X1:   return 1;
        case MarketAmountOption::X10:  return 10;
        case MarketAmountOption::X100: return 100;
        case MarketAmountOption::MAX: {
            if (tab == MarketTab::BUY) {
                int price = GameDatabase::getBuyPrice(type);
                return (price > 0) ? (player.getCoins() / price) : 0;
            }
            return player.getInventory().countItem(type);
        }
    }
    return 1;
}



class MarketRenderer {
private:
    int screenWidth;
    int screenHeight;
    

    struct RowEntry {
        ItemType type;
        std::string subtitle;
        std::string amountLabel;
        const char* buttonText;
        bool canExecute;
    };


    Rectangle getPanelRect() const;
    Rectangle getRowRect(int rowIdx) const;
    Rectangle getCloseButtonRect() const;
    Rectangle getTabRect(MarketTab tab) const;
    Rectangle getActionButtonRect(int rowIdx) const;
    Rectangle getUpArrowRect(int rowIdx) const;
    Rectangle getAmountTextRect(int rowIdx) const;
    Rectangle getDownArrowRect(int rowIdx) const;

    std::vector<RowEntry> buildRows(const Player& player, const MarketScreen& market) const;

public:
    MarketRenderer(int screenWidth, int screenHeight);

    bool isAtCloseButton(Vector2 mousePos) const;
    bool isInsidePanel(Vector2 mousePos) const;
    std::optional<MarketTab> getTabAt(Vector2 mousePos) const;
    std::optional<MarketArrowHit> getAmountArrowAt(Vector2 mousePos, const Player& player, const MarketScreen& market) const;
    std::optional<ItemType> getActionItemAt(Vector2 mousePos, const Player& player, const MarketScreen& market) const;
    
    void draw(const Player& player, const AssetManager& assets, const MarketScreen& market) const;
};
