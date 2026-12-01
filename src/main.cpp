#include "raylib.h"
#include "palette.hpp"
#include <vector>
#include <string>
#include <optional>

enum class PlantType {
    POTATO
};

enum class GrowthStage {
    SEED,
    SPROUT,
    RIPE
};

struct Plant {
    PlantType type;
    GrowthStage stage = GrowthStage::SEED;
    float elapsedTime = 0.0f;
};

struct PlantingPlot {
    Rectangle rec;
    std::optional<Plant> crop;
};

class Player {
private:
    
public:
    int moedas = 0;
};


int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;

    const int rows = 4;
    const int cols = 4;

    const int tileSize = 64;
    const int gap = 8;
    const int gridWidth = cols * tileSize + (cols - 1) * gap;
    const int gridHeight = rows * tileSize + (rows - 1) * gap;
    const int startX = (screenWidth - gridWidth) / 2;
    const int startY = (screenHeight - gridHeight) / 2;

    float dt = 0.0f;


    std::vector<PlantingPlot> grid(rows * cols);
    for(int i = 0; i < rows * cols; i++){
        int row = i / cols;
        int col = i % cols;

        int x = startX + col * (tileSize + gap);
        int y = startY + row * (tileSize + gap);

        grid[i].rec = {static_cast<float>(x), static_cast<float>(y), tileSize, tileSize};
    }

    Vector2 mousePos = {0.0f, 0.0f};

    Player p1;


    InitWindow(screenWidth, screenHeight, "Fazendinha");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        mousePos = GetMousePosition();
        dt = GetFrameTime();
        

        for(PlantingPlot& pp : grid){
            if(CheckCollisionPointRec(mousePos, pp.rec)
                && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
                && !pp.crop.has_value()){

                pp.crop = Plant{PlantType::POTATO};
                pp.crop->stage = GrowthStage::SEED;
            }
            else if(CheckCollisionPointRec(mousePos, pp.rec)
                && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){
                    switch(pp.crop->stage){
                        case GrowthStage::RIPE:
                            p1.moedas += 10;
                            break;
                        default:
                            break;
                    }
                    pp.crop.reset();
                }
        }

        for(PlantingPlot& pp : grid){
            if(!pp.crop.has_value()) continue;

            pp.crop->elapsedTime += dt;

            if(pp.crop->stage == GrowthStage::SEED && pp.crop->elapsedTime >= 3.0){
                pp.crop->stage = GrowthStage::SPROUT;
            }
            else if(pp.crop->stage == GrowthStage::SPROUT && pp.crop->elapsedTime >= 6.0){
                pp.crop->stage = GrowthStage::RIPE;
            }
        }
        

        BeginDrawing();
        ClearBackground(Palette::SkyBlue);

        DrawText(TextFormat("Moedas:%d", p1.moedas), 0, 0, 30, BLACK);


        for(const PlantingPlot& pp : grid){
            Color plotColor = BROWN;

            if(pp.crop.has_value()){
                switch(pp.crop->stage){
                    case GrowthStage::SEED:
                        plotColor = DARKBROWN;
                        break;
                    case GrowthStage::SPROUT:
                        plotColor = LIME;
                        break;
                    case GrowthStage::RIPE:
                        plotColor = GOLD;
                        break;
                } 
            }
            
            DrawRectangleRec(pp.rec, plotColor);
        }
        

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
