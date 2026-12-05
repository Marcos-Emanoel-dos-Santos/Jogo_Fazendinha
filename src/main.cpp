#include "raylib.h"
#include "Farm.hpp"
#include "Player.hpp"
#include "GameRenderer.hpp"
#include "GameSession.hpp"


int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;

    GameSession session(4, 4, 0);
    GameRenderer renderer(screenWidth, screenHeight);


    //SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(screenWidth, screenHeight, "Fazendinha");
    SetTargetFPS(60);

    Vector2 mousePos;

    while (!WindowShouldClose()) {
        mousePos = GetMousePosition();
        float dt = GetFrameTime();


        for(int i = 0; i < 5; i++){
            if(IsKeyPressed(KEY_ONE + i)){
                session.selectSlot(i);
            }
        }

        if(IsKeyPressed(KEY_E)){
            session.trySellSelected(1);
        }

        if(IsKeyPressed(KEY_Q)){
            session.tryBuyItem(ItemType::POTATO_SEED, 1);
        }


        auto idx = renderer.getPlotIndexAt(mousePos, session.getFarm());

        if(idx){
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                session.tryInteract(*idx);
            }
            else if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){
                session.tryHarvest(*idx);
            }
        }
        

        session.update(dt);
        renderer.draw(session.getFarm(), session.getPlayer());
    }

    CloseWindow();
    return 0;
}
