#include "GameRenderer.hpp"


GameRenderer::GameRenderer(int screenWidth, int screenHeight, int tileSize, int gap)
: farmRenderer(screenWidth, screenHeight, tileSize, gap), hudRenderer(screenWidth, 44, gap),
marketRenderer(screenWidth, screenHeight) {}


void GameRenderer::loadAssets(){
    assets.load();
}

void GameRenderer::unloadAssets(){
    assets.unload();
}


std::optional<int> GameRenderer::getPlotIndexAt(Vector2 mousePos, const Farm& farm) const {
    return farmRenderer.getPlotIndexAt(mousePos, farm);
}


// Não funciona ainda, mas futuramente vai deixar selecionar slot a partir do mouse
std::optional<int> GameRenderer::getHotbarSlotAt(Vector2 mousePos, const Player& player) const {
    return hudRenderer.getHotbarSlotAt(mousePos, player);
}


bool GameRenderer::isAtMarketCloseButton(Vector2 mousePos) const {
    return marketRenderer.isAtCloseButton(mousePos);
}

bool GameRenderer::isInsideMarketPanel(Vector2 mousePos) const {
    return marketRenderer.isInsidePanel(mousePos);
}

std::optional<MarketTab> GameRenderer::getMarketTabAt(Vector2 mousePos) const {
    return marketRenderer.getTabAt(mousePos);
}

std::optional<MarketArrowHit> GameRenderer::getMarketAmountArrowAt(
    Vector2 mousePos,
    const Player& player,
    const MarketScreen& market
) const {
    return marketRenderer.getAmountArrowAt(mousePos, player, market);
}

std::optional<ItemType> GameRenderer::getMarketActionItemAt(
    Vector2 mousePos,
    const Player& player,
    const MarketScreen& market
) const {
    return marketRenderer.getActionItemAt(mousePos, player, market);
}


void GameRenderer::draw(const Farm& farm, const Player& player, const UIState& uiState) const {
    BeginDrawing();
    ClearBackground(Palette::SkyBlue);

    farmRenderer.draw(farm, assets);
    hudRenderer.draw(player, assets);

    std::visit(overloaded{
        [](const NoScreen&){},
        [&](const MarketScreen& market){
            marketRenderer.draw(player, assets, market);
        },
        [](const MillScreen&){
            // implementar futuramente
        }
    }, uiState);

    EndDrawing();
}
