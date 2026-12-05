#include "GameRenderer.hpp"
#include "palette.hpp"


GameRenderer::GameRenderer(int screenWidth, int screenHeight, int tileSize, int gap)
: screenWidth(screenWidth), screenHeight(screenHeight), tileSize(tileSize), gap(gap) {}


Rectangle GameRenderer::getPlotRect(int idx, const Farm& farm) const {
    int rows = farm.getRows();
    int cols = farm.getCols();

    int farmWidth = cols * tileSize + (cols - 1) * gap;
    int farmHeight = rows * tileSize + (rows - 1) * gap;
    int startX = (screenWidth - farmWidth) / 2;
    int startY = (screenHeight - farmHeight) / 2;

    int row = idx / cols;
    int col = idx % cols;

    float x = static_cast<float>(startX + col * (tileSize + gap));
    float y = static_cast<float>(startY + row * (tileSize + gap));

    return Rectangle{ x, y, static_cast<float>(tileSize), static_cast<float>(tileSize) };
}


std::optional<int> GameRenderer::getPlotIndexAt(Vector2 mousePos, const Farm& farm) const {
    int totalPlots = farm.getTotalPlots();

    for(int i = 0; i < totalPlots; i++){
        if(CheckCollisionPointRec(mousePos, getPlotRect(i, farm))){
            return i;
        }
    }

    return std::nullopt;
}

void GameRenderer::draw(const Farm& farm, const Player& player) const {
    BeginDrawing();
    ClearBackground(Palette::SkyBlue);

    DrawText(TextFormat("Moedas: %d", player.getCoins()), 0, 0, 20, Palette::White);


    const auto& plots = farm.getPlots();
    for(int i = 0; i < static_cast<int>(plots.size()); i++){
        Color plotColor = Palette::CaramelBrown;

        const auto& crop = plots[i].getCrop();
        if(crop.has_value()){
            switch(crop->getStage()){
            case GrowthStage::SEED:
                plotColor = Palette::DarkBrown;
                break;
            case GrowthStage::SPROUT:
                plotColor = Palette::LightGreen;
                break;
            case GrowthStage::RIPE:
                plotColor = Palette::CaramelYellow;
                break;
            }
        }

        DrawRectangleRec(getPlotRect(i, farm), plotColor);
    }



    EndDrawing();
}
