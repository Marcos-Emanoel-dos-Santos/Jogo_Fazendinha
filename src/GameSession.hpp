#pragma once

#include "Player.hpp"
#include "Farm.hpp"
#include "SaveManager.hpp"
#include <optional>
#include <cstdint>


class GameSession {
private:
    Farm farm;
    Player player;

    void ensureNotSoftLocked();

public:
    // Criação do objeto
    // linha, coluna (farm), moedas iniciais
    GameSession(int rows, int cols, int initialCoins);

    // Interação com a fazenda
    bool tryPlant(int plotIdx);
    bool tryHarvest(int plotIdx);
    bool tryUproot(int plotIdx);

    int getNextPlotPrice() const;
    bool tryBuyPlot(int idx);


    // Interação com o mercado
    bool tryInteract(int plotIdx);
    bool tryBuyItem(ItemType type, int amount = 1);   
    bool trySellItem(ItemType type, int amount = 1); 

    // Seleção de slot
    void selectSlot(int idx);
    
    // Getter de fazenda ou jogador
    const Farm&   getFarm()   const;
    const Player& getPlayer() const;

    // Métodos do save
    SaveData createSaveData() const;
    void loadSaveData(const SaveData& data);

    // update
    void update(float dt);
};


