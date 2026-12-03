#include "raylib.h"
#include "Farm.hpp"
#include "Player.hpp"
#include "GameRenderer.hpp"



int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;

    Farm farm(4, 4);
    Player player(0);
    GameRenderer renderer(screenWidth, screenHeight);


    InitWindow(screenWidth, screenHeight, "Fazendinha");
    SetTargetFPS(60);

    Vector2 mousePos;

    while (!WindowShouldClose()) {
        mousePos = GetMousePosition();
        float dt = GetFrameTime();

        auto idx = renderer.getPlotIndexAt(mousePos, farm);
        
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            if(idx){
                farm.plant(*idx, PlantType::POTATO);
            }
        }

        if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){
            if(idx){
                if(auto harvested = farm.harvest(*idx)){
                    player.earnCoins(harvested->cropResultAmount);
                }
            }
        }

        farm.update(dt);
        renderer.draw(farm, player);
    }

    CloseWindow();
    return 0;
}
