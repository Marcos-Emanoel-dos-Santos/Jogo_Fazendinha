#pragma once

#include "Player.hpp"
#include "Farm.hpp"


class GameSession {
private:
    Farm farm;
    Player player;

public:
    GameSession(int rows, int cols, int initialCoins);

    void update(float dt);

    bool tryInteract(int plotIdx);
    bool tryPlant(int plotIdx);
    bool tryHarvest(int plotIdx);

    void selectSlot(int idx);
    bool trySellSelected(int amount = 1);
    bool tryBuyItem(ItemType type, int amount = 1);    

    const Farm&   getFarm()   const;
    const Player& getPlayer() const;
};


