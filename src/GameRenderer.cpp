#include "GameRenderer.hpp"
#include "palette.hpp"


GameRenderer::GameRenderer(int screenWidth, int screenHeight, int tileSize, int gap)
: screenWidth(screenWidth), screenHeight(screenHeight), tileSize(tileSize), gap(gap) {}


static Texture2D loadPixelTexture(const char* path){
    Texture2D tex = LoadTexture(path);
    SetTextureFilter(tex, TEXTURE_FILTER_POINT);

    return tex;
}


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
    texEmptyPlot = loadPixelTexture("assets/EmptyPlot.png");
    texPlantedPlot = loadPixelTexture("assets/plantedPlantingPlot.png");

    plantTextures[PlantType::CARROT] = {
        loadPixelTexture(""),
        loadPixelTexture("assets/carrot_sprout.png"),
        loadPixelTexture("assets/carrot_ripe.png")
    };
    plantTextures[PlantType::WHEAT] = {
        loadPixelTexture("assets/wheat_cropSeed.png"),
        loadPixelTexture("assets/wheat_sprout.png"),
        loadPixelTexture("assets/wheat_ripe.png")
    };

    itemTextures[ItemType::CARROT_SEED] = loadPixelTexture("assets/carrot_itemSeed.png");
    itemTextures[ItemType::CARROT]      = loadPixelTexture("assets/carrot_item.png");
    // itemTextures[ItemType::WHEAT_SEED]  = loadPixelTexture("assets/wheat_seed.png");
    itemTextures[ItemType::WHEAT]       = loadPixelTexture("assets/wheat_item.png");

}


void GameRenderer::unloadAssets(){
    UnloadTexture(texEmptyPlot);
    UnloadTexture(texPlantedPlot);
    
    for(auto& [type, textures] : plantTextures){
        UnloadTexture(textures.seed);
        UnloadTexture(textures.sprout);
        UnloadTexture(textures.ripe);
    }
    plantTextures.clear();

    for(auto& [type, texture] : itemTextures){
        UnloadTexture(texture);
    }
    itemTextures.clear();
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


void GameRenderer::drawSpriteOnPlot(Texture2D texture, Rectangle plotRect) const {
    if(texEmptyPlot.width <= 0) return;

    float pixelScale = static_cast<float>(tileSize) / static_cast<float>(texEmptyPlot.width);
    float destWidth = static_cast<float>(texture.width) * pixelScale;
    float destHeight = static_cast<float>(texture.height) * pixelScale;

    Rectangle dest{
        plotRect.x + (plotRect.width - destWidth) * 0.5f,
        plotRect.y + plotRect.height - destHeight,
        destWidth,
        destHeight
    };

    drawTextureInRect(texture, dest);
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

            auto it = itemTextures.find(inventorySlots[i]->type);
            if (it != itemTextures.end()) {
                drawTextureInRect(it->second, iconRect);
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
        }
        else {
            drawTextureInRect(texPlantedPlot, rect);
        }
    }

    for(int i = 0; i < static_cast<int>(plots.size()); i++){
        const auto& crop = plots[i].getCrop();

        if(!crop.has_value()) continue;
        Rectangle rect = getPlotRect(i, farm);

        auto it = plantTextures.find(crop->getType());
        if(it == plantTextures.end()) continue;

        switch (crop->getStage()) {
            case GrowthStage::SEED:
            drawSpriteOnPlot(it->second.seed, rect);
                break;
            case GrowthStage::SPROUT:
                drawSpriteOnPlot(it->second.sprout, rect);
                break;
            case GrowthStage::RIPE:
                drawSpriteOnPlot(it->second.ripe, rect);
                break;
        }
    }



    EndDrawing();
}
