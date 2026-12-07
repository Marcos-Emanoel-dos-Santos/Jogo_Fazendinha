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



void GameRenderer::loadAssets(){
    texEmptyPlot    = LoadTexture("assets/EmptyPlot.png");
    texPlantedPlot  = LoadTexture("assets/plantedPlantingPlot.png");
    texCarrotSprout = LoadTexture("assets/carrot_0001.png");
    texCarrotRipe   = LoadTexture("assets/carrot_0002.png");
    texCarrotSeed   = LoadTexture("assets/carrot_0003.png");
    texCarrotItem  = LoadTexture("assets/carrot_0004.png");

    SetTextureFilter(texEmptyPlot,    TEXTURE_FILTER_POINT);
    SetTextureFilter(texPlantedPlot,  TEXTURE_FILTER_POINT);
    SetTextureFilter(texCarrotSprout, TEXTURE_FILTER_POINT);
    SetTextureFilter(texCarrotRipe,   TEXTURE_FILTER_POINT);
    SetTextureFilter(texCarrotSeed,   TEXTURE_FILTER_POINT);
    SetTextureFilter(texCarrotItem,   TEXTURE_FILTER_POINT);
}


void GameRenderer::unloadAssets(){
    UnloadTexture(texEmptyPlot);
    UnloadTexture(texPlantedPlot);
    UnloadTexture(texCarrotSprout);
    UnloadTexture(texCarrotRipe);
    UnloadTexture(texCarrotSeed);
    UnloadTexture(texCarrotItem);
}


void GameRenderer::drawTextureInRect(Texture2D texture, Rectangle dest) const {
    Rectangle src{
        0.0f,
        0.0f,
        static_cast<float>(texture.width),
        static_cast<float>(texture.height)
    };

    DrawTexturePro(texture, src, dest, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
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
    const char* qtyCoinsText = TextFormat("Coins: %d", player.getCoins());
    int fontSize = 20;
    int coinTextWidth = MeasureText(qtyCoinsText, fontSize);

    int coinTextX = screenWidth - coinTextWidth - 5;
    int coinTextY = 5;

    DrawText(qtyCoinsText, coinTextX, coinTextY, fontSize, Palette::OffWhite);



    // DRAWS THE HOTBAR
    const auto& inventory      = player.getInventory();
    const auto& inventorySlots = inventory.getSlots();
    int selectedSlot           = inventory.getSelectedIdx();

    for(int i = 0; i < static_cast<int>(inventorySlots.size()); i++){
        Rectangle slotRect = getHotbarSlotRect(i, player);
        bool has_item      = inventorySlots[i].has_value();
        
        Color bgColor = has_item ? Palette::StaleGray : Palette::LightStale;
        DrawRectangleRec(slotRect, bgColor);

        if(has_item){
            Rectangle iconRect{
                slotRect.x + 4,
                slotRect.y + 4,
                slotRect.width - 8,
                slotRect.height - 8
            };

            switch(inventorySlots[i]->type){
                case ItemType::CARROT_SEED:
                    drawTextureInRect(texCarrotSeed, iconRect);
                    break;
                case ItemType::CARROT:
                    drawTextureInRect(texCarrotItem, iconRect);
                    break;
            }

            const char* qtyItemText = TextFormat("x%d", inventorySlots[i]->quantity);
            int fontSize = 10;
            int itemTextWidth = MeasureText(qtyItemText, fontSize);

            int itemTextX = static_cast<int>(slotRect.x + slotRect.width) - itemTextWidth - 5;
            int itemTextY = static_cast<int>(slotRect.y + slotRect.height) - fontSize - 4;

            DrawText(qtyItemText, itemTextX + 1, itemTextY + 1, fontSize, Palette::MidnightBlack);
            DrawText(qtyItemText, itemTextX, itemTextY, fontSize, Palette::OffWhite);
        }

        Color slotLine = (selectedSlot == i) ? Palette::MidnightBlack : Palette::OffWhite;
        DrawRectangleLinesEx(getHotbarSlotRect(i, player), 3, slotLine);
    }



    // DRAWS THE FARM
    const auto& plots = farm.getPlots();
    for(int i = 0; i < static_cast<int>(plots.size()); i++){
        Rectangle rect = getPlotRect(i, farm);

        const auto& crop = plots[i].getCrop();
        if(!crop.has_value()){
            drawTextureInRect(texEmptyPlot, rect);
            continue;
        }

        drawTextureInRect(texPlantedPlot, rect);

        switch(crop->getStage()){
        case GrowthStage::SEED:

            break;
        case GrowthStage::SPROUT:
            drawTextureInRect(texCarrotSprout, rect);
            break;
        case GrowthStage::RIPE:
            drawTextureInRect(texCarrotRipe, rect);
            break;
        }

        //DrawRectangleRec(getPlotRect(i, farm), plotColor);
    }



    EndDrawing();
}
