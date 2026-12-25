#include "FarmRenderer.hpp"


FarmRenderer::FarmRenderer(int screenWidth, int screenHeight, int tileSize, int gap)
: screenWidth(screenWidth), screenHeight(screenHeight), tileSize(tileSize), gap(gap) {}


Rectangle FarmRenderer::getPlotRect(int idx, const Farm& farm) const {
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


void FarmRenderer::drawSpriteOnPlot(Texture2D texture, Rectangle plotRect, int baseTileWidth) const {
    if(texture.id == 0 || baseTileWidth <= 0) return;

    float pixelScale = static_cast<float>(tileSize) / static_cast<float>(baseTileWidth);
    float destWidth = static_cast<float>(texture.width) * pixelScale;
    float destHeight = static_cast<float>(texture.height) * pixelScale;

    Rectangle dest{
        plotRect.x + (plotRect.width - destWidth) * 0.5f,
        plotRect.y + plotRect.height - destHeight,
        destWidth,
        destHeight
    };

    RenderUtils::drawTextureInRect(texture, dest);
}


void FarmRenderer::drawPlotProgressBar(const Rectangle& plotRect, const std::optional<Plant>& crop) const {
    // Método draw() garante que crop nunca virá vazia

    int padding_bottom = 4;
    float max_length = plotRect.width * 0.8;

    float progress = crop->getProgress();
    

    float progressBar_width  = static_cast<float>(progress * max_length);
    float progressBar_height = static_cast<float>(3); // Zero necessidade, mas fica mais bonito
    float progressBar_X      = static_cast<float>(plotRect.x + (plotRect.width - max_length) * 0.5);
    float progressBar_Y      = static_cast<float>(plotRect.y + plotRect.height - progressBar_height - padding_bottom);


    Rectangle progressBar{
        progressBar_X,
        progressBar_Y,
        progressBar_width,
        progressBar_height
    };

    float outline_width  = static_cast<float>(plotRect.width * 0.8);
    float outline_height = static_cast<float>(3);
    float outline_X      = static_cast<float>(plotRect.x + (plotRect.width - outline_width) * 0.5);
    float outline_Y      = static_cast<float>(plotRect.y + plotRect.height - progressBar_height - padding_bottom);

    Rectangle outline{
        outline_X,
        outline_Y,
        outline_width,
        outline_height
    };

    DrawRectangleLinesEx(outline, 3, BLACK);

    if(!(progress > 0.2)){
        DrawRectangleRec(progressBar, Palette::CrimsonRed);
    }
    else if(!(progress > 0.66)){
        DrawRectangleRec(progressBar, Palette::CoralOrange);
    }
    else if(!(progress >= 1)){
        DrawRectangleRec(progressBar, Palette::WarmYellow);
    }
    else {
        DrawRectangleRec(progressBar, Palette::LimeGreen);
    }
    
}


void FarmRenderer::drawPlotReadyFruitsQty(const Rectangle& plotRect, const std::optional<Plant>& crop) const {
    if(crop->getReadyFruits() <= 0) return;


    const char* readyFruitsQtyText = TextFormat("x%d", crop->getReadyFruits());
    int fontSize = 10;

    float textWidth = MeasureText(readyFruitsQtyText, fontSize);

    float textX = plotRect.x + plotRect.width - textWidth - 5;
    float textY = plotRect.y + plotRect.height - fontSize - 5;

    DrawText(readyFruitsQtyText, textX, textY, fontSize, Palette::OffWhite);
}


std::optional<int> FarmRenderer::getPlotIndexAt(Vector2 mousePos, const Farm& farm) const {
    int totalPlots = farm.getTotalPlots();

    for(int i = 0; i < totalPlots; i++){
        if(CheckCollisionPointRec(mousePos, getPlotRect(i, farm))){
            return i;
        }
    }

    return std::nullopt;
}


void FarmRenderer::draw(const Farm& farm, const AssetManager& assets) const {
    const auto& plots = farm.getPlots();
    Texture2D emptyPlot   = assets.getEmptyPlot();
    Texture2D plantedPlot = assets.getPlantedPlot();

    for(int i = 0; i < static_cast<int>(plots.size()); i++){
        Rectangle rect = getPlotRect(i, farm);
        if(!plots[i].has_value()) continue;
        if(!plots[i]->getCrop().has_value()){
            RenderUtils::drawTextureInRect(emptyPlot, rect);
        }
        else {
            RenderUtils::drawTextureInRect(plantedPlot, rect);
        }
    }

    for(int i = 0; i < static_cast<int>(plots.size()); i++){
        if(!plots[i].has_value()) continue;
        const auto& crop = plots[i]->getCrop();
        if(!crop.has_value()) continue;

        const PlantTextures* textures = assets.getPlantTextures(crop->getType());
        if(!textures) continue;

        Rectangle rect = getPlotRect(i, farm);

        switch(crop->getStage()){
            case GrowthStage::SEED:
                drawSpriteOnPlot(textures->seed, rect, emptyPlot.width);
                break;
            case GrowthStage::SPROUT:
                drawSpriteOnPlot(textures->sprout, rect, emptyPlot.width);
                break;
            case GrowthStage::RIPE:
                drawSpriteOnPlot(textures->ripe, rect, emptyPlot.width);
                break;
        }

        drawPlotProgressBar(rect, crop);
        drawPlotReadyFruitsQty(rect, crop);
    }
}

