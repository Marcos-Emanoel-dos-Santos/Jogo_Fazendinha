#include "GameRenderer.hpp"
#include "palette.hpp"


GameRenderer::GameRenderer(int screenWidth, int screenHeight, int tileSize, int gap)
: screenWidth(screenWidth), screenHeight(screenHeight), tileSize(tileSize), gap(gap) {}


Rectangle GameRenderer::getPlotRect(int idx, const Farm& farm) const {
    int rows = farm.getRows();  int cols = farm.getCols();

    int farmWidth = cols * tileSize + (cols - 1) * gap;
    int farmHeight = rows * tileSize + (rows - 1) * gap;
    int startX = (screenWidth - farmWidth) / 2;
    int startY = (screenHeight - farmHeight) / 2;

    int row = idx / cols;  int col = idx % cols;

    float x = static_cast<float>(startX + col * (tileSize + gap));
    float y = static_cast<float>(startY + row * (tileSize + gap));

    return Rectangle{ x, y, static_cast<float>(tileSize), static_cast<float>(tileSize) };
}


Rectangle GameRenderer::getHotbarSlotRect(int idx, const Player& player) const {
    int cols = player.getInventory().getHotbarSize();

    int slotSize = 44;
    int startX = 8; int startY = 8;

    int col = idx % cols;

    float x = static_cast<float>(startX + col * (slotSize + gap));
    float y = static_cast<float>(startY);

    return Rectangle{ x, y, static_cast<float>(slotSize), static_cast<float>(slotSize) };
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

    // DRAWS THE COINS
    DrawText(TextFormat("Moedas: %d", player.getCoins()), screenWidth - 135, 5, 20, Palette::OffWhite);


    // DRAWS THE HOTBAR
    const auto& inventory      = player.getInventory();
    const auto& inventorySlots = inventory.getSlots();
    const auto& selectedSlot   = inventory.getSelectedIdx();
    for(int i = 0; i < static_cast<int>(inventorySlots.size()); i++){
        Color slotColor = Palette::LightStale;

        Color slotLine  = Palette::OffWhite;
        if(selectedSlot == i) slotLine = Palette::MidnightBlack;


        if(inventorySlots[i].has_value()){
            switch(inventorySlots[i]->type){
                case ItemType::POTATO_SEED:
                    slotColor = Palette::DarkStale;
                    break;
                case ItemType::POTATO:
                    slotColor = Palette::StaleGray;
                    break;
                default:
                    slotColor = Palette::LightStale;
                    break;
            }
        }

        DrawRectangleRec(getHotbarSlotRect(i, player), slotColor);
        DrawRectangleLinesEx(getHotbarSlotRect(i, player), 3, slotLine);
    }


    // DRAWS THE FARM
    const auto& plots = farm.getPlots();
    for(int i = 0; i < static_cast<int>(plots.size()); i++){
        Color plotColor = Palette::LimeGreen;

        const auto& crop = plots[i].getCrop();
        if(crop.has_value()){
            switch(crop->getStage()){
            case GrowthStage::SEED:
                plotColor = Palette::EmeraldGreen;
                break;
            case GrowthStage::SPROUT:
                plotColor = Palette::CoralOrange;
                break;
            case GrowthStage::RIPE:
                plotColor = Palette::WarmYellow;
                break;
            }
        }

        DrawRectangleRec(getPlotRect(i, farm), plotColor);
    }



    EndDrawing();
}
