#include "GameRenderer.hpp"


GameRenderer::GameRenderer(int screenWidth, int screenHeight, int tileSize, int gap)
: farmRenderer(screenWidth, screenHeight, tileSize, gap), hudRenderer(screenWidth, 44, gap) {}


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


void GameRenderer::draw(const Farm& farm, const Player& player) const {
    BeginDrawing();
    ClearBackground(Palette::SkyBlue);


    // DRAWS THE FARM
    farmRenderer.draw(farm, assets);


    // DRAWS COINS AND HOTBAR
    hudRenderer.draw(player, assets);
    

    EndDrawing();
}
