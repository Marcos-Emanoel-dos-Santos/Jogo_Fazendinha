#include "raylib.h"
#include "Farm.hpp"
#include "Player.hpp"
#include "GameSession.hpp"
#include "SaveManager.hpp"
#include "Render/GameRenderer.hpp"
#include "Render/UIState.hpp"
#include <vector>


int main() {
    ChangeDirectory(GetApplicationDirectory());

    std::vector<int> sequence = {6, 9, 10, 1, 2, 7, 11, 4, 8, 13, 14, 0, 3, 12, 15};

    const int screenWidth = 800;
    const int screenHeight = 450;
    constexpr const char* savePath = "save.sav";


    GameSession session(4, 4, 0);
    if(auto saved = SaveManager::load(savePath)){
        session.loadSaveData(*saved);
    }
    GameRenderer renderer(screenWidth, screenHeight);
    UIState uiState = NoScreen{};


    //SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(screenWidth, screenHeight, "Fazendinha");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    renderer.loadAssets();

    Vector2 mousePos;

    while (!WindowShouldClose()) {
        mousePos = GetMousePosition();
        float dt = GetFrameTime();


        if(IsKeyPressed(KEY_S)){
            SaveManager::save(session.createSaveData(), savePath);
        }

        if(IsKeyPressed(KEY_M)){
            if(std::holds_alternative<MarketScreen>(uiState)){
                uiState = NoScreen{};
            }
            else {
                uiState = MarketScreen{};
            }
        }

        if (IsKeyPressed(KEY_P)) {
            for (int plotIdx : sequence) {
                if (!session.getFarm().hasPlot(plotIdx)) {
                    session.tryBuyPlot(plotIdx);
                    break;
                }
            }
        }

        if(IsKeyPressed(KEY_ESCAPE)){
            uiState = NoScreen{};
        }


        std::visit(overloaded{
            [&](const NoScreen&) {
                // ALTERAR CONFORME O NÚMERO DE SLOTS DA HOTBAR
                for (int i = 0; i < 9; i++) {
                    if (IsKeyPressed(KEY_ONE + i)) {
                        session.selectSlot(i);
                    }
                }
                // SÓ EXISTE SE HOTBAR TIVER 10 SLOTS
                if (IsKeyPressed(KEY_ZERO)) {
                    session.selectSlot(9);
                }

                if (auto idx = renderer.getPlotIndexAt(mousePos, session.getFarm())) {
                    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        session.tryInteract(*idx);
                    } else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
                        session.tryUproot(*idx);
                    }
                }
            },
            [&](MarketScreen& market) {
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    if (renderer.isAtMarketCloseButton(mousePos) || !renderer.isInsideMarketPanel(mousePos)) {
                        uiState = NoScreen{};
                        return;
                    }
                    if (auto clickedTab = renderer.getMarketTabAt(mousePos)) {
                        market.tab = *clickedTab;
                    } else if (auto arrow = renderer.getMarketAmountArrowAt(mousePos, session.getPlayer(), market)) {
                        market.cycleAmount(arrow->type, arrow->delta);
                    } else if (auto item = renderer.getMarketActionItemAt(mousePos, session.getPlayer(), market)) {
                        auto opt = market.getAmountOption(*item);
                        int qty  = resolveMarketQuantity(session.getPlayer(), market.tab, *item, opt);

                        if (market.tab == MarketTab::BUY) {
                            session.tryBuyItem(*item, qty);
                        } else {
                            session.trySellItem(*item, qty);
                        }
                    }
                }
            },
            [](const MillScreen&) {}
        }, uiState);


        session.update(dt);
        renderer.draw(session.getFarm(), session.getPlayer(), uiState);
    }

    renderer.unloadAssets();
    CloseWindow();

    SaveManager::save(session.createSaveData(), savePath);
    return 0;
}
