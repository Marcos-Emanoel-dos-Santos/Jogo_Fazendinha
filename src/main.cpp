#include "raylib.h"
#include "Farm.hpp"
#include "Player.hpp"
#include "Render/GameRenderer.hpp"
#include "Render/UIState.hpp"
#include "GameSession.hpp"
#include "SaveManager.hpp"


int main() {
    ChangeDirectory(GetApplicationDirectory());

    const int screenWidth = 800;
    const int screenHeight = 450;
    constexpr const char* savePath = "save.sav";


    GameSession session(4, 4, 0);
    if(auto saved = SaveManager::load(savePath)){
        session.loadSaveData(*saved);
    }
    GameRenderer renderer(screenWidth, screenHeight);
    UIState uiState = UIState::NONE;


    //SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(screenWidth, screenHeight, "Fazendinha");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    renderer.loadAssets();

    Vector2 mousePos;

    while (!WindowShouldClose()) {
        mousePos = GetMousePosition();
        float dt = GetFrameTime();


        


        if(IsKeyPressed(KEY_E)){
            session.trySellSelected(1);
        }

        // if(IsKeyPressed(KEY_Q)){
        //     session.tryBuyItem(ItemType::CARROT_SEED, 1);
        // }

        if(IsKeyPressed(KEY_S)){
            SaveManager::save(session.createSaveData(), savePath);
        }

        if(IsKeyPressed(KEY_M)){
            uiState = (uiState == UIState::MARKET) ? UIState::NONE : UIState::MARKET;
        }

        if(IsKeyPressed(KEY_ESCAPE)){
            uiState = UIState::NONE;
        }


        switch(uiState){
        case UIState::NONE:
            // ALTERAR CONFORME O NÚMERO DE SLOTS DA HOTBAR
            for(int i = 0; i < 9; i++){
                if(IsKeyPressed(KEY_ONE + i)){
                    session.selectSlot(i);
                }
            }
            // SÓ EXISTE SE HOTBAR TIVER 10 SLOTS
            if(IsKeyPressed(KEY_ZERO)){
                session.selectSlot(9);
            }

            if(auto idx = renderer.getPlotIndexAt(mousePos, session.getFarm())){
                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                    session.tryInteract(*idx);
                }
                else if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){
                    session.tryHarvest(*idx);
                }
            }

        break;
            
        case UIState::MARKET:
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                if(renderer.isAtMarketCloseButton(mousePos) || !renderer.isInsideMarketPanel(mousePos)){
                    uiState = UIState::NONE;
                }
                else if(auto item = renderer.getMarketBuyItemAt(mousePos)){
                    session.tryBuyItem(*item, 1);
                }
            }
            break;
        }


        session.update(dt);
        renderer.draw(session.getFarm(), session.getPlayer(), uiState);
    }

    renderer.unloadAssets();
    CloseWindow();
    return 0;
}
